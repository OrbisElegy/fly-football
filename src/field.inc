// Reachability-based tactics. All four players see coordinates in their attacking frame.
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

struct Body { double x,y,vx,vy; int cd; };
struct Frame { int idx,t,left,my,opp,msg; double bx,by,bvx,bvy; std::array<Body,4> p; };
struct Plan { double tx,ty; int kx,ky,msg; };

namespace field {
constexpr int horizon=48;
struct Parameters {
    double keeper_fraction=0.21, keeper_offset=-100, shooting_bias=-0.98, possession_value=4000, reach=430;
};
#ifndef FLY_FIELD_PARAMETERS
#define FLY_FIELD_PARAMETERS {}
#endif
inline const Parameters params FLY_FIELD_PARAMETERS;
struct Geometry {
    soccer::Config cfg{};
    std::array<double,horizon+1> coast{},radius{};
    Geometry() {
        double residual=1, speed=0;
        for (int t=1;t<=horizon;++t) {
            coast[t]=coast[t-1]+residual;
            residual*=0.9;
            speed=0.9*speed+39.3;
            radius[t]=radius[t-1]+speed;
        }
    }
};
inline const Geometry geo{};
struct Reach { double x,y,r2; };
using ReachTable=std::array<std::array<Reach,horizon+1>,4>;
inline ReachTable reach_table(const Frame& f) {
    ReachTable tab{};
    for (int i=0;i<4;++i) for (int t=0;t<=horizon;++t) {
        const auto& p=f.p[i];
        double r=params.reach+geo.radius[t];
        tab[i][t]={p.x+p.vx*geo.coast[t],p.y+p.vy*geo.coast[t],r*r};
    }
    return tab;
}
using Path=std::vector<soccer::BallPt>;
inline int arrival(const Path& path, const std::array<Reach,horizon+1>& reach, int earliest) {
    for (int t=earliest;t<int(path.size());++t) {
        const double dx=reach[t].x-path[t].x, dy=reach[t].y-path[t].y;
        if (dx*dx+dy*dy<=reach[t].r2) return t;
    }
    return horizon+1;
}
inline int trajectory(const Frame& f,int vx,int vy,Path& path) {
    const int goal=soccer::predict_ball(geo.cfg, int(f.bx), int(f.by),vx,vy,horizon,path);
    if (!goal && path.size()<horizon) path.resize(horizon, path.back());
    path.insert(path.begin(),{int(f.bx),int(f.by),vx,vy});
    return goal;
}
struct Option { double value=-1e10; int kx=0,ky=0; };
inline Option kick(const Frame& f,const ReachTable& tab) {
    Option best;
    const auto& me=f.p[0];
    if (me.cd || std::hypot(f.bx-me.x,f.by-me.y)>500) return best;
    Path path;
    path.reserve(horizon+1);
    auto try_kick=[&](double dx,double dy,double speed) {
        const double norm=std::hypot(dx,dy);
        if(norm<1.e-8) return;
        const int kx=int(std::lround(speed*dx/norm)), ky=int(std::lround(speed*dy/norm));
        const int goal=trajectory(f,kx,ky,path);
        const int end=int(path.size())-1;
        const int a=arrival(path,tab[0],6), b=arrival(path,tab[1],std::max(1,f.p[1].cd));
        const int us=std::min(a,b);
        const int them=std::min(arrival(path,tab[2],1),arrival(path,tab[3],1));
        const int first=std::min({us,them,end});
        const auto& q=path[first];
        const double margin=std::clamp(double(them-us),-12.,12.);
        double value=q.x*0.85-0.16*std::abs(q.y-4000)+margin*280.-first*8.;
        if (us<them) value+=params.possession_value; else if (them<us) value-=6200;
        if (goal>0) {
            const double tmargin=std::clamp(double(them-end),-20.,10.);
            const double chance=1./(1.+std::exp(-(tmargin+params.shooting_bias)*0.83));
            value=chance*(56000-end*85)+(1.-chance)*value;
        } else if (goal<0 && us>=end-1) {
            value-=65000;
        }
        // Respect bodies before the first free flight. A nearby body can immediately
        // redirect a technically valid kick, especially if the striker faces away.
        for (const auto& p:f.p) {
            double d=std::hypot(f.bx+kx-p.x-p.vx,f.by+ky-p.y-p.vy);
            if(d<447) value-=(447-d)*34.;
        }
        if(value>best.value) best={value,kx,ky};
    };
    // Sample the full aperture, plus bank shots accounting for 0.8 wall restitution.
    for(int y=3020;y<=4980;y+=140) {
        const double dx=12075.-f.bx;
        try_kick(dx,y-f.by,800);
        try_kick(dx,150-f.by-(y-150)/0.8,800);
        try_kick(dx,7850-f.by+(7850-y)/0.8,800);
    }
    for(int j=0;j<60;++j) {
        constexpr double tau=6.283185307179586;
        const double dx=std::cos(tau*j/60),dy=std::sin(tau*j/60);
        try_kick(dx,dy,800);
        try_kick(dx,dy,480);
        try_kick(dx,dy,285);
    }
    return best;
}
}

inline std::array<int,2> teacher_move(const Frame& f,const Plan& p) {
    const auto& me=f.p[0];
    double dx=p.tx-me.x-4*me.vx,dy=p.ty-me.y-4*me.vy;
    double scale=40./std::max(150.,std::hypot(dx,dy));
    return {int(std::lround(dx*scale)),int(std::lround(dy*scale))};
}

inline Plan plan(const Frame& f) {
    using namespace field;
    const auto tab=reach_table(f);
    const auto shot=kick(f,tab);
    Path path;
    trajectory(f, (shot.kx||shot.ky)?shot.kx:int(f.bvx), (shot.kx||shot.ky)?shot.ky:int(f.bvy),path);
    const auto& me=f.p[0];
    // Earliest feasible interception in the friction-shifted reachable disk.
    const int t0=arrival(path,tab[0],(shot.kx||shot.ky)?6:me.cd);
    const int t1=arrival(path,tab[1],f.p[1].cd);
    int k=std::clamp(t0,1,int(path.size())-1);
    bool chase=t0<t1 || (t0==t1 && (std::hypot(me.x-f.bx,me.y-f.by)
             + (f.idx==1 ? .01:0) < std::hypot(f.p[1].x-f.bx,f.p[1].y-f.by) + (f.idx==0 ? .01:0)));
    double x,y;
    if (chase) {
        const auto& q=path[k];
        x=q.x-(geo.coast[k]-4)*me.vx;
        y=q.y-(geo.coast[k]-4)*me.vy;
    } else {
        const int their=std::min(arrival(path,tab[2],f.p[2].cd),arrival(path,tab[3],f.p[3].cd));
        const auto& threat=path[std::min(their,int(path.size())-1)];
        const double bx=std::max(350.,double(threat.x));
        // Stand between the shooting point and the opening. Move up when the ball
        // is deep to intercept clearances before the opponent gains a second touch.
        x=std::clamp(params.keeper_fraction*bx+params.keeper_offset,480.,6800.);
        y=std::clamp(4000.+(threat.y-4000.)*x/bx,1600.,6400.);
    }
    return {x,y,shot.kx,shot.ky,chase?1:0};
}
