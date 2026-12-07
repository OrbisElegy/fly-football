#pragma once
#include "shots.hpp"
#include "defense_end_weights.inc"
#if __has_include("defense_wing_weights.inc")
#include "defense_wing_weights.inc"
#endif
namespace defense_finish {
inline int striker_for(const Frame& f) {
    // Both players independently reproduce the striker choice in the same team order.
    int striker=-1;
    for(int idx=0;idx<2;++idx) {
        int j=idx^f.idx;
        const auto& b=f.p[j];
        if(b.cd==0 && std::hypot(b.x-f.bx,b.y-f.by)<=500.)striker=j;
        if(striker>=0 && f.p[striker].x<f.bx)break;
    }
    return striker;
}
inline bool release(const Frame& f,Plan& p,int minimum,bool wing=false) {
    int striker=striker_for(f);
    if(striker<0 || std::hypot(f.bvx,f.bvy)>80.) return false;
    Frame s=f;
    if(striker!=0){std::swap(s.p[0],s.p[1]);s.idx^=1;}
    s.left=std::min(s.left,40);
    shots::Situation state(s);
    auto menu=shots::menu(s);field::Path path;
    double best=-100;
    shots::Shot chosen{};
    for(int i=1;i<int(menu.size());++i) {
        if(i>51) {
            int angle=(i-52)/5, speed=(i-52)%5;
            if(wing) {
                if(speed!=0 && !(speed==2 && angle%2==0) && !(speed>=3 && angle%4==0))continue;
            } else if(i%5!=2 || menu[i].x<0)continue;
        }
        const auto features=state.encode(menu[i],path);
        double score=0;
#if __has_include("defense_wing_weights.inc")
        if(wing)score=defense_wing_model::score(features);else
#endif
        score=defense_end_model::score(features);
        if(score>best){best=score;chosen=menu[i];}
    }
    if(best<minimum/100.)return false;
    p.kx=striker==0?chosen.x:0;p.ky=striker==0?chosen.y:0;
    return true;
}
struct Window { double margin=-1e9; int kx=0,ky=0,length=0; };
inline Window shooting_window(const Frame& f,double acceleration) {
    Window best;int striker=striker_for(f);
    if(striker<0)return best;
    const auto& b=f.p[striker];
    field::Path path;
    for(int aim=3010;aim<=4990;aim+=90)for(int bank:{0,1,-1}) {
        double dy=aim-f.by;
        if(bank>0)dy=7850.-f.by+(7850.-aim)/.8;
        if(bank<0)dy=150.-f.by-(aim-150.)/.8;
        auto k=shots::aimed(12015.-f.bx,dy,800);
        if(field::trajectory(f,k.x,k.y,path)!=1 || int(path.size())-1>f.left)continue;
        double margin=1e6;
        for(int t=1;t<int(path.size());++t) {
            const auto& q=path[t];
            for(int j=0;j<4;++j) {
                const auto& p=f.p[j];
                double x=std::clamp(p.x+p.vx*field::geo.coast[t],300.,11700.);
                double y=std::clamp(p.y+p.vy*field::geo.coast[t],300.,7700.);
                double d=std::hypot(x-q.x,y-q.y);
                if(j>=2)margin=std::min(margin,d-500.-acceleration*field::geo.radius[t]);
                else if(t<5)margin=std::min(margin,d-450.+std::max(0,t-1)*28.);
            }
        }
        if(margin>best.margin)best={margin,k.x,k.y,int(path.size())-1};
    }
    return best;
}
inline bool shoot_window(const Frame& f, Plan& p, double acceleration,double cutoff) {
    if(f.left<3 || std::hypot(f.bvx,f.bvy)>80.)return false;
    auto best=shooting_window(f,acceleration);
    if(!best.kx)return false;
    if(best.margin<cutoff && f.left>best.length+1)return false;
    bool take=striker_for(f)==0;
    p.kx=take?best.kx:0;p.ky=take?best.ky:0;
    return true;
}
// A release toward a side board can return to a moving teammate beyond the
// nearest marker. Rank the reachable receiving points before committing.
inline bool give_and_go(const Frame& f,Plan& p,double pressure,double lane) {
    const int striker=striker_for(f);
    if(striker<0)return false;
    Frame s=f;
    if(striker==1){std::swap(s.p[0],s.p[1]);s.idx^=1;}
    const auto tab=field::reach_table(s);
    const auto& recv=s.p[1];
    double best=-1e10;shots::Shot chosen{};
    field::Path path;
    for(int a=0;a<96;++a)for(int speed:{440,620,800}) {
        const double u=6.28318530718*a/96.;
        auto shot=shots::aimed(std::cos(u),std::sin(u),speed);
        if(shot.x<-160)continue;
        if(field::trajectory(s,shot.x,shot.y,path)<0)continue;
        int it=field::arrival(path,tab[1],std::max(1,recv.cd));
        if(it>23 || it>=int(path.size()) || it>f.left-4)continue;
        const int en=std::min(field::arrival(path,tab[2],1),field::arrival(path,tab[3],1));
        // The ball must clear both bodies cleanly on release.
        const auto q=path[it];
        double clear=1000;
        for(int t=1;t<=std::min(3,it);++t){
            for(int j=0;j<2;++j) {
                const auto& body=s.p[j];
                clear=std::min(clear,std::hypot(body.x+field::geo.coast[t]*body.vx-path[t].x,
                                               body.y+field::geo.coast[t]*body.vy-path[t].y)-453.);
            }
        }
        double lead=std::clamp(double(en-it),-7.,6.);
        double value=.85*q.x-.21*std::abs(q.y-4000.) + 270.*lead
                -it*28.+std::min(0.,clear)*11.;
        if(q.x<s.bx+400)value-=2300.;
        // A lateral reception lets the striker attack the far post. A receiver
        // beyond the marked body's x-coordinate already has a clear running lane.
        double ahead=std::min(s.p[2].x,s.p[3].x)-q.x;
        value-=pressure*std::max(0.,ahead);
        value-=lane*std::abs(std::abs(q.y-4000.)-1450.);
        if(value>best){best=value;chosen=shot;}
    }
    if(!chosen.x && !chosen.y)return false;
    p.kx=striker==0?chosen.x:0;p.ky=striker==0?chosen.y:0;return true;
}
}
