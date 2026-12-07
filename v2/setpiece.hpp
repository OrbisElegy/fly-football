#pragma once
#include <array>
#include <cmath>

namespace setpiece {
constexpr int offers=84, observations=5;
inline bool ready(const Frame& f) {
    if(f.bx!=6000 || f.bvx!=0 || f.bvy!=0) return false;
    const auto& front=f.p[f.idx];
    if(front.x!=5500 || front.y!=f.by) return false;
    for(const auto& b:f.p) if(b.vx!=0 || b.vy!=0 || b.cd) return false;
    return true;
}
inline double flip(const Frame& f) {
    double d=f.p[2].y-f.by;
    if(d==0) d=f.p[3].y-4000;
    if(d==0) d=f.by-4000;
    return d>=0?1.:-1.;
}
inline std::array<float,observations> features(const Frame& f) {
    double s=flip(f);
    return {float(s*(f.by-4000)/600),float(s*(f.p[2].y-4000)/600),
            float(s*(f.p[3].y-4000)/600),float(s*(f.p[2].y-f.by)/800),
            float(s*(f.p[3].y-f.by)/800)};
}
inline std::array<int,2> kick(const Frame& f,int option) {
    const double s=flip(f);
    double dx,dy,force;
    if(option<27) {
        double y=4000.+s*((option%9)-4)*222.;
        dx=12075.-f.bx;
        dy=y-f.by;
        if(option/9!=0) {
            double wall=(option/9==1)==(s>0)?7850.:150.;
            dy=wall-f.by+(wall-y)/.8;
        }
        force=800.;
    } else if(option<75) {
        double angle=(option-27)%16*6.283185307179586/16.;
        dx=std::cos(angle);dy=s*std::sin(angle);
        force=std::array<int,3>{290,490,735}[(option-27)/16];
    } else {
        double angle=(option-75)*6.283185307179586/9.;
        dx=std::cos(angle);dy=s*std::sin(angle);force=105;
    }
    double m=force/std::hypot(dx,dy);
    return {int(std::lround(dx*m)),int(std::lround(dy*m))};
}
}
