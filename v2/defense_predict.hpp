#pragma once
#include "defense_features.hpp"
#include "defense_weights.inc"

struct DefenseKick { double kx,ky,prob; };
namespace defense_forecast {
struct Network {
    std::array<std::int8_t,48*96+96*80+80*15> bytes{};
    Network(){
        unsigned buf=0, bits=0; int n=0;
        for(char c:blob) {
            int x=c>='A'&&c<='Z'?c-'A':c>='a'&&c<='z'?c-'a'+26:c>='0'&&c<='9'?c-'0'+52:c=='+'?62:c=='/'?63:-1;
            if(x<0)break;
            buf=(buf<<6)|unsigned(x);bits+=6;
            if(bits>=8){bits-=8;unsigned b=(buf>>bits)&255u;bytes[n++]=std::int8_t(b<128?int(b):int(b)-256);}
        }
    }
};
inline std::array<DefenseKick,5> forecast(const Frame& f,int enemy) {
    const auto raw=inputs(f,enemy); std::array<float,48>x{};
    for(int i=0;i<48;++i)x[i]=(raw[i]-feature_mean[i])*feature_inverse[i];
    static const Network net;
    const auto* weight=net.bytes.data();
    int parameter=0;
    auto layer=[&](const auto& in,auto& out,bool relu){
        for(auto& y:out) {
            float sum=0;
            for(auto v:in)sum+=v*float(*weight++);
            sum=sum*scales[parameter]+biases[parameter];++parameter;
            y=relu?std::max(0.f,sum):sum;
        }
    };
    std::array<float,96> a; std::array<float,80> b; std::array<float,15> z;
    layer(x,a,true);layer(a,b,true);layer(b,z,false);
    const double sy=reflection(f,enemy), bx=f.bx, y=sy*(f.by-4000.);
    const auto& mate=f.p[5-enemy];
    const double mx=mate.x-f.bx, my=sy*(mate.y-f.by);
    const double nx[5]={-bx,-bx,-bx,mx,0};
    const double ny[5]={-y,3850-y+3850/.8,-3850-y-3850/.8,my,0};
    const double speed[5]={1,1,1,.78,0};
    std::array<DefenseKick,5> out{};
    double maxlog=*std::max_element(z.begin(),z.begin()+5),sum=0;
    for(int j=0;j<5;++j){
        const double d=std::max(1.,std::hypot(nx[j],ny[j]));
        double vx=speed[j]*nx[j]/d+z[5+2*j];
        double vy=speed[j]*ny[j]/d+z[6+2*j];
        double scale=800./std::max(1.,std::hypot(vx,vy));
        out[j]={vx*scale,sy*vy*scale,std::exp(double(z[j])-maxlog)};
        sum+=out[j].prob;
    }
    for(auto& k:out)k.prob/=sum;
    std::sort(out.begin(),out.end(),[](const auto& a,const auto& b){return a.prob>b.prob;});
    return out;
}
}
inline std::array<DefenseKick,5> predict_opponent_kick(const Frame& f,int enemy_slot) {
    return defense_forecast::forecast(f,enemy_slot);
}
