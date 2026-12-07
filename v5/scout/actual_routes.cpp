#define main submission_main
#include ENTRY
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"
int main(int argc,char** argv){
    int us=std::stoi(argv[2]);MatchPlayer fly[2]{};
    auto r=read_replay(argv[1]);int different=0;
    for(int t=0;t<1200;++t){
        for(int id=0;id<2;++id){
            int j=2*us+id;auto f=to_frame(r[t].g.observe(j));auto a=fly[id].act(f);auto ref=r[t].action[j];
            different+=a.ax!=ref.ax||a.ay!=ref.ay||a.kx!=ref.kx||a.ky!=ref.ky||a.msg!=ref.msg;
        }
        if(r[t].kickoff==us)std::cout<<t<<' '<<fly[0].layoff.trial<<' '<<fly[1].layoff.trial<<'\n';
    }
    std::cerr<<"different="<<different<<'\n';
}
