#pragma once
namespace pressing {
constexpr int width=60,choices=24,stride=5;
using State=std::array<float,width>;
struct Scene {
    const Frame& f;
    field::Path path;
    int eta[4],enemy,mate,goal;
    double sy;
    explicit Scene(const Frame& f):f(f),sy(f.by>=4000?1.:-1.) {
        goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
        auto tab=field::reach_table(f);
        for(int j=0;j<4;++j) eta[j]=field::arrival(path,tab[j],f.p[j].cd);
        auto first=[&](int i,int j){return eta[i]<eta[j]||(eta[i]==eta[j]&&
              std::hypot(f.bx-f.p[i].x,f.by-f.p[i].y)<=std::hypot(f.bx-f.p[j].x,f.by-f.p[j].y))?i:j;};
        enemy=first(2,3);mate=first(0,1);
    }
    const soccer::BallPt& at(int t)const{return path[std::clamp(t,0,int(path.size())-1)];}
    State features()const {
        State s{};int n=0;
        auto add=[&](double v){s[n++]=float(std::clamp(v,-4.,4.));};
        add(f.idx);add(f.bx/6000.-1);add(sy*(f.by-4000)/4000);add(f.bvx/800);add(sy*f.bvy/800);
        add(goal);add(std::min(1.,f.left/200.));add(std::clamp(f.my-f.opp,-2,2));add(enemy==2);add(mate==0);
        for(int j=0;j<4;++j){auto& b=f.p[j];double dx=f.bx-b.x,dy=f.by-b.y,d=std::max(1.,std::hypot(dx,dy));
            add(b.x/6000-1);add(sy*(b.y-4000)/4000);add(b.vx/360);add(sy*b.vy/360);add(b.cd/5.);
            add(d/6000);add(dx/d);add(sy*dy/d);add(std::min(40,eta[j])/30.);}
        for(int t:{4,9,18}){auto& b=at(t);add((b.x-f.p[0].x)/4000);add(sy*(b.y-f.p[0].y)/4000);add(b.vx/800.);add(sy*b.vy/800.);}
        add((eta[enemy]-std::min(eta[0],eta[1]))/12.);add(f.p[0].x<f.p[1].x);
        return s;
    }
    void position(Plan& p,int a)const {
        const auto& b=f.p[0];const auto& q=at(eta[enemy]);
        const auto& other=f.p[5-enemy];
        double x=p.tx,y=p.ty;int horizon=4;
        if(a==0)return;
        if(a==1){x=b.x;y=b.y;horizon=10;}
        else if(a<=9){double theta=(a-2)*6.28318530718/8;
            x=b.x+850*std::cos(theta);y=b.y+850*sy*std::sin(theta);horizon=1;}
        else if(a<=14){horizon=a==10?eta[0]:a==11?eta[enemy]:a==12?6:a==13?13:23;
            const auto& dest=at(horizon);x=dest.x;y=dest.y;}
        else if(a<=18){double blend=std::array<double,4>{0,.35,.72,1.}[a-15];
            x=(1-blend)*q.x+blend*(other.x+4*other.vx)-430;
            y=(1-blend)*q.y+blend*(other.y+4*other.vy);horizon=std::clamp(eta[enemy],4,12);}
        else if(a<=21){double fraction=std::array<double,3>{.12,.44,.74}[a-19];
            x=std::clamp(fraction*q.x,340.,6950.);y=4000.+(q.y-4000.)*x/std::max(500.,double(q.x));horizon=5;}
        else {x=q.x+(a==22?850:-850);y=q.y+(b.y<q.y?-625:625);horizon=8;}
        horizon=std::clamp(horizon,1,field::horizon);
        p.tx=x-(field::geo.coast[horizon]-4)*b.vx;p.ty=y-(field::geo.coast[horizon]-4)*b.vy;
    }
};
}
