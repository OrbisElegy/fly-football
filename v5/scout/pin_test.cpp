#ifndef PIN_PRODUCTION_TEST
#define main fly_entry
#include "../../player-v4.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../../v4/league_verify.cpp"
#include <iomanip>
#endif

struct Dive {int stage=0,launched=0,round=0;};
struct Dials {int mode=0,offset=0,runway=1150,kick=1;};
static soccer::Action run_at(double tx,double ty,const Frame& f){
    auto& me=f.p[0];double dx=tx-me.x,dy=ty-me.y;
    double ax=dx*.25-me.vx,ay=dy*.25-me.vy;
    double n=std::max(1.,std::hypot(ax,ay)/40.);
    return {std::lround(ax/n),std::lround(ay/n),0,0,0};
}
static soccer::Action dive(const Frame& f,Dive& m,Dials v,soccer::Action old){
    int sign=f.by<4000?1:-1;double depth=sign>0?f.p[0].y:8000-f.p[0].y;
    const auto& me=f.p[0];
    bool plunge=v.mode==0 || (v.mode==1 && f.idx) || (v.mode==2 && !f.idx) || v.mode>=4;
    double x,y;
    if(plunge){
        double shift=v.offset*(f.idx?1:-1);
        if(v.mode==4 && m.round%2)shift=-shift;
        if(v.mode==5)shift=(f.idx?1:-1)*(m.stage?620.:140.);
        if(!m.stage){
            x=f.bx+shift+(v.mode==6?(f.idx?850.:-850.):0);
            y=v.runway+(v.mode==7?(f.idx?700.:0):0);
            if(std::abs(x-me.x)<230 && depth>=v.runway-180){
                m.stage=1;m.launched=f.t;
            }
        }
        if(m.stage){
            x=f.bx+shift+(v.mode==6?(f.idx?-520.:520.):0);
            y=-1000.;
            if(f.t-m.launched>21){m.stage=0;++m.round;}
        }
    }else if(v.mode==3 || (v.mode==2&&f.idx)){
        x=f.bx+(f.idx?580.:-580.);y=285.;
    }else return old;
    auto a=run_at(x,sign>0?y:8000-y,f);
    if(!me.cd && std::hypot(me.x-f.bx,me.y-f.by)<=500){
        a.kx=v.kick?360:765;a.ky=sign*(v.kick?710:210);
    }
    return a;
}
static int jmin(double a,double b){return a<b?0:1;}
static soccer::Action guard(const soccer::Game& g,int p,const Snapshot& ref,int kind){
    auto a=ref.action[p];if(!kind)return a;
    double flip=p<2?1.:-1.;
    if(kind==1 || kind>=3){
        double dx=(g.bx-ref.g.bx)-(g.px[p]-ref.g.px[p]);
        double dy=(g.by-ref.g.by)-(g.py[p]-ref.g.py[p]);
        a.ax+=std::lround(std::clamp(flip*(.10*dx+.35*(ref.g.pvx[p]-g.pvx[p])),-35.,35.));
        a.ay+=std::lround(std::clamp(.10*dy+.35*(ref.g.pvy[p]-g.pvy[p]),-35.,35.));
        if(kind>=3 && !g.cd[p] && std::hypot(g.px[p]-g.bx,g.py[p]-g.by)<=500) {
            int rival=(p/2^1)*2;
            double near=std::min(std::hypot(g.px[rival]-g.bx,g.py[rival]-g.by),
                                 std::hypot(g.px[rival+1]-g.bx,g.py[rival+1]-g.by));
            if(near<(kind==3?640.:500.)){
                int side=g.by<4000?1:-1;
                if(kind==3){a.kx=770;a.ky=-side*200;}
                else{a.kx=360;a.ky=-side*710;}
            }
        }
    }else{
        int sign=g.by<4000?1:-1;
        auto ax=(g.bx+(p==2?-290.:290.)-g.px[p])*.35-g.pvx[p];
        auto ay=(g.by+sign*138.-g.py[p])*.24-g.pvy[p]-sign*20.;
        double norm=std::max(1.,std::hypot(ax,ay)/40.);
        a.ax=std::lround(flip*ax/norm);a.ay=std::lround(ay/norm);
        if(!g.cd[p] && std::hypot(g.px[p]-g.bx,g.py[p]-g.by)<=500){
            if(std::abs(g.bvx)>35 || std::abs(g.bvy)>38){a.kx=int(-flip*g.bvx*.7);a.ky=-sign*12;}
            else if(!a.kx&&!a.ky){a.kx=0;a.ky=-sign*3;}
        }
    }
    return a;
}
struct Outcome {int first=-1,eligible=0,free=0,escape=0;double nearest=9000.;};
static Outcome sim(std::vector<Snapshot>& r,int start,Dials v,int feedback,bool on){
    auto g=r[start].g;int us=0;std::array<Dive,2> movement{};Outcome o;
    for(int t=start;t<std::min(1200,start+115);++t){
        auto a=r[t].action;
        for(int j=0;j<2;++j){
            auto f=to_frame(g.observe(j));auto& me=f.p[0];
            if(on)a[j]=dive(f,movement[j],v,a[j]);
            double d=std::hypot(me.x-f.bx,me.y-f.by);o.nearest=std::min(o.nearest,d);
            if(d<=500&&!me.cd&&(a[j].kx||a[j].ky)){o.eligible++;if(o.first<0)o.first=t-start;
                if((g.cd[2]||std::hypot(g.px[2]-g.bx,g.py[2]-g.by)>500)&&
                   (g.cd[3]||std::hypot(g.px[3]-g.bx,g.py[3]-g.by)>500))o.free=1;}
        }
        for(int j=2;j<4;++j)a[j]=guard(g,j,r[t],feedback);
        int goal=g.step(a.data());
        if(o.first>=0 && (g.by>1150 || (goal>=0 && goal==us))){o.escape=1;break;}
        if(goal>=0)break;
    }
    return o;
}
#ifndef PIN_PRODUCTION_TEST
int main(int argc,char** argv){
    auto r=read_replay(argv[1]);auto first=std::stoi(argv[2]);
    for(int mode=-1;mode<=7;++mode)for(int off:{0,130,260,420})for(int h:{850,1350,1900,2600})for(int k:{0,1}){
        if(mode<0 && (off || h!=850 || k))continue;
        Dials v{mode,off,h,k};
        for(int feedback:{0,1,2}){
            int touched=0,escaped=0,clean=0;double nearest=0,dt=0;
            for(int s=0;s<8;++s){auto o=sim(r,first+s*60,v,feedback,mode>=0);
                touched+=o.first>=0;clean+=o.free;escaped+=o.escape;nearest+=o.nearest;dt+=o.first>=0?o.first:115;}
            std::cout<<mode<<' '<<off<<' '<<h<<' '<<k<<' '<<feedback<<' '<<touched<<' '<<clean<<' '<<escaped<<' '<<nearest/8<<' '<<dt/8<<'\n';
        }
    }
}
#endif
