#pragma once
#include "pressing.hpp"
#include "pressing_weights.inc"
namespace pressing {
inline int policy(const State& s) {
    static const auto weights=[]{
        std::array<float,press_data::n> out{};
        const char16_t* buf=press_data::w;
        std::uint64_t bits=0;unsigned n=0;
        for(float& x:out) {
            while(n<32){bits|=std::uint64_t(*buf++-0x4e00u)<<n;n+=14;}
            std::uint32_t v=std::uint32_t(bits);std::memcpy(&x,&v,4);
            bits>>=32;n-=32;
        }
        return out;
    }();
    const float* w=weights.data();
    auto layer=[&](const auto& x,auto& y,bool final) {
        auto bias=w+x.size()*y.size();
        for(size_t j=0;j<y.size();++j){float z=bias[j];for(float v:x)z+=v*(*w++);y[j]=final?z:std::tanh(z);}
        w=bias+y.size();
    };
    std::array<float,96>a{};std::array<float,64>b{};std::array<float,choices>scores{};
    layer(s,a,false);layer(a,b,false);layer(b,scores,true);
    return int(std::max_element(scores.begin(),scores.end())-scores.begin());
}
}
struct LearnedPress {
    int start=-1,mode=0,controlled=0;
    void adjust(const Frame& f,Plan& p) {
        auto& front=f.p[f.idx];
        if(f.bx==6000&&!f.bvx&&!f.bvy&&!front.vx&&!front.vy&&f.p[f.idx^1].x==2000&&f.p[3].x==10000) {
            start=front.x==4500?f.t:-1;controlled=0;
        }
        if(start<0||f.t-start>=180||f.my!=f.opp)return;
        auto dist=[&](int i){return std::hypot(f.p[i].x-f.bx,f.p[i].y-f.by);};
        bool held=std::min(dist(0),dist(1))<=505&&std::min(dist(2),dist(3))>535&&std::hypot(f.bvx,f.bvy)<35;
        controlled=held?controlled+1:0;
        if(controlled>=12){start=-1;return;}
        pressing::Scene scene(f);
        if((f.t-start)%pressing::stride==0)mode=pressing::policy(scene.features());
        scene.position(p,mode);
    }
};
