#define main packaged_main
#include ENTRY
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"

// Logged opponents repeat their real command when the state matches the
// recording. Feedback brings their bodies back around the ball after a change.
static void track(soccer::Action& a,int j,const soccer::Game& g,const soccer::Game& ref,double gain){
    int dir=j<2?1:-1;
    double target_x=ref.px[j]+g.bx-ref.bx;
    double target_y=ref.py[j]+g.by-ref.by;
    double ax=dir*a.ax+gain*(.65*(target_x-g.px[j])+.70*(ref.pvx[j]-g.pvx[j]));
    double ay=a.ay+gain*(.65*(target_y-g.py[j])+.70*(ref.pvy[j]-g.pvy[j]));
    double scale=std::max(1.,std::hypot(ax,ay)/40.);
    if(gain>0 && (target_x!=g.px[j] || target_y!=g.py[j] || ref.pvx[j]!=g.pvx[j] || ref.pvy[j]!=g.pvy[j])){
        a.ax=std::lround(dir*ax/scale);a.ay=std::lround(ay/scale);
    }
}
int main(int argc,char**argv){
    if(argc<3)return 2;
    int us=std::stoi(argv[2]),enemy=1-us,ag[4][4]={};auto r=read_replay(argv[1]);
    MatchPlayer prev[2]{};int last=-300,checks=0,changes=0;
    for(int t=0;t<1200;++t){
        auto& base=r[t].g;
        int depth=std::min(base.by,8000-base.by);
        double dist=0.;
        for(int j=2*enemy;j<2*enemy+2;++j)dist=std::max(dist,std::hypot(base.px[j]-base.bx,base.py[j]-base.by));
        if(t-last>130 && t<1070 && (us?12000-base.bx:base.bx)<380 && depth>2200 && depth<2950 && dist<=680){
            last=t;
            for(int model=0;model<4;++model){
                MatchPlayer team[]={prev[0],prev[1]};auto g=base;int touched=-20;
                for(int k=t;k<t+108;++k){
                    auto a=r[k].action;
                    for(int i=0;i<2;++i){
                        int j=2*us+i,o=2*enemy+i;
                        a[j]=team[i].act(to_frame(g.observe(j)));
                        if((a[j].kx||a[j].ky) && !g.cd[j] && std::hypot(g.px[j]-g.bx,g.py[j]-g.by)<=500)touched=k;
                        track(a[o],o,g,r[k].g,std::array<double,4>{0.,.4,1.,2.}[model]);
                    }
                    int goal=g.step(a.data());
                    if(goal==enemy){++ag[model][2];break;}
                    if(goal==us || (k-touched<10 && (us?12000-g.bx:g.bx)>1400)){
                        ++ag[model][0];++ag[model][1];break;
                    }
                    if(k==t+107 && (std::min(g.by,8000-g.by)<2180 || (us?12000-g.bx:g.bx)>800))++ag[model][1];
                }
                ++ag[model][3];
            }
        }
        for(int i=0;i<2;++i){
            auto a=prev[i].act(to_frame(base.observe(2*us+i))),b=r[t].action[2*us+i];
            ++checks;changes+=a.ax!=b.ax||a.ay!=b.ay||a.kx!=b.kx||a.ky!=b.ky||a.msg!=b.msg;
        }
    }
    std::cout<<"decisions "<<checks<<" changed "<<changes<<" cases";
    for(int j=0;j<4;++j)std::cout<<" ["<<ag[j][0]<<','<<ag[j][1]<<','<<ag[j][2]<<','<<ag[j][3]<<']';
    std::cout<<'\n';
}
