#pragma once
namespace rival {
constexpr int inputs=44;
using Features=std::array<float,inputs>;
inline Features features(const soccer::Obs& o) {
    Features x{};
    const double flip=o.by>4000 ? -1.:1.;
    int j=0;
    x[j++]=float(o.bx/6000.-1.);x[j++]=float((o.by-4000.)/4000.*flip);
    x[j++]=o.bvx/800.f;x[j++]=float(o.bvy/800.*flip);
    x[j++]=o.idx;x[j++]=std::clamp(int(o.my_score-o.opp_score),-2,2)*.5f;
    x[j++]=std::min(300,int(o.left))/300.f;x[j++]=std::min(10,int(o.t))*.1f;
    for(const auto& p:o.pl) {
        double dx=o.bx-p.x,dy=o.by-p.y,d=std::max(1.,std::hypot(dx,dy));
        x[j++]=float(dx/6500.); x[j++]=float(dy/4200.*flip);
        x[j++]=p.vx/400.f; x[j++]=float(p.vy/400.*flip); x[j++]=p.cd/6.f;
        x[j++]=float(dx/d);x[j++]=float(dy/d*flip);
        x[j++]=float(std::min(1.,d/2400.));
        x[j++]=d<=500 && p.cd==0;
    }
    return x;
}
}
