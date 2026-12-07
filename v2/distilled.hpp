#pragma once
#include "release.hpp"
#include "release_weights.inc"
namespace release {
inline const std::array<float,release_data::n>& weights() {
    static const auto params=[]{
        std::array<float,release_data::n> out{};
        const auto* p=release_data::blob;std::uint64_t bits=0;unsigned n=0;
        for(auto& f:out){while(n<32){bits|=std::uint64_t(*p++-0x4e00u)<<n;n+=14;}
            std::uint32_t w=std::uint32_t(bits);std::memcpy(&f,&w,4);bits>>=32;n-=32;}
        return out;
    }();return params;
}
inline double rating(Features x,double mix) {
    auto* p=weights().data();
    for(int i=0;i<width;++i)x[i]=(x[i]-p[i])*p[width+i];
    p+=2*width;
    auto layer=[&](const auto& in,auto& out,bool activation) {
        const float* bias=p+in.size()*out.size();
        for(size_t j=0;j<out.size();++j){
            float z=bias[j];
            for(float v:in) z+=v*(*p++);
            out[j]=activation?std::max(z,0.f):z;
        }
        p=bias+out.size();
    };
    std::array<float,96>a{};std::array<float,64>b{};std::array<float,2>y{};
    layer(x,a,true);layer(a,b,true);layer(b,y,false);
    return y[0]+mix*y[1];
}
}
struct Distilled {
    void adjust(const Frame& f,Plan& p,int variant) {
        auto can=[&](int j){auto& b=f.p[j];return !b.cd&&std::hypot(b.x-f.bx,b.y-f.by)<=500;};
        if(!can(0)&&!can(1))return;
        Frame s=f;
        if(!can(0)||(can(1)&&f.idx==1)){std::swap(s.p[0],s.p[1]);s.idx^=1;}
        auto offers=release::menu(s);
        const shots::Situation state(s);field::Path path;
        double best=-1e9;shots::Shot chosen{};
        for(auto k:offers) {
            double v=release::rating(release::features(state,k,path),std::array<double,4>{.22,.05,.50,1.2}[variant&3]);
            if(v>best){best=v;chosen=k;}
        }
        if(s.idx==f.idx){p.kx=chosen.x;p.ky=chosen.y;}else p.kx=p.ky=0;
        if(variant&4)return;
        const auto reach=field::reach_table(f);
        int vx=chosen.x,vy=chosen.y;
        if(!vx&&!vy){vx=int(f.bvx);vy=int(f.bvy);}
        field::trajectory(f,vx,vy,path);
        int t=field::arrival(path,reach[0],s.idx==f.idx?6:f.p[0].cd);
        int m=field::arrival(path,reach[1],s.idx!=f.idx?6:f.p[1].cd);
        if(t<=m) {
            t=std::clamp(t,1,int(path.size())-1);
            p.tx=path[t].x-(field::geo.coast[t]-4)*f.p[0].vx;
            p.ty=path[t].y-(field::geo.coast[t]-4)*f.p[0].vy;
        }
    }
};
