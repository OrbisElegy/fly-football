#define main soccer_baseline_main
#include "dynamic-entry.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"
// The reader supplies exact kickoff states, previous messages and opponent actions.
int main(int argc,char** argv){
    if(argc<3)return 2;
    int us=std::stoi(argv[2]);auto replay=read_replay(argv[1]);
    MatchPlayer history[2]{};
    for(int start=0;start<1200;++start){
        if(replay[start].kickoff==1-us){
            int end=start,recorded=-1;
            for(;end<std::min(1200,start+43);++end){
                if(replay[end].goal>=0){recorded=replay[end++].goal;break;}
            }
            std::cout<<start<<' '<<recorded;
            for(bool enabled:{false,true}){
                auto g=replay[start].g;
                MatchPlayer fly[]={history[0],history[1]};
                league_enabled=enabled;
                int goal=-1,first=-1,uncontested=0;
                for(int t=start;t<end;++t){
                    auto actions=replay[t].action;
                    for(int slot=0;slot<2;++slot){
                        int j=2*us+slot;auto f=to_frame(g.observe(j));
                        auto a=fly[slot].act(f);
                        if(slot==0 && first<0 && !f.p[0].cd && (a.kx||a.ky) &&
                           std::hypot(f.bx-f.p[0].x,f.by-f.p[0].y)<=500.){
                            first=t-start;uncontested=1;
                            for(int i=2;i<4;++i)if(!f.p[i].cd && std::hypot(f.bx-f.p[i].x,f.by-f.p[i].y)<=500.)uncontested=0;
                        }
                        actions[j]=a;
                    }
                    goal=g.step(actions.data());
                    if(goal>=0)break;
                }
                std::cout<<' '<<goal<<' '<<first<<' '<<uncontested;
            }
            std::cout<<'\n';
        }
        league_enabled=false;
        for(int slot=0;slot<2;++slot)history[slot].act(to_frame(replay[start].g.observe(2*us+slot)));
    }
    return 0;
}
