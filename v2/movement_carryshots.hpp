#pragma once
namespace carriage_scoring {
constexpr int nf=52;
using Features=std::array<float,nf>;
inline Features features(const Frame& f,const field::Path& path,int kx,int ky) {
    Features out{};const int n=int(path.size())-1;int z=0;
    const double mirror=f.by<4000?-1.:1.;
    auto put=[&](double x){out[z++]=std::clamp(float(x),-4.f,4.f);};
    put((f.bx-8500)/4000);put((f.by-4000)*mirror/4000);
    put(kx/800.);put(ky*mirror/800.);put(n/24.);
    put((path.back().y-4000)*mirror/1100);put(f.bvx/700);put(f.bvy*mirror/700);
    for(int j=0;j<4;++j) {
        auto& a=f.p[j];
        put((a.x-f.bx)/4500);put((a.y-f.by)*mirror/4000);
        put(a.vx/350);put(a.vy*mirror/350);put(a.cd/6.);
        double margin=15000,stationary=15000;
        int near=1;double dx=0,dy=0;
        for(int t=1;t<=n;++t) {
            auto b=path[t];
            double u=b.x-a.x-field::geo.coast[t]*a.vx,v=b.y-a.y-field::geo.coast[t]*a.vy;
            double d=std::hypot(u,v)-field::geo.radius[t]-500;
            if(t>=a.cd && d<margin){margin=d;near=t;dx=u;dy=v;}
            stationary=std::min(stationary,std::hypot(u,v));
        }
        put(margin/1200);put(stationary/1500);put(double(near)/n);
        put(dx/1600);put(dy*mirror/1600);
        put(std::hypot(f.bx+kx-a.x-a.vx,f.by+ky-a.y-a.vy)/1000);
    }
    return out;
}
}
