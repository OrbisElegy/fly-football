#pragma once
namespace foresee {
constexpr int horizon=26;
struct Point {double x,y,rival;int t;bool goal;};
using Path=std::vector<Point>;
struct Aim {double x=0,y=0,value=-1e6;int t=0;};
inline Aim best(const Frame& f,const Path& path,int body,int variant) {
    const auto& b=f.p[body];
    Aim chosen;
    for(auto q:path) {
        int t=q.t;
        double cx=b.x+field::geo.coast[t]*b.vx,cy=b.y+field::geo.coast[t]*b.vy;
        double d=std::hypot(q.x-cx,q.y-cy);
        double slack=field::geo.radius[t]+440-d;
        double risk=std::clamp(slack,-4500.,340.);
        double space=std::clamp(q.rival-500.,-490.,1500.);
        double v=risk + std::clamp(risk/380.+1.,0.,1.)*(space*((variant&1)?.84:.37))
                      -t*((variant&2)?29.:47.)+(q.goal?165.:0.);
        if(v>chosen.value)chosen={q.x,q.y,v,t};
    }
    return chosen;
}
inline std::array<Plan,2> targets(const Frame& f,const Path& path,int variant) {
    std::array<Aim,2> a{best(f,path,0,variant),best(f,path,1,variant)};
    int hero=a[1].value>a[0].value?1:0;
    std::array<Plan,2> out{};
    for(int j=0;j<2;++j) {
        auto [x,y,value,t]=a[j];
        if(j!=hero&&!(variant&4)) {
            auto q=a[hero];
            double depth=std::clamp(.40*q.x,450.,4500.);
            x=depth;y=4000.+(q.y-4000.)*depth/std::max(1000.,q.x);
            t=5;
        }
        out[j].tx=x-(field::geo.coast[t]-4)*f.p[j].vx;
        out[j].ty=y-(field::geo.coast[t]-4)*f.p[j].vy;
    }
    return out;
}
}
