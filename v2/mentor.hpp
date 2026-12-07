#pragma once
#include "defense_predict.hpp"
namespace mentor {
inline Frame opposing_frame(const Frame& f) {
    auto other=f;
    other.bx=12000.-f.bx;other.bvx=-f.bvx;
    std::swap(other.my,other.opp);
    auto mirror=[](Body p){p.x=12000-p.x;p.vx=-p.vx;return p;};
    other.p[0]=mirror(f.p[2]);other.p[1]=mirror(f.p[3]);
    other.p[2+f.idx]=mirror(f.p[0]);other.p[2+(f.idx^1)]=mirror(f.p[1]);
    return other;
}
inline std::array<DefenseKick,5> suggestions(const Frame& f) {
    auto predictions=predict_opponent_kick(opposing_frame(f),2+f.idx);
    for(auto& item:predictions)item.kx=-item.kx;
    return predictions;
}
}
struct Mentor {
    void adjust(const Frame& f,Plan& p) {
        auto can=[&](int j){return !f.p[j].cd && std::hypot(f.bx-f.p[j].x,f.by-f.p[j].y)<=500;};
        if(!can(0)&&!can(1))return;
        auto s=f;
        if(!can(0)||(can(1)&&f.idx==1)){std::swap(s.p[0],s.p[1]);s.idx^=1;}
        auto root=roll::world(f);
        const auto pred=mentor::suggestions(s);
        const auto sit=shots::Situation(s);
        field::Path path;
        std::vector<roll::Beam> offers;
        auto consider=[&](shots::Shot k) {
            auto x=sit.encode(k,path);
            double aim=0;
            for(const auto& r:pred){
                const double d=std::hypot(k.x-r.kx,k.y-r.ky);
                aim+=r.prob*std::exp(-d*d/(2.*120.*120.));
            }
            const double chance=x[27]>0 ? 1./(1.+std::exp(-.9*(12*x[78]+.8))) : 0.;
            offers.push_back({k,.53*aim+.5*chance+.2*Policy::value(x)+.055*x[77]+.06*x[79]});
        };
        for(auto k:shots::menu(s))consider(k);
        for(auto predk:pred)consider({int(std::lround(predk.kx)),int(std::lround(predk.ky))});
        std::sort(offers.begin(),offers.end(),[](auto a,auto b){return a.prior>b.prior;});
        std::vector<roll::Beam> top;
        for(auto candidate:offers) {
            bool distinct=true;
            for(auto& v:top)if(std::hypot(v.shot.x-candidate.shot.x,v.shot.y-candidate.shot.y)<65)distinct=false;
            if(distinct)top.push_back(candidate);
            if(top.size()==8)break;
        }
        double best=-10;shots::Shot k{0,0};
        for(auto& candidate:top) {
            double u=.90*candidate.prior+.58*roll::evaluate(root,s.idx,candidate.shot);
            if(u>best){best=u;k=candidate.shot;}
        }
        auto run=roll::chase(root,(k.x||k.y)?k.x:int(f.bvx),(k.x||k.y)?k.y:int(f.bvy),s.idx);
        p=run.goals[f.idx];
        if(s.idx==f.idx){p.kx=k.x;p.ky=k.y;}
    }
};
