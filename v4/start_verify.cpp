#define main packaged_main
#include ENTRY
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"
#include <iomanip>

int main(int argc,char**argv){
    if(argc<3)return 2;
    int us=std::stoi(argv[2]),enemy=1-us;auto r=read_replay(argv[1]);MatchPlayer prev[2]{};
    for(int t=0;t<1190;++t){
        auto& base=r[t].g;
        if(r[t].kickoff==enemy){
            MatchPlayer team[]={prev[0],prev[1]};auto g=base;
            int first=-1,goal=-1,pin=0;
            int power=std::abs(r[t].action[2*enemy].ky);
            int end=t+std::min(power>590?44:160,1200-t);
            // Stop the comparison at the next recorded kickoff; further
            // commands there belong to an unrelated field configuration.
            for(int k=t;k<end;++k){
                if(k>t && r[k].kickoff>=0)break;
                auto a=r[k].action;
                for(int i=0;i<2;++i){
                    int j=2*us+i;a[j]=team[i].act(to_frame(g.observe(j)));
                    if(first<0 && !g.cd[j] && (a[j].kx||a[j].ky) && std::hypot(g.px[j]-g.bx,g.py[j]-g.by)<=500.)
                        first=k-t;
                }
                double x=enemy?12000.-g.bx:g.bx,d=std::min(g.by,8000-g.by);
                double gap=std::min({d-150.,(11000.-x+d)*.7071-150.,11850.-x});
                if(gap<240. && std::hypot(g.bvx,g.bvy)<150. &&
                   std::max(std::hypot(g.px[2*enemy]-g.bx,g.py[2*enemy]-g.by),
                            std::hypot(g.px[2*enemy+1]-g.bx,g.py[2*enemy+1]-g.by))<650.)++pin;
                goal=g.step(a.data());if(goal>=0)break;
            }
            std::cout<<t<<' '<<power<<' '<<first<<' '<<pin<<' '<<goal<<'\n';
        }
        for(int i=0;i<2;++i)prev[i].act(to_frame(base.observe(2*us+i)));
    }
}
