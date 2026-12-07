#define main original_player_main
#include "entry.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../../v4/league_verify.cpp"
struct Test{std::string name;int us,seed,start;MatchPlayer home[2];std::vector<Snapshot> tape;};
struct Result{int winner=-1,touch=-1,clean=0,clear=0;};

static Result play(const Test& c, int dynamic, int feedback){
    auto game=c.tape[0].g;MatchPlayer team[]={c.home[0],c.home[1]};ShortPassPress route[2];
    Result out;
    for(int t=0;t<int(c.tape.size());++t){
        auto a=c.tape[t].action;
        if(feedback)for(int i=0;i<2;++i){
            int j=2*(1-c.us)+i,flip=1-2*(1-c.us);auto& ref=c.tape[t].g;
            double dx=ref.px[j]+game.bx-ref.bx-game.px[j],dy=ref.py[j]+game.by-ref.by-game.py[j];
            double ax=flip*a[j].ax+.24*dx+.32*(ref.pvx[j]-game.pvx[j]);
            double ay=a[j].ay+.24*dy+.32*(ref.pvy[j]-game.pvy[j]);
            double norm=std::max(1.,std::hypot(ax,ay)/40.);
            a[j].ax=std::lround(flip*ax/norm);a[j].ay=std::lround(ay/norm);
            if(feedback>=2 && i==1 && (a[j].kx || a[j].ky) && t>6 && !game.cd[j] &&
               std::abs(a[j].ky)>500 && std::abs(a[j].kx)>290 &&
               std::hypot(double(game.px[j]-game.bx),double(game.py[j]-game.by))<=500){
                // A strong secondary return toward the other board, or a direct attempt on goal.
                if(feedback==2)a[j].ky=-a[j].ky;
                else{double x=(c.us==0?0:12000)-game.bx,y=4000-game.by,n=std::hypot(x,y);
                    a[j].kx=std::lround(flip*799*x/n);a[j].ky=std::lround(799*y/n);}
            }
        }
        for(int i=0;i<2;++i){
            int j=2*c.us+i;auto f=to_frame(game.observe(j));Plan p{};
            if(dynamic)a[j]=team[i].act(f);
            else if(route[i].route(f,p,front_x,spread,rear_x,rear_y,style)){
                std::array<float,MotorCircuit::WIDTH> z{};team[i].motor.step(motor_sensors(f,p),z);
                auto m=motor_readout(z,false);a[j]={m[0],m[1],p.kx,p.ky,0};
            }else if(t<10)a[j]=team[i].act(f);
            if(out.touch<0 && (a[j].kx||a[j].ky) && !f.p[0].cd && std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by)<=500.){
                out.touch=t;out.clean=1;
                for(int k:{2,3})if(!f.p[k].cd && std::hypot(f.p[k].x-f.bx,f.p[k].y-f.by)<=500.)out.clean=0;
            }
        }
        int before=game.bx;out.winner=game.step(a.data());
        if(out.touch>=0 && t-out.touch<=8 && (1-2*c.us)*(game.bx-before)>300)out.clear=1;
        if(out.winner>=0)break;
    }
    return out;
}
int main(int argc,char** argv){
    std::ifstream in(argv[1]);std::string name,file;int seed,us;
    std::vector<Test> cases;
    while(in>>name>>file>>seed>>us){
        auto replay=read_replay(file.c_str());MatchPlayer team[2]{};
        for(int t=0;t<1200;++t){
            if(replay[t].kickoff==1-us){
                bool hit=false;
                for(int k=t+2;k<std::min(1200,t+12);++k){
                    auto f=to_frame(replay[k].g.observe(2*us));
                    if(f.p[2].cd==5 && f.bvx>=350 && f.bvx<=420 && std::abs(f.bvy)<185 && std::abs(f.bx-6000)<1000)hit=true;
                }
                if(hit){int end=std::min(1200,t+57);for(int k=t+1;k<end;++k)if(replay[k].kickoff>=0){end=k;break;}
                    cases.push_back({name,us,seed,t,{team[0],team[1]},std::vector<Snapshot>(replay.begin()+t,replay.begin()+end)});}
            }
            for(int i:{0,1})team[i].act(to_frame(replay[t].g.observe(2*us+i)));
        }
    }
    if(argc==2){
        for(int a:{4800,6000,7300})for(int b:{-900,0,900})for(int c:{1450,2450,3450})
        for(int d:{-400,250,950})for(int e:{0,1}){
            front_x=a;spread=b;rear_x=c;rear_y=d;style=e;enabled=false;int sum[4]{};
            for(auto& game:cases){auto v=play(game,0,0);sum[0]+=v.touch>=0;sum[1]+=v.clean;sum[2]+=v.clear;sum[3]+=v.winner==1-game.us;}
            std::cout<<a<<' '<<b<<' '<<c<<' '<<d<<' '<<e;for(int s:sum)std::cout<<' '<<s;std::cout<<'\n';
        }
    }else{
        std::ifstream spec(argv[2]);spec>>enabled>>front_x>>spread>>rear_x>>rear_y>>style;
        for(auto& c:cases)for(int feed:{0,1,2,3}){
            auto z=play(c,1,feed);
            std::cout<<c.name<<' '<<c.seed<<' '<<c.us<<' '<<c.start<<' '<<feed<<' '<<z.winner<<' '<<z.touch<<' '<<z.clean<<' '<<z.clear<<'\n';
        }
    }
}
