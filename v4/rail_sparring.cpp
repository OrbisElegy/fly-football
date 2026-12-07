// Local sparring approximation based on the two PRTS replays for seed 602712.
#include "../src/field.inc"
#include <iostream>
#include <sstream>
#include <string>

struct RailSparring {
    int gathering=-1, side=1;
    double landing=2450;

    soccer::Action act(const Frame& f) {
        const Body& me=f.p[0];
        const bool kickoff=f.bx==6000 && f.bvx==0 && f.bvy==0 &&
            f.p[f.idx].x==5500 && f.p[f.idx].y==f.by && f.p[f.idx^1].x==2000;
        Plan p=plan(f);
        double ux=0,uy=0;
        if(kickoff){
            side=f.by<=4400?1:-1;
            gathering=f.t+26; landing=2450;
        }
        if(f.t<=gathering){
            const double depth=side>0?f.by:8000-f.by;
            p.tx=landing+(f.idx==0?310:-360);
            p.ty=(side==1?150.:7850.)+side*(f.idx==0?340.:250.);
            p.kx=kickoff && f.idx==0?-260:0;
            p.ky=kickoff && f.idx==0?-side*int(std::lround((depth-150)/13.96)):0;
            if(depth<400 && std::hypot(me.x-f.bx,me.y-f.by)<500 && !me.cd){
                p.kx=100; p.ky=-side*6;
            }
            if(depth<320 && std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by)<900 &&
                std::hypot(f.p[1].x-f.bx,f.p[1].y-f.by)<900)gathering=-1;
        }
        const double depth=std::min(f.by,8000.-f.by);
        const int sign=f.by<4000?1:-1;
        const double side_gap=depth-150,bevel=(11000-f.bx+depth)*.70710678-150,end=11850-f.bx;
        const double gap=std::min({side_gap,bevel,end});
        if(f.t>gathering && gap<330 && f.bx>950 &&
           std::min(std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by),std::hypot(f.p[1].x-f.bx,f.p[1].y-f.by))<1250){
            const double edge=std::exp((gap-side_gap)/130),corner=std::exp((gap-bevel)/130);
            const double line=std::exp((gap-end)/130);
            double tx=edge+.707*corner,ty=.707*corner+line,n=std::hypot(tx,ty);
            tx/=n;ty/=n;
            const bool front=(me.x-f.p[1].x)*tx+(me.y-f.p[1].y)*sign*ty>0;
            bool holding=f.bx>11500 && depth>=2450;
            double dist=holding?(front?310:-310):(front?215:-350);
            double inward=holding?180:(front?330:255);
            p.tx=f.bx+dist*tx-inward*ty;
            p.ty=f.by+sign*(dist*ty+inward*tx);
            double speed=holding?0:std::clamp(f.bvx*tx+sign*f.bvy*ty+28.,30.,130.);
            ux=speed*tx; uy=sign*speed*ty;
            p.kx=p.ky=0;
            if(!me.cd && std::hypot(me.x-f.bx,me.y-f.by)<=500){
                int kick=holding?0:100;
                p.kx=std::lround(kick*tx+6*ty);
                p.ky=std::lround(sign*(kick*ty-6*tx));
                if(f.left<=9 && f.bx>11461 && depth>2250){
                    int ky=int(std::max(0.,3035.-depth));
                    if(ky<798){p.kx=int(std::sqrt(799.*799.-ky*ky));p.ky=sign*ky;}
                }
            }
        }
        double ax=(p.tx-me.x)*.23+ux*1.16-me.vx,ay=(p.ty-me.y)*.23+uy*1.16-me.vy;
        double norm=std::max(1.,std::hypot(ax,ay)/40.);
        return {std::lround(ax/norm),std::lround(ay/norm),p.kx,p.ky,0};
    }
};

int main(){
    std::string line;
    for(int j=0;j<7;++j)if(!std::getline(std::cin,line))return 1;
    Frame f{};
    std::istringstream(line)>>f.idx;
    RailSparring player;
    while(std::cin>>f.t>>f.left>>f.my>>f.opp>>f.msg>>f.bx>>f.by>>f.bvx>>f.bvy){
        for(auto& p:f.p)std::cin>>p.x>>p.y>>p.vx>>p.vy>>p.cd;
        auto a=player.act(f);
        std::cout<<a.ax<<' '<<a.ay<<' '<<a.kx<<' '<<a.ky<<" 0"<<std::endl;
    }
}
