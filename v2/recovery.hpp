#pragma once
namespace recovery {
constexpr int count=65, inputs=6;
using X=std::array<float,inputs>;
inline double sign(const Frame& f) {
    if(f.bvy!=0)return f.bvy>0?1.:-1.;
    return f.by>4000?1.:-1.;
}
inline X features(const Frame& f,double sy) {
    return {float((f.by-f.bvy/.97-4000)*sy/600),float((f.p[f.idx].y-4000)*sy/600),
            float((f.p[3].y-4000)*sy/600),float(f.bvx/800),float(sy*f.bvy/800),
            float((f.p[2].y-f.by)*sy/1000)};
}
inline void steer(const Frame& f,Plan& p,int option,int age,double sy) {
    if(option==0||age>42)return;
    auto m=option-1;
    int direction=m%8;
    int formation=m/8;
    const auto& b=f.p[0];
    const auto reach=field::reach_table(f);
    field::Path path;int goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
    int eta[4];
    for(int j=0;j<4;++j)eta[j]=field::arrival(path,reach[j],f.p[j].cd);
    int opp=eta[2]<eta[3]?2:3;
    double dx=0,dy=0;
    bool first=f.idx==0;
    int commit=(formation&2)?12:7;
    if((first || (formation&4)) && age<commit){
        double a=direction*6.283185307179586/8;
        dx=std::cos(a);dy=sy*std::sin(a);
        if(!first&&formation&1)dy=-dy;
        p.tx=b.x+4*b.vx+950*dx;p.ty=b.y+4*b.vy+950*dy;
        return;
    }
    int arrival=std::min(eta[0],int(path.size())-1);
    auto& touch=path[std::min(eta[opp],int(path.size())-1)];
    bool challenge=first || (formation&4);
    if(goal<0 || eta[0]+1<=eta[opp]) {
        if(!challenge&&eta[1]+1<eta[0])return;
        p.tx=path[arrival].x-(field::geo.coast[arrival]-4)*b.vx;
        p.ty=path[arrival].y-(field::geo.coast[arrival]-4)*b.vy;
    } else if(challenge) {
        double blend=(formation&1)?.73:.22;
        auto& receiver=f.p[5-opp];
        int horizon=std::clamp(eta[opp]+4,4,15);
        double x=(1-blend)*touch.x+blend*(receiver.x+3*receiver.vx);
        double y=(1-blend)*touch.y+blend*(receiver.y+3*receiver.vy);
        x-=420;
        if(!first){x-=600;y=4000+.6*(y-4000);}
        p.tx=x-(field::geo.coast[horizon]-4)*b.vx;
        p.ty=y-(field::geo.coast[horizon]-4)*b.vy;
    } else {
        double x=std::clamp((formation&1?.28:.67)*touch.x,360.,4700.);
        p.tx=x;p.ty=4000.+(touch.y-4000.)*x/std::max(700.,double(touch.x));
    }
}
}
