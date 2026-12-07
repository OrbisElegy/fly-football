#pragma once
#include <random>
#include <vector>
namespace shots {
constexpr int width=84;
using Features=std::array<float,width>;
struct Shot { int x,y; };
inline Shot aimed(double x,double y,int speed) {
    double scale=speed/std::max(1.e-8,std::hypot(x,y));
    soccer::i64 vx=std::lround(x*scale),vy=std::lround(y*scale);
    soccer::clamp_len(vx,vy,800);
    return {int(vx),int(vy)};
}
inline std::vector<Shot> menu(const Frame& f) {
    std::vector<Shot> actions;
    actions.reserve(270);
    actions.push_back({0,0});
    for(int y=3002;y<=4998;y+=124) {
        const double dx=12045.-f.bx;
        actions.push_back(aimed(dx,y-f.by,800));
        actions.push_back(aimed(dx,150-f.by-(y-150)/.8,800));
        actions.push_back(aimed(dx,7850-f.by+(7850-y)/.8,800));
    }
    for(int i=0;i<48;++i) {
        const double a=6.283185307179586*i/48, x=std::cos(a),y=std::sin(a);
        for(int speed:{800,580,400,245,110}) actions.push_back(aimed(x,y,speed));
    }
    return actions;
}
struct Situation {
    const Frame& f;
    field::ReachTable reach;
    std::array<float,24> fixed{};
    float mirror;
    explicit Situation(const Frame& f):f(f),reach(field::reach_table(f)),mirror(f.by>=4000?1.0f:-1.0f) {
        fixed[0]=float(f.bx/6000.-1);fixed[1]=float((f.by-4000.)/4000.)*mirror;
        fixed[2]=float(f.bvx/800);fixed[3]=float(f.bvy/800)*mirror;
        int i=4;
        for(const auto& p:f.p) {
            fixed[i++]=float((p.x-f.bx)/7000);
            fixed[i++]=float((p.y-f.by)/5000)*mirror;
            fixed[i++]=float(p.vx/400);fixed[i++]=float(p.vy/400)*mirror;fixed[i++]=p.cd/6.f;
        }
    }
    Features encode(Shot k,field::Path& path) const {
        const bool touch=k.x||k.y;
        int goal=field::trajectory(f,touch?k.x:int(f.bvx),touch?k.y:int(f.bvy),path);
        const int end=int(path.size())-1;
        Features v{};
        std::copy(fixed.begin(),fixed.end(),v.begin());
        int i=24;
        v[i++]=k.x/800.f;v[i++]=k.y/800.f*mirror;v[i++]=float(std::hypot(k.x,k.y)/800.);
        v[i++]=float(goal);v[i++]=end/48.f;
        for(int t:{1,3,6,10,16,24,32,48}) {
            const auto& b=path[std::min(t,end)];
            v[i++]=float(b.x/6000.-1.);v[i++]=float((b.y-4000.)/4000.)*mirror;
            v[i++]=b.vx/800.f;v[i++]=b.vy/800.f*mirror;
        }
        int tmin[4];
        for(int p=0;p<4;++p) {
            int eta=field::arrival(path,reach[p],p==0&&touch?6:std::max(1,f.p[p].cd));
            tmin[p]=eta;
            const auto& b=path[std::min(end,eta)];
            v[i++]=std::min(32,eta)/32.f;
            v[i++]=float(b.x/6000.-1.);
            v[i++]=float((b.y-4000.)/4000.)*mirror;
            const auto& body=f.p[p];
            v[i++]=float(std::min(2200.,std::hypot(path[1].x-body.x-body.vx,path[1].y-body.y-body.vy))/1100.-1.);
        }
        const int us=std::min(tmin[0],tmin[1]),them=std::min(tmin[2],tmin[3]);
        v[i++]=float(std::clamp(them-us,-12,12))/12;
        v[i++]=float(std::clamp(them-end,-12,12))/12;
        const auto& first=path[std::min({end,us,them})];
        v[i++]=float(first.x/6000.-1);v[i++]=float((first.y-4000.)/4000.)*mirror;
        v[i++]=float(f.idx);v[i++]=float(std::clamp(f.my-f.opp,-2,2))/2;
        v[i++]=std::min(1.f,f.left/300.f);
        return v;
    }
};
}
