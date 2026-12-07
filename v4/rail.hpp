// Challenge the seam between two low-speed carriers. One player presses the
// ball against the boundary and the other intercepts the next forward touch.
struct RailDefense {
    int paired=0, until=-1, watching=-5, lane_until=-1, lane=1;
    int last_post=-10, post_start=0;
    std::array<int,4> cooldown{};
    bool enemy_owns=false, lost_ball=false;
    int wall_ticks=0;
    bool sustained=false;
    bool diagonal_restart=false;

    bool observe(const Frame& f) {
        bool ours=false,theirs=false;
        for(int i=0;i<4;++i){
            if(f.p[i].cd>cooldown[i]){
                if(i<2)ours=true;else theirs=true;
            }
            cooldown[i]=f.p[i].cd;
        }
        if(f.bx==6000. && !f.bvx && !f.bvy && (f.p[f.idx].x==4500. || f.p[f.idx].x==5500.)){
            enemy_owns=f.p[f.idx].x==4500.;paired=0;until=-1;
        }
        if(ours!=theirs)enemy_owns=theirs;
        lost_ball=theirs && !ours;
        if(f.bx==6000. && !f.bvx && !f.bvy && f.p[f.idx].x==4500.){
            watching=f.t;lane_until=-1;
        }
        if(f.t>watching && f.t<=watching+2 && f.bvx>145. && f.bvx<370.
                && std::abs(f.bvy)>180. && std::abs(f.bvy)<380.){
            lane=f.bvy<0?1:-1;lane_until=f.t+24;
            auto vy=std::abs(f.bvy);
            if(std::abs(f.bvx-252.)<=1 && std::min(std::abs(vy-271.),std::abs(vy-310.))<=2)
                diagonal_restart=true;
        }
        const double depth=std::min(f.by,8000.-f.by);
        const double gap=std::min({depth-150.,f.bx-150.,
                                   (f.bx+depth-1000.)*.70710678-150.});
        auto dist=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        bool pair=enemy_owns && gap<410. && std::hypot(f.bvx,f.bvy)<315.
               && std::max(dist(2),dist(3))<1240.
               && std::min(dist(2),dist(3))<600.;
        wall_ticks=pair?wall_ticks+1:0;
        if(wall_ticks>=48)sustained=true;
        paired=pair?std::min(paired+1,20):std::max(0,paired-2);
        if(paired>=4)until=f.t+7;
        return enemy_owns && ((f.t<=lane_until && f.bx>=5500.) ||
               (f.t<=until && gap<680. && std::hypot(f.bvx,f.bvy)<475.));
    }

    void challenge(const Frame& f, Plan& p, TeamRadio& radio,
                   attacking_expert_ns::FlyMotorInverse& inv) {
        using namespace attacking_expert_ns;
        double near=f.by<4000.?1.:-1.;
        const double d=std::min(f.by,8000.-f.by);
        // Direction of a carry from the side board, around the bevel to our near post.
        V tangent{-1.,0.},normal{0.,near};
        if(f.bx<530. && d>840.){tangent={0.,near};normal={1.,0.};}
        else if(f.bx<1150. && d<1160.){tangent={-.7071,.7071*near};normal={.7071,.7071*near};}
        V ball{f.bx,f.by};
        auto distance=[&](int j){const auto& b=f.p[j];
            return std::hypot(b.x+2*b.vx-f.bx,b.y+2*b.vy-f.by);};
        int me=f.idx;
        bool deep=f.bx<650. && d>2050. && std::max(distance(2),distance(3))<1120.;
        // Keep the second player at the next interception point even when the
        // approaching ball temporarily makes that player the nearer teammate.
        bool lead=radio.role(f,true,deep?1:0)==me;
        V target=ball+V{f.bvx,f.bvy}*1.3-normal*320.;
        if(f.t<=lane_until && f.bx>5500. && d>450.){
            double line=lane>0?300.:7700.;
            target={lead?5500.:1850.,line};
        } else if(!lead){
            target={175.,near>0?1550.:6450.};
            if(f.bx<1700. && d<2000. && f.p[0].x<850.)
                target={140.,near>0?480.:7520.};
        } else if(f.bx>1000. && d<800.){
            double mydepth=near>0?f.p[0].y:8000.-f.p[0].y;
            bool on_rail=mydepth<470. && f.p[0].x<f.bx+350.;
            target={on_rail?f.bx+850.:std::max(600.,f.bx-2000.),near>0?100.:7900.};
        }
        // Drive through contact even when the other two bodies block the direct route.
        const auto& b=f.p[0];
        PState body{{b.x,b.y},{b.vx,b.vy},b.cd};
        auto acc=clamp_acc((target-body.pos)*.24-body.vel);
        if(deep){
            if(f.t-last_post>6)post_start=f.t;
            last_post=f.t;
            int age=f.t-post_start;
            if(age<68){
                if(lead){
                    double x=age%34<14?3700.:-700.;
                    target={x,f.by-near*280.};
                }else target={100.,f.by-near*200.};
            }else{
                // Get goal-side of both carriers. The rear player pushes the
                // front player down the goal line, away from shooting range.
                int phase=(age-68)%110;
                if(phase<30){
                    double off=lead?830.:1510.;
                    double guarded=(b.y-f.by)*near;
                    target={guarded<off-220.?1550.:220.,f.by+near*off};
                }else if(phase<82){
                    target={90.,f.by-near*(lead?1900.:1000.)};
                }else{
                    target=lead?V{1800.,f.by-near*420.}:V{100.,f.by+near*470.};
                }
            }
            acc=clamp_acc((target-body.pos)*.24-body.vel);
        }
        inv.apply(f,acc,p);
        p.msg=lead?1:2;
        if(!b.cd && std::hypot(b.x-f.bx,b.y-f.by)<=500.){
            double y=4000.-f.by;
            // Kick away from the rail and clear toward the open half.
            V away=V{f.bx<2200.?5200.:3700.,y*.85}.unit()*799.;
            p.kx=int(std::lround(away.x));p.ky=int(std::lround(away.y));
            if(deep){p.kx=790;p.ky=int(near)*90;}
        }else p.kx=p.ky=0;
    }
};
