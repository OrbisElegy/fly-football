#define main submission_main
#include "../../runs/v5/scout/pin-candidate.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../../v4/league_verify.cpp"
#define PIN_PRODUCTION_TEST
#include "pin_test.cpp"

int main(int argc,char**argv){
    auto r=read_replay(argv[1]);const int start=std::stoi(argv[2]),us=std::stoi(argv[3]),games=std::stoi(argv[4]);
    for(int kind:{0,1,2,3,4})for(int n=0;n<games;++n){
        int from=start+37*n;MatchPlayer bot[2]{};
        for(int t=0;t<from;++t)for(int j=0;j<2;++j){
            bot[j].act(to_frame(r[t].g.observe(2*us+j)));
            bot[j].release={};
        }
        auto g=r[from].g;
        int engaged=-1,first=-1,escape=-1,goal=-1,ymax=0;double closest=9999.;
        int side=g.by<4000?1:-1;
        for(int t=from;t<std::min(1200,from+145);++t){
            auto a=r[t].action;
            for(int j=0;j<2;++j){
                if(argc>5 && j)bot[j].release={};
                int p=2*us+j;auto f=to_frame(g.observe(p));a[p]=bot[j].act(f);
                if(bot[j].release.until>=t && engaged<0)engaged=t-from;
                if(engaged>=0){
                    double d=std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by);closest=std::min(closest,d);
                    if((a[p].kx||a[p].ky)&&d<=500.&&!f.p[0].cd&&first<0)first=t-from;
                }
            }
            for(int j=0;j<2;++j){
                int p=2*(1-us)+j;
                a[p]=guard(g,p,r[t],kind);
            }
            goal=g.step(a.data());
            if(engaged>=0) ymax=std::max(ymax,int(side>0?g.by:8000-g.by));
            if(first>=0 && ((side>0?g.by:8000-g.by)>1150 || goal==us)){escape=t-from+1;break;}
            if(goal>=0)break;
        }
        std::cout<<kind<<' '<<from<<' '<<engaged<<' '<<first<<' '<<escape<<' '<<goal<<' '<<closest<<' '<<ymax<<'\n';
    }
}
