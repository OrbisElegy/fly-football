#pragma once
#include "shots.hpp"
namespace release {
constexpr int width=108;
using Features=std::array<float,width>;
inline Features features(const shots::Situation& state,shots::Shot k,field::Path& path) {
    auto base=state.encode(k,path);
    Features result{};
    std::copy(base.begin(),base.end(),result.begin());
    int index=84;
    for(int j=0;j<4;++j) {
        int previous=0;
        for(int limit:{2,4,7,11,16,23}) {
            double minimum=5000.;
            for(int t=previous+1;t<=limit&&t<int(path.size());++t) {
                auto& body=state.reach[j][t];
                auto& q=path[t];
                double gap=std::hypot(q.x-body.x,q.y-body.y)-460.-.68*field::geo.radius[t];
                minimum=std::min(minimum,gap);
            }
            result[index++]=float(std::clamp(minimum/1700.,-3.,3.));
            previous=limit;
        }
    }
    return result;
}
inline std::vector<shots::Shot> menu(const Frame& f) {
    std::vector<shots::Shot> out;out.reserve(128);
    auto add=[&](double x,double y,double speed) {
        double n=std::max(.001,std::hypot(x,y));out.push_back({int(std::lround(x*speed/n)),int(std::lround(y*speed/n))});
    };
    // Direction and power vocabulary used by the public Astra shot search.
    // The receiver targets include our own inertia and our estimated reach.
    for(int y=3010;y<=4990;y+=165)add(12045-f.bx,y-f.by,799.7);
    for(double wall:{150.,7850.})for(int y=3020;y<=4980;y+=490)add(12040-f.bx,wall+(wall-y)/.8-f.by,799.7);
    for(int j=0;j<32;++j){
        double a=j*6.28318530718/32,dx=std::cos(a),dy=std::sin(a);
        add(dx,dy,799.7);
        if(!(j%2))for(int speed:{575,405,245})add(dx,dy,speed);
    }
    out.push_back({0,0});
    for(int j=0;j<8;++j) {
        double a=j*6.28318530718/8,dx=std::cos(a),dy=std::sin(a);add(dx,dy,150);
        for(int m=0;m<2;++m){
            int t=m?10:6;auto& b=f.p[m];
            double gain=m?8.7525:5.5676, reach=field::geo.radius[t]+(m?150:260);
            double x=(b.x+field::geo.coast[t]*b.vx+dx*reach-f.bx)/gain;
            double y=(b.y+field::geo.coast[t]*b.vy+dy*reach-f.by)/gain;
            add(x,y,std::min(799.7,std::hypot(x,y)));
        }
    }
    return out;
}
}
