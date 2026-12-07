// Compare both players' complete outputs with an official match from tick zero.
#define main submission_entry
#include ENTRY
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"

int main(int argc,char** argv){
    if(argc<3 || !(argc%2))return 2;
    for(int i=1;i<argc;i+=2){
        auto replay=read_replay(argv[i]);
        const int seat=std::stoi(argv[i+1]);
        MatchPlayer players[2]{};
        int first=-1, differences=0;
        std::string first_change;
        for(int t=0;t<1200;++t){
            for(int slot=0;slot<2;++slot){
                auto& frame=replay[t];
                const int id=2*seat+slot;
                auto a=players[slot].act(to_frame(frame.g.observe(id)));
                auto ref=frame.action[id];
                if(a.ax!=ref.ax || a.ay!=ref.ay || a.kx!=ref.kx || a.ky!=ref.ky || a.msg!=ref.msg){
                    if(first<0){
                        first=t;
                        std::ostringstream detail;
                        detail<<slot<<":"<<a.ax<<","<<a.ay<<","<<a.kx<<","<<a.ky<<","<<a.msg
                              <<"/"<<ref.ax<<","<<ref.ay<<","<<ref.kx<<","<<ref.ky<<","<<ref.msg;
                        first_change=detail.str();
                    }
                    ++differences;
                }
            }
        }
        std::cout<<argv[i]<<' '<<seat<<' '<<(first_change.empty()?"equal":first_change)<<' '<<differences<<' '<<first<<'\n';
    }
}
