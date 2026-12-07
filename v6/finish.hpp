// Break a stationary two-player attacking pin when a draw or loss is pending.
struct EndlineFinish {
    int quiet=0,release_until=-1;
    double anchor_x=0.,anchor_y=0.;

    static double outcome(const Frame& f,int kicker,int kx,int ky,bool pressure) {
        soccer::Game g;
        g.bx=f.bx;g.by=f.by;g.bvx=f.bvx;g.bvy=f.bvy;
        for(int i=0;i<4;++i){
            const auto& b=f.p[i<2?(f.idx^i):i];
            g.px[i]=b.x;g.py[i]=b.y;g.pvx[i]=b.vx;g.pvy[i]=b.vy;g.cd[i]=b.cd;
        }
        double best=-1e9;
        for(int t=0;t<16;++t){
            soccer::Action a[4]{};
            if(!t){a[kicker].kx=kx;a[kicker].ky=ky;}
            if(pressure){
                for(int i=2;i<4;++i){
                    double dx=g.bx-g.px[i],dy=g.by-g.py[i];
                    double n=std::max(1.,std::hypot(dx,dy));
                    a[i].ax=int(-40.*dx/n);a[i].ay=int(40.*dy/n);
                    if(!g.cd[i] && n<=500.){a[i].kx=760;a[i].ky=(4000-g.by)/9;}
                }
            }
            int goal=g.step(a);
            if(goal>=0)return goal==0?20000.-110.*t:-20000.;
            if(t>=2){
                double mouth=std::hypot(12000.-g.bx,std::max(0.,std::abs(g.by-4000.)-760.));
                double nearest=std::min(std::hypot(g.bx-g.px[2],g.by-g.py[2]),
                                        std::hypot(g.bx-g.px[3],g.by-g.py[3]));
                double value=-mouth+.22*std::min(1800.,nearest)-35.*t;
                if(pressure && nearest<500.)value-=500.;
                best=std::max(best,value);
            }
        }
        return best;
    }
    bool route(const Frame& f,Plan& p){
        if(!f.t || f.my>=f.opp || f.bx<10350.){quiet=0;release_until=-1;return false;}
        auto dist=[&](int i){return std::hypot(f.bx-f.p[i].x,f.by-f.p[i].y);};
        double depth=std::min(f.by,8000.-f.by);
        double wall=std::min({11850.-f.bx,depth-150.,(11000.-f.bx+depth)*.7071-150.});
        // Along the straight end wall the incumbent already releases a good late shot.
        // The failure is on the diagonal corner, with both defenders still on their end line.
        if(depth<1000. && f.p[2].x>11400. && f.p[3].x>11400. && wall<210. &&
           dist(0)<820. && dist(1)<820. && std::hypot(f.bvx,f.bvy)<170.){
            if(!quiet || std::hypot(f.bx-anchor_x,f.by-anchor_y)>350.){
                anchor_x=f.bx;anchor_y=f.by;quiet=0;
            }
            if(++quiet>=80 && f.left<330)release_until=f.t+10;
        }else quiet=0;
        if(f.t>release_until || wall>520. || std::hypot(f.bvx,f.bvy)>260.)return false;
        const auto& front=f.p[f.idx];const auto& back=f.p[f.idx^1];
        double d0=dist(f.idx),d1=dist(f.idx^1);
        bool front_can=!front.cd && d0<=500.,back_can=!back.cd && d1<=500.;
        int kicker=(front_can!=back_can)?int(back_can):int(d1<d0);
        bool high=f.by>4000.;
        if(f.idx!=kicker){
            p.tx=10600.;p.ty=high?4320.:3680.;p.kx=p.ky=0;return true;
        }
        p.tx=f.bx;p.ty=f.by;
        if(!(front_can||back_can)){p.kx=p.ky=0;return true;}
        double best=-1e30;int sign=high?-1:1;
        // Search kicks into the mouth, off the end wall and diagonally out to the receiver.
        for(int angle=10;angle<=174;angle+=6){
            double theta=angle*.0174532925199433;
            int kx=int(795.*std::cos(theta)),ky=sign*int(795.*std::sin(theta));
            double a=outcome(f,kicker,kx,ky,false),b=outcome(f,kicker,kx,ky,true);
            double value=.70*std::min(a,b)+.30*std::max(a,b);
            if(value>best){best=value;p.kx=kx;p.ky=ky;}
        }
        return true;
    }
};
