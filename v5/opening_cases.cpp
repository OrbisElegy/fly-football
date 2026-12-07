#define main entry_main
#include "entry.hpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../v4/league_verify.cpp"

int main(int argc,char** argv){
    if(argc!=3)return 2;
    int us=std::stoi(argv[2]);
    auto replay=read_replay(argv[1]);
    MatchPlayer memory[2]{};
    for(int t=0;t<1200;++t){
        if(replay[t].kickoff==us){
            int stop=t;
            while(stop<1200 && stop<t+150 && replay[stop].goal<0)++stop;
            stop=std::min(stop+1,1200);
            for(int mode=0;mode<=2;++mode){
                MatchPlayer players[2]={memory[0],memory[1]};
                auto g=replay[t].g;
                int goal=-1,changed=-1;
                opening_enable=mode!=0;
                for(int i=t;i<stop;++i){
                    auto a=replay[i].action;
                    for(int j=0;j<2;++j){
                        int id=2*us+j;
                        a[id]=players[j].act(to_frame(g.observe(id)));
                        if(j==0 && players[j].opening_override && changed<0)changed=i;
                    }
                    if(mode==2 && changed>=0){
                        for(int j=2*(1-us);j<2*(1-us)+2;++j){
                            const auto& s=replay[i].g;
                            double dx=(g.bx-s.bx)-(g.px[j]-s.px[j]);
                            double dy=(g.by-s.by)-(g.py[j]-s.py[j]);
                            int sign=us?1:-1;
                            double ax=a[j].ax+sign*.045*dx, ay=a[j].ay+.045*dy;
                            double norm=std::max(1.,std::hypot(ax,ay)/40.);
                            a[j].ax=std::lround(ax/norm);a[j].ay=std::lround(ay/norm);
                        }
                    }
                    goal=g.step(a.data());if(goal>=0)break;
                }
                std::cout<<t<<' '<<mode<<' '<<replay[stop-1].goal<<' '<<changed<<' '<<goal<<'\n';
            }
        }
        opening_enable=false;
        for(int j=0;j<2;++j)memory[j].act(to_frame(replay[t].g.observe(2*us+j)));
    }
}
