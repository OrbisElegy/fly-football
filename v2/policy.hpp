#pragma once
#include "shots.hpp"
#if __has_include("value_weights.inc")
#include "value_weights.inc"
struct Policy {
    static float value(const shots::Features& x) {
        const auto& weights=kick_model::weights();
        const float* w=weights.data();
        std::array<float,84> input;
        for(int i=0;i<84;++i) input[i]=(x[i]-w[i])*w[84+i];
        w+=168;
        const float* bias=w+64*84;
        std::array<float,64> h;
        for(int i=0;i<64;++i) {
            float z=bias[i];
            for(int j=0;j<84;++j) z+=input[j]*w[84*i+j];
            h[i]=std::max(0.f,z);
        }
        w=bias+64;bias=w+32*64;
        const float* head=bias+32;
        float total=head[32];
        for(int i=0;i<32;++i) {
            float z=bias[i];
            for(int j=0;j<64;++j) z+=h[j]*w[64*i+j];
            total+=std::max(0.f,z)*head[i];
        }
        return total;
    }
    void adjust(const Frame& f,Plan& p) {
        if(f.p[0].cd||std::hypot(f.bx-f.p[0].x,f.by-f.p[0].y)>500) return;
        shots::Situation situation(f);
        field::Path path;
        float best=value(situation.encode({p.kx,p.ky},path))+.017f;
        for(auto k:shots::menu(f)) {
            float v=value(situation.encode(k,path));
            if(v>best) { best=v;p.kx=k.x;p.ky=k.y; }
        }
    }
};
#else
struct Policy { void adjust(const Frame&,Plan&) {} };
#endif
