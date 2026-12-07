struct RailPossession {
    int gathering=-1, side=1, start=-1;

    static void touch(const Frame& f,Plan& p,double tx,double ty,int sign,bool hold){
        int eligible=-1;
        for(int id=0;id<2;++id){
            const auto& b=f.p[id^f.idx];
            if(!b.cd && std::hypot(b.x-f.bx,b.y-f.by)<=500.){eligible=id;break;}
        }
        p.kx=p.ky=0;
        if(eligible!=f.idx)return;
        soccer::Game state;
        state.bx=int(f.bx);state.by=int(f.by);state.bvx=int(f.bvx);state.bvy=int(f.bvy);
        state.t=64;state.last_kick_t=64;
        soccer::Action act[4]{};
        for(int i=0;i<4;++i){
            const auto& b=f.p[i<2?(i^f.idx):i];
            state.px[i]=int(b.x);state.py[i]=int(b.y);
            state.pvx[i]=int(b.vx);state.pvy[i]=int(b.vy);state.cd[i]=b.cd;
        }
        double best=-1e30;
        for(int k:{-175,-105,-65,-35,-15,0,20,45,75,105,140,180,220}){
            auto sim=state;
            int kx=int(std::lround(k*tx+8.*ty)),ky=int(std::lround(sign*(k*ty-8.*tx)));
            act[eligible]={0,0,kx,ky,0};
            sim.step(act);
            double mx=(sim.px[0]+sim.px[1])*.5,my=(sim.py[0]+sim.py[1])*.5;
            double center=(sim.bx-mx)*tx+(sim.by-my)*sign*ty;
            double speed=sim.bvx*tx+sim.bvy*sign*ty;
            double advance=(sim.bx-f.bx)*tx+(sim.by-f.by)*sign*ty;
            double wanted=hold?std::clamp((2500.-std::min(f.by,8000.-f.by))*.22,-35.,35.):92.;
            double separation=0.;
            for(int i=0;i<2;++i)separation=std::max(separation,std::hypot(sim.px[i]-sim.bx,sim.py[i]-sim.by));
            double value=-1.9*std::abs(center+1.7*(speed-wanted))
                         -.70*std::abs(advance-wanted)-2.4*std::max(0.,separation-445.);
            if(value>best){best=value;p.kx=kx;p.ky=ky;}
        }
    }

    bool adjust(const Frame& f,Plan& p,attacking_expert_ns::FlyMotorInverse& inv,bool restart){
        using namespace attacking_expert_ns;
        const auto& me=f.p[0];
        if(restart){side=f.p[f.idx^1].y<4000.?1:-1;gathering=f.t+36;start=f.t;}
        double vx=0.,vy=0.;
        double d=std::min(f.by,8000.-f.by);
        int sign=f.by<4000.?1:-1;
        double speed=std::hypot(f.bvx,f.bvy);
        auto distance=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        if(f.t<=gathering){
            double depth=side==1?f.by:8000.-f.by;
            bool wall=f.t-start>11 && depth<490.;
            p.tx=(wall?f.bx:3725.)+(f.idx==0?350.:-220.);
            p.ty=(side==1?150.:7850.)+side*(f.idx==0?260.:205.);
            if(wall)vx=80./1.16;
            p.kx=restart&&f.idx==0?-180:0;
            p.ky=restart&&f.idx==0?-side*int(std::lround((depth-150.)/13.96)):0;
            if(f.t-start>3 && !me.cd && distance(0)<=500. && depth<820.){
                p.kx=depth>370.?25:75;p.ky=-side*int(std::clamp((depth-150.)*.48,6.,180.));
            }
            if(f.t-start>=23 && depth<275. && std::max(distance(0),distance(1))<680.)gathering=-1;
        }else{
            const double edge=d-150.,corner=(11000.-f.bx+d)*.70710678-150.,end=11850.-f.bx;
            double gap=std::min({edge,corner,end});
            if(gap>420. || f.bx<950. || speed>475. || std::min(distance(0),distance(1))>1300.)return false;
            double a=std::exp((gap-edge)/130.),c=std::exp((gap-corner)/130.),e=std::exp((gap-end)/130.);
            V tangent{a+.7071*c,.7071*c+e};tangent=tangent.unit();
            bool front=(me.x-f.p[1].x)*tangent.x+(me.y-f.p[1].y)*sign*tangent.y>0;
            bool hold=f.bx>11500. && d>=2450.;
            double along=hold?(front?310.:-310.):(front?215.:-350.);
            double inward=hold?180.:(front?330.:255.);
            p.tx=f.bx+along*tangent.x-inward*tangent.y;
            p.ty=f.by+sign*(along*tangent.y+inward*tangent.x);
            double v=hold?0.:std::clamp(f.bvx*tangent.x+sign*f.bvy*tangent.y+28.,30.,130.);
            vx=v*tangent.x;vy=sign*v*tangent.y;
            p.kx=p.ky=0;
            if(!me.cd && distance(0)<=500.){
                touch(f,p,tangent.x,tangent.y,sign,hold);
                RailTapGuard::apply(f,p);
                if((f.left<=9 || f.my<f.opp) && f.bx>11460. && d>2250.){
                    int ky=int(std::max(0.,3035.-d));
                    if(ky<798){p.kx=int(std::sqrt(799.*799.-ky*ky));p.ky=sign*ky;}
                }
            }
        }
        V command{(p.tx-me.x)*.24+vx*1.16-me.vx,(p.ty-me.y)*.24+vy*1.16-me.vy};
        auto learned=WallMotion::predict(f,f.t-start,side);
        double mix=gathering>=f.t?0.:.36;
        inv.apply(f,clamp_acc(clamp_acc(command)*(1.-mix)+learned*mix),p);
        p.msg=1+f.idx;
        return true;
    }
};
