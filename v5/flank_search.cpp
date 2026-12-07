#define main submitted_main
#include "../player-v4.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../v4/league_verify.cpp"
#include "flank.hpp"
int main(int argc,char** argv){
    if(argc!=3)return 2;
    const int us=std::stoi(argv[2]),id=2*us;
    const auto r=read_replay(argv[1]);
    MatchPlayer warm{};
    for(int t=0;t<1200;++t){
        if(r[t].kickoff==1-us){
            for(int sw:{5,8,11,14})for(int x:{4350,4950,5550,6150,6750})for(int y:{1000,1750,2500,3250}){
                auto g=r[t].g;auto motor=warm.motor;
                FlankDefense press{};int touch=-1,clear=0,closest=10000;
                press.switch_tick=sw;press.target_x=x;press.offset_y=y;
                for(int j=t;j<std::min(1200,t+29);++j){
                    auto a=r[j].action;auto f=to_frame(g.observe(id));auto p=plan(f);
                    if(press.route(f,p)){
                        std::array<float,MotorCircuit::WIDTH> z{};
                        motor.step(motor_sensors(f,p),z);auto acc=motor_readout(z,false);
                        a[id]={acc[0],acc[1],p.kx,p.ky,p.msg};
                        const auto& b=f.p[0];
                        auto dist=[&](int k){return std::hypot(f.p[k].x-f.bx,f.p[k].y-f.by);};
                        closest=std::min(closest,int(dist(0)));
                        if(!b.cd && dist(0)<=500. && (p.kx||p.ky)){
                            touch=j-t;clear=(!(!f.p[2].cd&&dist(2)<=500.)&&!(!f.p[3].cd&&dist(3)<=500.));break;
                        }
                    }else if(j>t+1)break;
                    g.step(a.data());
                }
                std::cout<<t<<' '<<sw<<' '<<x<<' '<<y<<' '<<touch<<' '<<clear<<' '<<closest<<'\n';
            }
        }
        warm.act(to_frame(r[t].g.observe(id)));
    }
}
