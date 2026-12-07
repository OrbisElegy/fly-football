// Press the inside shoulder of a two-player sideline carry as it moves toward our goal.
struct MovingRailDefense {
    int confirmed=0,until=-1,side=1,charge=-100;
    double launch_x=0;std::array<double,7> x_history{};
    bool route(const Frame& f,Plan& p){
        const auto &me=f.p[0],&a=f.p[2],&b=f.p[3];
        double depth=std::min(f.by,8000.-f.by);
        int sign=f.by<4000?1:-1;
        double previous=x_history[f.t%7];x_history[f.t%7]=f.bx;
        bool moving=f.t>=7 && previous-f.bx>245. && depth<=250. && f.bx>1250. && f.bx<10600. && (a.x-f.bx)*(b.x-f.bx)<0.
                    && std::max(std::abs(a.x-f.bx),std::abs(b.x-f.bx))<610.
                    && std::max(std::abs(a.y-f.by),std::abs(b.y-f.by))<490.
                    && f.bvx<-38. && f.bvx>-190. && std::abs(f.bvy)<115.;
        confirmed=moving && sign==side?std::min(8,confirmed+1):std::max(0,confirmed-2);
        if(confirmed>=5){until=f.t+8;side=sign;}
        if(f.t>until || depth>450. || f.bx<1150.){
            charge=-100;if(!moving)side=sign;
            return false;
        }
        if(!me.cd && std::hypot(me.x-f.bx,me.y-f.by)<=500.){
            p.kx=430;p.ky=sign*674;return true;
        }
        double body_depth=sign>0?me.y:8000.-me.y;
        double tx=f.bx-2000.,ty=750.;
        if(f.t-charge>9 && body_depth>=510. && std::abs(me.x-tx)<430.){
            charge=f.t;launch_x=f.bx+std::clamp(f.bvx,-135.,-65.)*(f.idx?8.:7.);
        }
        if(f.t-charge<=9){tx=launch_x;ty=-700.;}
        double ax=.24*(tx-me.x)-me.vx,ay=.24*((sign>0?ty:8000.-ty)-me.y)-me.vy;
        double n=std::hypot(ax,ay),scale=n>38.?2100./n:8.;
        p.tx=me.x+4.*me.vx+ax*scale;p.ty=me.y+4.*me.vy+ay*scale;
        p.kx=p.ky=0;return true;
    }
};
