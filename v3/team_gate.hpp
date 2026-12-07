#pragma once
using KickoffStyle=std::array<float,26*FLY_SCOUT_TICKS>;
inline std::array<float,26> observed_move(const Frame& start,const Frame& previous,const Frame& next) {
    std::array<double,26> raw{};int k=0;
    double s=start.by>4000?-1.:1.;
    raw[k++]=start.p[start.idx].x==5500?1.:-1.;
    raw[k++]=s;
    raw[k++]=(start.by-4000)*s/600.;
    raw[k++]=(start.p[start.idx^1].y-4000)*s/600.;
    raw[k++]=(start.p[2].y-4000)*s/600.;
    raw[k++]=(start.p[3].y-4000)*s/600.;
    raw[k++]=(next.bx-previous.bx)/800.;
    raw[k++]=(next.by-previous.by)*s/800.;
    for(int j:{2,3}){
        const auto& q=previous.p[j];const auto& p=next.p[j];
        double vx=p.x-q.x-q.vx,vy=p.y-q.y-q.vy;
        raw[k++]=vx/40.;raw[k++]=s*vy/40.;raw[k++]=std::hypot(vx,vy)/40.;
        for(auto target:std::array<std::array<double,2>,3>{{{previous.bx,previous.by},{12000.,4000.},{0.,4000.}}}){
            double dx=target[0]-q.x,dy=target[1]-q.y,d=std::max(1.,std::hypot(dx,dy))*40;
            raw[k++]=(dx*vx+dy*vy)/d;raw[k++]=s*(dx*vy-dy*vx)/d;
        }
    }
    std::array<float,26> x{};for(int i=0;i<26;++i)x[i]=float(raw[i]);return x;
}
inline KickoffStyle kickoff_style(const Frame& start,const Frame& first,const Frame& next) {
    KickoffStyle x{};
    auto initial=observed_move(start,start,first);
    std::copy(initial.begin(),initial.end(),x.begin());
    if constexpr(FLY_SCOUT_TICKS==2){auto second=observed_move(start,first,next);std::copy(second.begin(),second.end(),x.begin()+26);}
    return x;
}
using ExpertValues=std::array<double,4>;
ExpertValues competition_values(const KickoffStyle&);
