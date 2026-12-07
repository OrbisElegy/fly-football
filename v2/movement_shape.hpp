#pragma once
namespace fly_move {
struct Formation {
    double near_depth=600.,far_depth=4500.,rush=1500.,lead=6.,pressure=-2.;
    double goalie_threshold=2., width=.5, advance=0., free_role=1;
};
#ifndef FLY_MOVE_FORMATION
#define FLY_MOVE_FORMATION fly_move::Formation{}
#endif
// The ball carrier's shooting angle matters more than field coordinates alone.
// The deeper runner moves towards the bisector of the two goal posts. When
// possession is secure the same player can become a second passing option.
inline void formation(const Frame& f,const Race& race,Plan& p,const Formation& z,
                      const std::array<float,8>& waypoint,double mirror) {
    auto& b=f.p[0];const bool contestant=race.friend_best==f.idx;
    const bool goalie=z.free_role<.34?f.idx==1:
        z.free_role<.67?(!contestant):(f.p[0].x+z.lead*f.p[0].vx<f.p[1].x+z.lead*f.p[1].vx);
    int ot=race.enemy_t,mt=race.t[f.idx];
    auto origin=race.point(ot);
    if(goalie) {
        if(race.goal<0 || (mt+z.goalie_threshold<ot && race.point(mt).x<z.rush && mt<20)) {
            int t=mt;
            if(race.goal<0 && t>=int(race.path.size())) {
                t=int(race.path.size())-1;
                while(t>1 && race.point(t-1).x<460.)--t;
            }
            auto q=race.point(t);
            target(b,p,q.x,q.y,t);
            return;
        }
        double dx=std::clamp(z.near_depth+(z.far_depth-z.near_depth)*origin.x/12000.,310.,4700.);
        double fraction=std::clamp(dx/std::max(900.,double(origin.x)),0.,.9);
        double y=std::clamp(4000.+(origin.y-4000.)*fraction*z.width,1400.,6600.);
        if(race.friend_t+z.advance<race.enemy_t && race.rx>5400. && z.advance<18.) {
            dx+=std::min(4600.,(20.-z.advance)*100.);
            y=4000.+(race.ry-4000.)*.2;
        }
        target(b,p,dx,y,int(z.lead));
        return;
    }
    if(z.pressure>=5 || (z.pressure<=-1 && mt+3<ot)) {
        const int k=2,t=7;
        target(b,p,b.x+field::geo.coast[t]*b.vx+field::geo.radius[t]*waypoint[k*2],
               b.y+field::geo.coast[t]*b.vy+field::geo.radius[t]*waypoint[k*2+1]*mirror,t);
    } else if(ot+z.pressure<mt) {
        double d=std::max(1.,std::hypot(origin.x,origin.y-4000.));
        double depth=std::clamp(z.rush*.5,150.,1500.);
        target(b,p,origin.x-depth*origin.x/d,origin.y-depth*(origin.y-4000)/d,ot+2);
    } else {
        int dt=std::clamp(int(std::lround(z.lead*.35)),0,4);
        auto q=race.point(mt+dt);target(b,p,q.x,q.y,mt+dt);
    }
}
}
