#define main submission_entry
#include "entry.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"
struct Counts {int winner=-1,goal_age=-1,touch=-1,clean=0,used=0,reactive_at=-1;};

soccer::Action chase(const soccer::Game& g,int id){
    auto f=to_frame(g.observe(id));auto p=plan(f);auto& b=f.p[0];
    double x=(p.tx-b.x)*.24-b.vx,y=(p.ty-b.y)*.24-b.vy;
    double n=std::max(1.,std::hypot(x,y)/40.);
    return {std::lround(x/n),std::lround(y/n),p.kx,p.ky,p.msg};
}
Counts branch(const std::vector<Snapshot>& r,int us,int t,int old_end,MatchPlayer* warm,bool enabled,int feedback){
    auto g=r[t].g;MatchPlayer team[]={warm[0],warm[1]};Counts c;
    use_flank=enabled;bool switched=false;
    for(int j=t;j<std::min(t+70,1200);++j){
        auto a=r[j].action;
        if(j>=old_end)switched=true;
        if(feedback==2 && std::hypot(double(g.bx-r[j].g.bx),double(g.by-r[j].g.by))>650)switched=true;
        if(switched && c.reactive_at<0)c.reactive_at=j-t;
        for(int slot=0;slot<2;++slot){
            int player=2*(1-us)+slot,dir=us?1:-1;
            if(switched){a[player]=chase(g,player);continue;}
            if(feedback){
                auto& ref=r[j].g;
                double dx=ref.px[player]+g.bx-ref.bx-g.px[player],dy=ref.py[player]+g.by-ref.by-g.py[player];
                double ax=dir*a[player].ax+.24*dx+.32*(ref.pvx[player]-g.pvx[player]);
                double ay=a[player].ay+.24*dy+.32*(ref.pvy[player]-g.pvy[player]);
                double n=std::max(1.,std::hypot(ax,ay)/40.);
                a[player].ax=std::lround(dir*ax/n);a[player].ay=std::lround(ay/n);
            }
        }
        for(int i:{0,1}){
            int id=2*us+i;auto f=to_frame(g.observe(id));a[id]=team[i].act(f);c.used+=team[i].active_flank;
            if(c.touch<0 && (a[id].kx||a[id].ky) && !f.p[0].cd && std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by)<=500.){
                c.touch=j-t;c.clean=1;
                for(int k:{2,3})if(!f.p[k].cd && std::hypot(f.p[k].x-f.bx,f.p[k].y-f.by)<=500.)c.clean=0;
            }
        }
        c.winner=g.step(a.data());if(c.winner>=0){c.goal_age=j-t;break;}
    }
    return c;
}
int main(int argc,char** argv){
    if(argc<2)return 2;
    std::ifstream list(argv[1]);std::string bot,file;int seed,us;
    while(list>>bot>>file>>seed>>us){
        auto r=read_replay(file.c_str());MatchPlayer warm[2]{};
        for(int t=0;t<1200;++t){
            if(r[t].kickoff==1-us && t+1<1200){
                auto first=to_frame(r[t+1].g.observe(2*us));
                if(first.p[2].cd==5 && first.bvx>=-45 && first.bvx<=65 && std::abs(first.bvy)>=115 && std::abs(first.bvy)<=235){
                    int end=std::min(t+70,1200),recorded=-1;
                    for(int i=t;i<end;++i){if(r[i].goal>=0){recorded=r[i].goal;end=i+1;break;}if(i>t && r[i].kickoff>=0){end=i;break;}}
                    for(int f:{0,1,2})for(bool enabled:{false,true}){
                        auto c=branch(r,us,t,end,warm,enabled,f);
                        std::cout<<bot<<' '<<seed<<' '<<us<<' '<<t<<' '<<recorded<<' '<<f<<' '<<enabled<<' '
                                 <<c.winner<<' '<<c.goal_age<<' '<<c.touch<<' '<<c.clean<<' '<<c.used<<' '<<c.reactive_at<<'\n';
                    }
                }
            }
            use_flank=false;
            for(int i:{0,1})warm[i].act(to_frame(r[t].g.observe(2*us+i)));
        }
    }
}
