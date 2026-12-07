// Tune a two-touch reception with the unmodified kit physics.
#include "soccer.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
using soccer::Game;using soccer::Action;
struct Setup{int back,landing,front,rear,brake;};
Action steer(double dx,double dy,double vx,double vy,double feedx=0){
    double ax=dx*.24+feedx-vx,ay=dy*.24-vy;
    double n=std::max(1.,std::hypot(ax,ay)/40.);
    return {std::lround(ax/n),std::lround(ay/n),0,0,0};
}
struct Score {int pin=0,clear=0,sum=0;};
void launch(Setup e,int seed,int defense,Score& s){
    Game g(soccer::Config(),seed,0);
    int sign=g.py[1]<4000.?1:-1;
    int ideal=e.landing;
    int ky=-sign*std::lround(((sign>0?g.by:8000-g.by)-150.)/13.96);
    int held=0,best=0;bool lost=false;
    for(int t=0;t<54;++t){
        Action a[4]{};double d=sign>0?g.by:8000.-g.by;
        bool wall=t>11 && d<490;
        for(int i=0;i<2;++i){
            double x=(wall?g.bx:ideal)+(i==0?e.front:-e.rear);
            double y=(sign>0?150.:7850.)+sign*(i==0?260.:205.);
            a[i]=steer(x-g.px[i],y-g.py[i],g.pvx[i],g.pvy[i],wall?80:0);
            if(!t && !i){a[i].kx=-e.back;a[i].ky=ky;}
            if(t>3 && d<e.brake && std::hypot(g.px[i]-g.bx,g.py[i]-g.by)<=500. && !g.cd[i]){
                a[i].kx=d>370?25:75;a[i].ky=-sign*int(std::clamp((d-150.)*.48,6.,180.));
            }
        }
        for(int i=2;i<4;++i){
            const bool chase=i==2 || defense==1;
            double tx=chase?g.bx+(defense==2?-950.:g.bvx*5.):g.cfg.w-1000.;
            double ty=chase?g.by+g.bvy*(defense==2?10.:4.):4000.;
            a[i]=steer(tx-g.px[i],ty-g.py[i],g.pvx[i],g.pvy[i]);a[i].ax=-a[i].ax;
            if(!g.cd[i] && std::hypot(g.px[i]-g.bx,g.py[i]-g.by)<=500.){
                a[i].kx=740;a[i].ky=sign*255;lost=true;
            }
        }
        g.step(a);
        bool pin=std::min(g.by,8000-g.by)<300. && std::max(std::hypot(g.px[0]-g.bx,g.py[0]-g.by),
            std::hypot(g.px[1]-g.bx,g.py[1]-g.by))<650. && std::hypot(g.bvx,g.bvy)<185.;
        held=pin?held+1:0;best=std::max(best,held);
    }
    s.pin+=best>=8;s.clear+=!lost;s.sum+=std::min(best,24);
}
int main(int argc,char**argv){
    int first=argc>1?std::atoi(argv[1]):78000,count=argc>2?std::atoi(argv[2]):24;
    for(int back:{180,220,260,300,340})for(int off:{-450,-200,0,200})
        for(int f:{200,350,490})for(int r:{220,370})for(int br:{350,540,820}){
            Setup e{back,int(6000-13.75*back+off),f,r,br};
            Score s{};for(int k=0;k<count;++k)for(int rival=0;rival<3;++rival)launch(e,first+k,rival,s);
            std::cout<<back<<' '<<off<<' '<<f<<' '<<r<<' '<<br<<' '<<s.pin<<' '<<s.clear<<' '<<s.sum<<'\n';
        }
}
