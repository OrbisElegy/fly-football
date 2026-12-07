struct MovingRail {
    int count=0,until=-1,side=1,charge=-100;
    double lastx=0,launch_x=0;
    bool route(const Frame& f,Plan& p,int lead,int offset,int hold,int who){
        const auto &me=f.p[0];
        double d=std::min(f.by,8000.-f.by);
        int sign=f.by<4000?1:-1;
        const auto &a=f.p[2],&b=f.p[3];
        bool active=d<=250. && f.bx>1250. && f.bx<10600. && (a.x-f.bx)*(b.x-f.bx)<0.
                    && std::max(std::abs(a.x-f.bx),std::abs(b.x-f.bx))<610.
                    && std::max(std::abs(a.y-f.by),std::abs(b.y-f.by))<490.
                    && f.bvx<-38. && f.bvx>-190. && std::abs(f.bvy)<115.;
        if(active && sign==side)count++;
        else count=std::max(0,count-2);
        if(count>=5){until=f.t+8;side=sign;}
        if(f.t>until||d>450.||f.bx<1150.||(who==1 && !f.idx)||(who==2 && f.idx)){
            charge=-100;if(!active)side=sign;
            return false;
        }
        if(me.cd==0 && std::hypot(me.x-f.bx,me.y-f.by)<=500.){
            p.kx=430;p.ky=sign*674;return true;
        }
        double depth=sign>0?me.y:8000.-me.y;
        double vx=std::clamp(f.bvx,-135.,-65.);
        double tx=f.bx-lead;
        double ty=offset;
        if(f.t-charge>hold){
            if(depth>=offset-240. && std::abs(me.x-tx)<430.){
                charge=f.t;launch_x=f.bx+vx*(f.idx?8.:7.);
            }
        }
        if(f.t-charge<=hold){tx=launch_x;ty=-700.;}
        double ax=.24*(tx-me.x)-me.vx,ay=.24*((sign>0?ty:8000.-ty)-me.y)-me.vy;
        double n=std::hypot(ax,ay),scale=n>38.?2100./n:8.;
        p.tx=me.x+4.*me.vx+ax*scale;p.ty=me.y+4.*me.vy+ay*scale;p.kx=p.ky=0;return true;
    }
};
