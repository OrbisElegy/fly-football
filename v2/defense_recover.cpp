#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#include "lab.cpp"
#include "defense_perimeter.hpp"
struct Trial {
    DefensePerimeter perimeter;
    MotorCircuit fly;
    int escape=-50,sign=1;
    soccer::Action act(const soccer::Obs& o,int speed) {
        auto f=to_frame(o);auto p=plan(f);
        if(f.my>=f.opp)perimeter.adjust(f,p,f.my==f.opp,f.my==f.opp && f.left<=8);
        if(f.t<26 && f.p[f.idx^1].x<f.bx-1200 && std::abs(f.bx-6000)<20) {
            const auto& enemy=f.p[2];const auto& holder=f.p[f.idx];
            double d=std::hypot(enemy.x-f.bx,enemy.y-f.by);
            double closing=-((enemy.x-f.bx)*enemy.vx+(enemy.y-f.by)*enemy.vy)/std::max(1.,d);
            if(speed>0 && !holder.cd && std::hypot(holder.x-f.bx,holder.y-f.by)<=500.
               && std::hypot(f.bvx,f.bvy)<15 && d<1220 && closing>48 && f.t-escape>10) {
                escape=f.t;sign=f.by>enemy.y?1:-1;
            }
            if(f.t==escape && f.idx==0) {
                if(speed<500){p.kx=0;p.ky=sign*speed;}
                else {p.kx=-speed;p.ky=std::lround(.13*(f.p[1].y-f.by));}
            }
        }
        if(speed<500 && f.t-escape>=0 && f.t-escape<6 && f.idx==0) {
            p.tx=f.bx-445.;p.ty=f.by+sign*400.+3*f.bvy;
        }
        if(!f.t)fly.reset();std::array<float,MotorCircuit::WIDTH> phi{};
        fly.step(motor_sensors(f,p),phi);auto mv=motor_readout(phi,false);
        return {mv[0],mv[1],p.kx,p.ky,p.msg};
    }
};
#ifndef DEFENSE_RECOVER_LIBRARY
int main(int argc,char**argv) {
    int start=std::atoi(argv[1]),n=std::atoi(argv[2]),sp=std::atoi(argv[3]);
    for(int seed=start;seed<start+n;++seed) {
        soccer::Game g(soccer::Config{},seed,0);std::array<Trial,2> team{};
        while(!g.over) {
            std::array<soccer::Action,4>a;
            for(int j=0;j<4;++j)a[j]=j<2?team[j].act(g.observe(j),sp):astra_action(g,j);
            g.step(a.data());
        }
        std::cout<<seed<<","<<sp<<","<<g.score[0]<<","<<g.score[1]<<","<<team[0].escape<<std::endl;
    }
}
#endif
