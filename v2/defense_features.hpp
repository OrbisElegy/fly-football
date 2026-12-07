#pragma once
namespace defense_forecast {
constexpr int input_count=48;
inline double reflection(const Frame& f,int enemy) {
    if(f.by!=4000) return f.by>4000?1.:-1.;
    return f.p[enemy].y>=4000?1.:-1.;
}
inline std::array<float,input_count> inputs(const Frame& f,int enemy) {
    const double sy=reflection(f,enemy);
    const auto& striker=f.p[enemy];
    std::array<float,input_count> out{};
    int n=0;
    auto put=[&](double v){out[n++]=float(std::clamp(v,-3.,3.));};
    put(f.bx/6000.-1.);put(sy*(f.by-4000)/4000.);put(f.bvx/800.);put(sy*f.bvy/800.);
    put((striker.x-f.bx)/500);put(sy*(striker.y-f.by)/500);
    put(striker.vx/360);put(sy*striker.vy/360);put(enemy==2?1.:-1.);
    put(std::clamp((f.opp-f.my)*.25,-1.,1.));put(std::min(1.,f.left/180.));
    // Distant goal, direct line, and the two sideboard scoring paths.
    const double g=std::max(1.,std::hypot(f.bx,f.by-4000.));
    put(f.bx/g);put(sy*(f.by-4000.)/g);
    int close=f.p[0].x<=f.p[1].x?0:1;
    int order[3]={5-enemy,close,1-close};
    for (int j:order) {
        const auto& b=f.p[j]; double dx=b.x-f.bx,dy=sy*(b.y-f.by);
        put(dx/7000.);put(dy/5000.);put(b.vx/360.);put(sy*b.vy/360.);
        put(b.cd/5.);put(std::hypot(dx,dy)/6000.);
        double projection=(-dx*f.bx-dy*sy*(f.by-4000.))/g;
        double across=(dy*f.bx-dx*sy*(f.by-4000.))/g;
        put(projection/5000.);put(across/1500.);
        put((std::hypot(b.x-f.bx+4*b.vx,b.y-f.by+4*b.vy)-480)/3500.);
        put((b.x+3*b.vx)/6000.-1.); put(sy*(b.y+3*b.vy-4000.)/4000.);
    }
    put(f.bx==6000 && f.bvx==0 && f.bvy==0?1.:0.);
    put(std::min(1.,std::hypot(f.bvx,f.bvy)/300.));
    return out;
}
}
