#define main fly_entry
#include "pass-entry.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../../v4/league_verify.cpp"
#include "../../kit/train/bots.hpp"
#include <memory>
int main(int argc,char** argv){
    int us=std::atoi(argv[2]);std::string path=argv[1];int variant=std::atoi(argv[3]);
    auto rr=read_replay(argv[1]);std::array<MatchPlayer,2> mem{};
    for(int t=0;t<1200;++t){
        if(rr[t].kickoff==us){
            for(int level:{0,1}){
                auto g=rr[t].g;auto own=mem;option=variant;
                int winner=-1,scored=-1;bool changed=false;int lay=-1,back=-1,front=-1;
                for(int s=0;s<115 && t+s<1200;++s){
                    auto& orig=rr[t+s];auto a=orig.action;
                    if(level && s){
                        for(int j=2*(1-us);j<2*(1-us)+2;++j){
                            double flip=us?1.:-1.;
                            double dx=(g.bx-orig.g.bx)*flip-(g.px[j]-orig.g.px[j])*flip;
                            double dy=g.by-orig.g.by-(g.py[j]-orig.g.py[j]);
                            a[j].ax+=std::lround(std::clamp(.06*dx,-32.,32.));
                            a[j].ay+=std::lround(std::clamp(.06*dy,-32.,32.));
                        }
                    }
                    for(int slot=0;slot<2;++slot){
                        int j=2*us+slot;
                        auto f=to_frame(g.observe(j));a[j]=own[slot].act(f);
                        changed|=a[j].ax!=orig.action[j].ax||a[j].ay!=orig.action[j].ay||a[j].kx!=orig.action[j].kx||a[j].ky!=orig.action[j].ky;
                        if((a[j].kx||a[j].ky) && !f.p[0].cd && std::hypot(f.bx-f.p[0].x,f.by-f.p[0].y)<=500){
                            if(!slot && lay<0)lay=s;
                            if(slot && lay>=0 && back<0)back=s;
                            if(!slot && back>=0 && front<0)front=s;
                        }
                    }
                    winner=g.step(a.data());if(winner>=0){scored=s;break;}
                    if(orig.goal>=0)break;
                }
                std::cout<<t<<' '<<level<<' '<<winner<<' '<<scored<<' '<<lay<<' '<<back<<' '<<front<<' '<<changed<<'\n';
            }
        }
        option=0;for(int i=0;i<2;++i)mem[i].act(to_frame(rr[t].g.observe(2*us+i)));
    }
}
