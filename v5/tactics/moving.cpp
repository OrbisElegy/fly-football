#define main submitted_bot
#include "entry.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"

struct Outcome {
    int touch=-1,exit=-1,won=-1,frames=0,active=0;
};
soccer::Action react(const soccer::Game& g,int id){
    auto f=to_frame(g.observe(id));auto p=plan(f);auto& b=f.p[0];
    double x=(p.tx-b.x)*.24-b.vx,y=(p.ty-b.y)*.24-b.vy;
    double n=std::max(1.,std::hypot(x,y)/40.);
    return {std::lround(x/n),std::lround(y/n),p.kx,p.ky,p.msg};
}
Outcome branch(const std::vector<Snapshot>& r,int us,int t,int end,const MatchPlayer* warm,int feed,bool on){
    auto g=r[t].g;MatchPlayer team[]={warm[0],warm[1]};Outcome o;int clear=0;bool switched=false;
    double side=r[t+1].g.bvy>0?-1.:1.;
    for(int j=t;j<std::min(1200,t+320);++j){
        auto a=r[j].action;const auto& ref=r[j].g;
        if(j>=end || (feed==2 && std::hypot(double(g.bx-ref.bx),double(g.by-ref.by))>600.))switched=true;
        for(int s=0;s<2;s++){
            int id=(1-us)*2+s,dir=us?1:-1;
            if(switched){a[id]=react(g,id);continue;}
            if(feed){
                double dx=ref.px[id]+g.bx-ref.bx-g.px[id],dy=ref.py[id]+g.by-ref.by-g.py[id];
                if(dx==0. && dy==0. && ref.pvx[id]==g.pvx[id] && ref.pvy[id]==g.pvy[id])continue;
                double ax=dir*a[id].ax+.24*dx+.32*(ref.pvx[id]-g.pvx[id]);
                double ay=a[id].ay+.24*dy+.32*(ref.pvy[id]-g.pvy[id]);
                double n=std::max(1.,std::hypot(ax,ay)/40.);
                a[id].ax=std::lround(dir*ax/n);a[id].ay=std::lround(ay/n);
            }
        }
        testing=on;
        for(int i:{0,1}){
            int id=2*us+i;auto f=to_frame(g.observe(id));a[id]=team[i].act(f);
            o.active+=team[i].using_moving;
            if(o.touch<0 && j>=t+26 && f.p[0].cd==0 && std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by)<=500. && (a[id].kx||a[id].ky))o.touch=j-t;
        }
        auto q=to_frame(g.observe(2*us));double d=std::min(q.by,8000.-q.by);
        if(j>=t+24 && d<=390 && std::hypot(q.bvx,q.bvy)<185 &&
            std::hypot(q.p[2].x-q.bx,q.p[2].y-q.by)<=690 && std::hypot(q.p[3].x-q.bx,q.p[3].y-q.by)<=690)o.frames++;
        if(o.touch>=0){
            clear=(side>0?g.by:8000.-g.by)>1100?clear+1:0;
            if(clear>=4 && o.exit<0)o.exit=j-t;
        }
        o.won=g.step(a.data());if(o.won>=0)break;
    }
    return o;
}
int main(int argc,char**argv){
    std::ifstream list(argv[1]);std::string file;int us,seed;
    std::vector<std::array<int,4>> configs;
    if(argc>2){std::ifstream spec(argv[2]);std::array<int,4> p;while(spec>>p[0]>>p[1]>>p[2]>>p[3])configs.push_back(p);}
    else for(int l:{600,950,1400,2000})for(int o:{750,1200,1700})for(int h:{9,15})for(int w:{0,1})configs.push_back({l,o,h,w});
    while(list>>file>>us>>seed){
        auto r=read_replay(file.c_str());MatchPlayer warm[2]{};
        for(int t=0;t<1200;t++){
            if(r[t].kickoff==1-us && t+1<1200){
                auto q=to_frame(r[t+1].g.observe(2*us));
                if(q.bvx>145. && q.bvx<375. && std::abs(q.bvy)>180. && std::abs(q.bvy)<380.){
                    int end=std::min(1200,t+320);for(int j=t;j<end;j++)if(r[j].goal>=0){end=j+1;break;}
                    for(auto cfg:configs){
                        lead=cfg[0];offset=cfg[1];hold=cfg[2];who=cfg[3];
                        for(int f=0;f<(argc>2?3:1);f++)for(int on=(argc>2?0:1);on<=1;on++){
                            auto v=branch(r,us,t,end,warm,f,on);
                            std::cout<<seed<<' '<<us<<' '<<t<<' '<<lead<<' '<<offset<<' '<<hold<<' '<<who<<' '<<f<<' '<<on<<' '<<v.won<<' '<<v.touch<<' '<<v.exit<<' '<<v.frames<<' '<<v.active<<'\n';
                        }
                    }
                }
            }
            testing=false;
            for(int i:{0,1})warm[i].act(to_frame(r[t].g.observe(2*us+i)));
        }
    }
}
