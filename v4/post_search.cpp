// Compare coordinated runs into real trapped positions in the kit's physics.
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>

struct Case {soccer::Game game;int team;std::array<std::array<soccer::Action,2>,104> opponent;};
struct Experiment {int aim,dist,phase,partner,swap;};
struct Stats {int clear=0,safe=0,goals=0;};
void run(const Case& c,const Experiment& e,Stats& result,bool recorded){
    auto g=c.game;const int us=1-c.team,dir=us?-1:1;
    int take=-100;
    for(int t=0;t<104;++t){
        soccer::Action act[4]{};
        double x=us?12000-g.bx:g.bx,y=g.by,n=y<4000?1:-1;
        for(int j=0;j<2;++j){
            int p=2*c.team+j;act[p]=c.opponent[t][j];
            if(!recorded){
                double px=us?12000-g.px[p]:g.px[p],py=g.py[p];
                bool front=(py-g.py[2*c.team+(j^1)])*n>0;
                double ax=(300.-px)*.24-g.pvx[p]*dir, ay=(y+n*(front?300:-300)-py)*.24-g.pvy[p];
                double norm=std::max(1.,std::hypot(ax,ay)/40.);
                act[p]={std::lround(-ax/norm),std::lround(ay/norm),0,0,0};
                if(!g.cd[p] && std::hypot(px-x,py-y)<=500){
                    act[p].kx=6;act[p].ky=std::lround(std::clamp(n*(front?8.:-8.)+.55*(c.game.by-y),-80.,80.));
                }
            }
            p=2*us+j;double px=us?12000-g.px[p]:g.px[p],py=g.py[p];
            double tx=0,ty=y;bool runner=((j^e.swap)==0);
            int phase=(t+e.phase+(runner?0:16))%34;
            if(runner || e.partner==2){
                bool load=phase<14;
                tx=load?e.dist:-700.;
                ty=y+n*(runner?e.aim:-e.aim);
            }else if(e.partner==0){
                tx=100;ty=y-n*840;
            }else if(e.partner==1){
                tx=120;ty=y+n*640;
            }else{
                tx=100;ty=y+n*(j?200.:-200.);
            }
            double ax=(tx-px)*.24-dir*g.pvx[p],ay=(ty-py)*.24-g.pvy[p];
            double norm=std::max(1.,std::hypot(ax,ay)/40.);
            act[p]={std::lround(ax/norm),std::lround(ay/norm),0,0,0};
            if(!g.cd[p] && std::hypot(px-x,py-y)<=500){
                act[p].kx=790;act[p].ky=n*90;take=t;
            }
        }
        int goal=g.step(act);
        if(goal==c.team){++result.goals;break;}
        if(goal==us || (t-take<12 && (us?12000-g.bx:g.bx)>1400)){++result.clear;++result.safe;break;}
        if(t==103 && (std::min(g.by,8000-g.by)<2180 || (us?12000-g.bx:g.bx)>800))++result.safe;
    }
}
int main(int argc,char**argv){
    std::ifstream input(argv[1]);std::vector<Case> scenes;
    int side;
    while(input>>side){
        Case c;c.team=side;auto& g=c.game;
        input>>g.t>>g.score[0]>>g.score[1]>>g.bx>>g.by>>g.bvx>>g.bvy;g.last_kick_t=g.t;
        for(int j=0;j<4;++j)input>>g.px[j]>>g.py[j]>>g.pvx[j]>>g.pvy[j]>>g.cd[j];
        for(auto& a:c.opponent)for(auto& p:a)input>>p.ax>>p.ay>>p.kx>>p.ky;
        scenes.push_back(c);
    }
    for(int aim:{-550,-280,0,280,550})for(int d:{1500,2500,3700})for(int ph:{0,10})
        for(int partner:{0,1,2,3})for(int swap:{0,1}){
            Experiment e{aim,d,ph,partner,swap};Stats a{},b{};
            for(const auto& c:scenes){run(c,e,a,true);run(c,e,b,false);}
            std::cout<<aim<<' '<<d<<' '<<ph<<' '<<partner<<' '<<swap<<' '<<scenes.size()<<' '
                     <<a.clear<<' '<<a.safe<<' '<<a.goals<<' '<<b.clear<<' '<<b.safe<<' '<<b.goals<<'\n';
        }
    return 0;
}
