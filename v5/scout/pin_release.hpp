struct PinRelease {
    int quiet=0, side=0, until=-1, launch=-1;
    double anchor=0.;

    bool route(const Frame& f,Plan& p) {
        if(!f.t || f.my>=f.opp){*this={};return false;}
        int edge=f.by<4000.?1:-1;
        double depth=edge>0?f.by:8000.-f.by;
        double left=f.p[2].x-f.bx,right=f.p[3].x-f.bx;
        bool trapped=depth<=235. && f.bx>1400. && f.bx<10600.
                    && left*right<0. && std::abs(left)<480. && std::abs(right)<480.
                    && std::abs(f.p[2].y-f.by)<285. && std::abs(f.p[3].y-f.by)<285.
                    && std::hypot(f.bvx,f.bvy)<118.;
        if(!trapped || side!=edge || std::abs(f.bx-anchor)>210.) {
            quiet=0;anchor=f.bx;
        }
        if(trapped && ++quiet>=20) {
            if(until<f.t) launch=-1;
            until=f.t+58;
        }
        side=edge;
        if(depth>1050.){quiet=0;until=-1;}
        if(f.t>until)return false;
        const auto& me=f.p[0];double tx=f.bx+(f.idx?130.:-130.);
        double d=edge>0?me.y:8000.-me.y;
        if(launch<0 && std::abs(tx-me.x)<230. && d>=670.)launch=f.t;
        if(launch>=0 && f.t-launch>21)launch=-1;
        double target=launch<0?(f.idx?1550.:850.):-1000.;
        double ty=edge>0?target:8000.-target;
        double ax=(tx-me.x)*.25-me.vx,ay=(ty-me.y)*.25-me.vy;
        double mag=std::hypot(ax,ay),gain=mag>=38.?2100./mag:8.;
        p.tx=me.x+4.*me.vx+ax*gain;p.ty=me.y+4.*me.vy+ay*gain;
        p.kx=p.ky=0;
        if(!me.cd && std::hypot(me.x-f.bx,me.y-f.by)<=500.){
            p.kx=360;p.ky=edge*710;
        }
        return true;
    }
};
