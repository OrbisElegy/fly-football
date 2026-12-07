#pragma once
#include "shots.hpp"
#include "rival_motion.hpp"
#include "rival_weights.inc"
namespace roll {
inline const std::array<float,rival_data::count>& movement_weights() {
    static const auto weights=[] {
        std::array<float,rival_data::count> out{};
        unsigned available=0;std::uint64_t bits=0;
        const char16_t* p=rival_data::data;
        for(float& x:out) {
            while(available<32) {bits|=std::uint64_t(*p++-0x4e00u)<<available;available+=14;}
            std::uint32_t word=std::uint32_t(bits);
            std::memcpy(&x,&word,4);
            bits>>=32;available-=32;
        }
        return out;
    }();
    return weights;
}
inline soccer::Action rival_motion(const soccer::Obs& o) {
    auto x=rival::features(o);
    const float* w=movement_weights().data();
    for(int i=0;i<44;++i) x[i]=(x[i]-w[i])*w[44+i];
    w+=88;auto* bias=w+44*64;
    std::array<float,64> h{};
    for(int j=0;j<64;++j) {
        float z=bias[j];for(int i=0;i<44;++i)z+=w[j*44+i]*x[i];h[j]=std::max(0.f,z);
    }
    w=bias+64;bias=w+64*32;const float* head=bias+32;
    float ax=head[64],ay=head[65];
    for(int j=0;j<32;++j) {
        float z=bias[j];for(int i=0;i<64;++i)z+=w[j*64+i]*h[i];z=std::max(0.f,z);
        ax+=head[j]*z;ay+=head[j+32]*z;
    }
    return {std::lround(40*ax),std::lround((o.by>4000?-40:40)*ay),0,0,0};
}

inline soccer::Game world(const Frame& f) {
    soccer::Game g;
    g.t=f.t;g.last_kick_t=f.t;g.score[0]=f.my;g.score[1]=f.opp;
    g.bx=int(f.bx);g.by=int(f.by);g.bvx=int(f.bvx);g.bvy=int(f.bvy);
    for(int j=0;j<4;++j) {
        const auto& p=f.p[j<2 ? j^f.idx : j];
        g.px[j]=int(p.x);g.py[j]=int(p.y);g.pvx[j]=int(p.vx);g.pvy[j]=int(p.vy);g.cd[j]=p.cd;
    }
    return g;
}
inline bool can_kick(const soccer::Game& g,int j) {
    const auto dx=g.bx-g.px[j],dy=g.by-g.py[j];
    return !g.cd[j] && dx*dx+dy*dy<=250000;
}
struct Motion {
    std::array<Plan,4> goals{};
    std::array<soccer::Action,4> a{};
    std::array<int,4> eta{};
};
inline Motion chase(const soccer::Game& g,int vx,int vy,int kicker=-1) {
    Frame f=to_frame(g.observe(0));
    field::Path path;field::trajectory(f,vx,vy,path);
    const auto reach=field::reach_table(f);
    const int end=int(path.size())-1;
    Motion moves;
    for(int j=0;j<4;++j) {
        moves.eta[j]=field::arrival(path,reach[j],j==kicker?6:int(g.cd[j]));
    }
    for(int j=0;j<4;++j) {
        const auto& p=f.p[j];
        const int t=std::clamp(moves.eta[j],1,end);
        const bool primary=moves.eta[j]<moves.eta[j^1] || (moves.eta[j]==moves.eta[j^1] &&
            field::geo.coast[t]*0+std::hypot(p.x-g.bx,p.y-g.by)+.001*(j%2) <
            std::hypot(f.p[j^1].x-g.bx,f.p[j^1].y-g.by)+.001*((j^1)%2));
        double x,y;
        if(primary) {
            x=path[t].x-(field::geo.coast[t]-4)*p.vx;
            y=path[t].y-(field::geo.coast[t]-4)*p.vy;
        } else {
            const int rival_time=j<2?std::min(moves.eta[2],moves.eta[3]):std::min(moves.eta[0],moves.eta[1]);
            const auto q=path[std::min(end,rival_time)];
            double qx=std::max(300.,j<2?double(q.x):12000.-q.x);
            const double depth=std::clamp(.21*qx-100.,480.,6800.);
            x=j<2?depth:12000-depth;y=std::clamp(4000.+(q.y-4000.)*depth/qx,1600.,6400.);
        }
        moves.goals[j]={x,y,0,0,primary};
        double dx=x-p.x-4*p.vx,dy=y-p.y-4*p.vy;
        double s=40./std::max(150.,std::hypot(dx,dy));
        moves.a[j]={std::lround((j<2?dx:-dx)*s),std::lround(dy*s),0,0,0};
    }
    return moves;
}
inline double opening_quality(const soccer::Game& g,int owner) {
    // How much of the goal can be reached before a defender gets there?
    const Frame f=to_frame(g.observe(owner));
    const auto reach=field::reach_table(f);
    double best=0;
    field::Path path;
    for(int j=0;j<12;++j) {
        double y=3050.+(j%6)*380;
        double dy=y-f.by;
        if(j>=6) dy=f.by<4000 ? 150.-f.by-(y-150)/.8 : 7850.-f.by+(7850.-y)/.8;
        auto k=shots::aimed(12070-f.bx,dy,800);
        if(field::trajectory(f,k.x,k.y,path)!=1) continue;
        const int last=int(path.size())-1;
        int block=std::min(field::arrival(path,reach[2],1),field::arrival(path,reach[3],1));
        // If either body is already on the first segment, the nominal trajectory is unreliable.
        double body=1.;
        for(auto& b:f.p) if(std::hypot(path[1].x-b.x-b.vx,path[1].y-b.y-b.vy)<405) body=.15;
        best=std::max(best,body/(1.+std::exp(-.83*std::clamp(block-last+1.,-22.,14.))));
    }
    return best;
}
inline double evaluate(const soccer::Game& root,int kicker,shots::Shot k) {
    soccer::Game g=root;
    double value=0;
    std::array<soccer::Action,2> forecast{};
    const auto score0=g.score[0],score1=g.score[1];
    for(int t=0;t<24;++t) {
        bool released=t==0 && (k.x||k.y);
        auto m=chase(g,released?k.x:int(g.bvx),released?k.y:int(g.bvy),released?kicker:-1);
        if(t && (can_kick(g,0)||can_kick(g,1)||can_kick(g,2)||can_kick(g,3))) {
            int us=can_kick(g,0)?0:(can_kick(g,1)?1:-1);
            int enemy=can_kick(g,2)?2:(can_kick(g,3)?3:-1);
            double progress=g.bx/6000.-1;
            if(us>=0) value+=.30+.20*progress+.76*opening_quality(g,us);
            if(enemy>=0) value-=.32-.20*progress+.85*opening_quality(g,enemy);
            return value-.003*t;
        }
        if(t%3==0) for(int j=2;j<4;++j) forecast[j-2]=rival_motion(g.observe(j));
        for(int j=2;j<4;++j) {
            auto& a=m.a[j];auto pred=forecast[j-2];
            a.ax=std::lround(.45*a.ax+.55*pred.ax);a.ay=std::lround(.45*a.ay+.55*pred.ay);
        }
        if(t==0) {m.a[kicker].kx=k.x;m.a[kicker].ky=k.y;}
        g.step(m.a.data());
        if(g.score[0]>score0) return 2.30-.012*t;
        if(g.score[1]>score1) return -2.30+.008*t;
        if(g.over)break;
    }
    return .26*(g.bx/6000.-1.);
}
struct Beam {shots::Shot shot;double prior;};
}
struct Rollout {
    void adjust(const Frame& f,Plan& p) {
        auto can=[&](int i){const auto& b=f.p[i];return !b.cd&&std::hypot(f.bx-b.x,f.by-b.y)<=500;};
        bool self=can(0),mate=can(1);
        if(!self&&!mate)return;
        Frame s=f;
        if(!self || (mate&&f.idx==1)) {std::swap(s.p[0],s.p[1]);s.idx^=1;}
        auto root=roll::world(f);
        shots::Situation situation(s);field::Path path;
        std::vector<roll::Beam> offers;
        auto candidates=shots::menu(s);
        int kx=0,ky=0;
        auto baseline=field::kick(s,field::reach_table(s));
        candidates.insert(candidates.begin(),{baseline.kx,baseline.ky});
        for(auto k:candidates) {
            auto x=situation.encode(k,path);
            float q=Policy::value(x);
            double pgoal=x[27]>0?1./(1.+std::exp(-.8*(12*x[78]+1))):0;
            double prior=.56*q+.49*pgoal+.06*x[79]+.06*x[77];
            offers.push_back({k,prior});
        }
        std::stable_sort(offers.begin(),offers.end(),[](const auto& a,const auto& b){return a.prior>b.prior;});
        std::vector<roll::Beam> top{{{baseline.kx,baseline.ky},0}};
        for(auto choice:offers) {
            bool similar=false;
            for(auto other:top) if(std::hypot(other.shot.x-choice.shot.x,other.shot.y-choice.shot.y)<85)similar=true;
            if(!similar)top.push_back(choice);
            if(top.size()>=10)break;
        }
        double best=-10;
        for(const auto& choice:top) {
            auto k=choice.shot;
            double q=roll::evaluate(root,s.idx,k)+.53*choice.prior;
            if(q>best){best=q;kx=k.x;ky=k.y;}
        }
        auto run=roll::chase(root,(kx||ky)?kx:int(f.bvx),(kx||ky)?ky:int(f.bvy),s.idx);
        p=run.goals[f.idx];
        if(s.idx==f.idx){p.kx=kx;p.ky=ky;}
    }
};
