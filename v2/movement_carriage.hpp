#pragma once
#include <algorithm>
#include <cmath>
#include "movement_carryshots.hpp"
#include "movement_tiedhold.hpp"
#if __has_include("movement_carryshot_weights.inc")
#include "movement_carryshot_weights.inc"
#endif
namespace carriage {
struct Config {
    double trigger=2000,release=1150,press=1700,shoot=8450,risk=20,tempo=1;
    int style=16384;
    int tie_start=8,behind_start=0;
};
#ifndef FLY_CARRIAGE_CONFIG
#define FLY_CARRIAGE_CONFIG carriage::Config{}
#endif
inline double distance(const Body& b,double x,double y) {return std::hypot(b.x-x,b.y-y);}
inline void aim(const Body& b,Plan& p,double x,double y,int t) {
    const double lag=field::geo.coast[std::clamp(t,1,field::horizon)]-4.;
    p.tx=x-lag*b.vx;p.ty=y-lag*b.vy;
}
struct Shot {double margin=-1e20;int kx=0,ky=0;};
inline Shot finish(const Frame& f,int step=70) {
    Shot best;
    auto try_aim=[&](double x,double y) {
        double dx=x-f.bx,dy=y-f.by,d=std::max(1.,std::hypot(dx,dy));
        int kx=int(std::lround(800.*dx/d)),ky=int(std::lround(800.*dy/d));
        field::Path path;
        if(field::trajectory(f,kx,ky,path)!=1)return;
        double margin=3200;
        for(int t=1;t<int(path.size());++t) {
            auto q=path[t];
            for(int j=2;j<4;++j) {
                auto& b=f.p[j];double x=b.x+b.vx*field::geo.coast[t],y=b.y+b.vy*field::geo.coast[t];
                double r=500.+field::geo.radius[t];
                if(t>=b.cd)margin=std::min(margin,std::hypot(q.x-x,q.y-y)-r);
            }
            for(int j:{0,1})if(t<=2) {
                auto& b=f.p[j];double x=b.x+b.vx*field::geo.coast[t],y=b.y+b.vy*field::geo.coast[t];
                margin=std::min(margin,5.*(std::hypot(q.x-x,q.y-y)-445.));
            }
        }
        double q=margin-2.*path.size();
#ifdef FLY_CARRIAGE_SCORER
        if(f.bx>6000) {
            double prob=carriage_scoring::estimate(carriage_scoring::features(f,path,kx,ky));
            q=1100.*(prob-.48)+.12*std::clamp(q,-1000.,1000.);
        }
#endif
        if(q>best.margin)best={q,kx,ky};
    };
    for(int y=3090;y<=4910;y+=step) {
        try_aim(12075.,y);
        try_aim(12075.,150.-(y-150.)/.8);
        try_aim(12075.,7850.+(7850.-y)/.8);
    }
    return best;
}
struct Run {double value=-1e20;int x=0,y=0,t=0;double target_x=0,target_y=0;};
inline double projected_shot(const Frame& f,const Run& run,int receiver=0) {
    Frame next=f;
    next.bx=run.target_x;next.by=run.target_y;
    next.bvx=run.x*.8;next.bvy=run.y*.8;
    int t=std::clamp(run.t,1,16);
    int close=distance(f.p[2],next.bx,next.by)<distance(f.p[3],next.bx,next.by)?2:3;
    for(int j=0;j<4;++j) {
        auto& b=next.p[j];double ux=next.bx-b.x,uy=next.by-b.y;
        if(j>=2 && j!=close) {
            ux=10750.-b.x;uy=4000.+(next.by-4000.)*.20-b.y;
        }
        double d=std::max(1.,std::hypot(ux,uy));
        double run=field::geo.radius[t]*(j==close?.72:.36);
        b.x=std::clamp(b.x+b.vx*field::geo.coast[t]+ux/d*run,300.,11700.);
        b.y=std::clamp(b.y+b.vy*field::geo.coast[t]+uy/d*run,300.,7700.);
        b.cd=std::max(0,b.cd-t);
    }
    double d=std::max(1.,std::hypot(run.x,run.y));
    if(receiver){std::swap(next.p[0],next.p[1]);next.idx^=1;}
    next.p[0].x=next.bx-run.x/d*405.;next.p[0].y=next.by-run.y/d*405.;
    return std::clamp(finish(next,455).margin,-1300.,1500.);
}
inline Run advance(const Frame& f,const Config& cfg) {
    Run best;const auto& me=f.p[0];
    std::array<Run,4> forward{};
    const auto reach=field::reach_table(f);
    double speed=std::hypot(me.vx,me.vy);
    double launch=std::clamp(103.+.78*speed,120.,(cfg.style&32) && f.bx>5700?225.:345.)*cfg.tempo;
    for(int h=-4;h<=4;++h) {
        double angle=h*.30;double ux=std::cos(angle),uy=std::sin(angle);
        for(double scale:{.72,1.,1.29}) {
            int kx=int(std::lround(launch*ux*scale)),ky=int(std::lround(launch*uy*scale));
            field::Path track;field::trajectory(f,kx,ky,track);
            int t=field::arrival(track,reach[0],6);
            if(t>=int(track.size()))continue;
            auto& b=track[t];int enemy=std::min(field::arrival(track,reach[2],std::max(1,f.p[2].cd)),
                                               field::arrival(track,reach[3],std::max(1,f.p[3].cd)));
            const double wall=std::min(double(b.y),8000.-b.y);
            const double body_x=me.x+me.vx,body_y=me.y+me.vy;
            const double separation=std::hypot(f.bx+kx-body_x,f.by+ky-body_y);
            double val=.43*(b.x-f.bx)-.12*std::abs(b.y-4000.)-34.*t
                  +95.*std::clamp(enemy-t,-12,8)-1.4*std::max(0.,550.-wall)
                  -2.4*std::max(0.,460.-separation);
            if((cfg.style&4096) && f.bx>4300) {
                double lane=4000.+(f.by>4000?1.:-1.)*(b.x>10300?880.:1650.);
                val+=.24*(b.x-f.bx)-.9*std::abs(b.y-lane);
            }
            Run trial{val,kx,ky,t,double(b.x),double(b.y)};
            if(val>best.value)best=trial;
            if((cfg.style&256) && f.bx>5100) {
                int slot=std::clamp((h+4)*4/9,0,3);
                if(val>forward[slot].value)forward[slot]=trial;
            }
        }
    }
    if((cfg.style&256) && f.bx>5100) {
        best=Run{};
        for(auto r:forward)if(r.t) {
            r.value+=1.35*projected_shot(f,r);
            if(r.value>best.value)best=r;
        }
    }
    return best;
}
inline Run pass(const Frame& f,const Config& cfg) {
    Run best;const auto& mate=f.p[1];
    if(mate.x<5400)return best;
    const auto reach=field::reach_table(f);
    std::array<Run,4> choices{};
    int index=0;
    for(int t:{4,8,13,18}) {
        double px=mate.x+field::geo.coast[t]*mate.vx,py=mate.y+field::geo.coast[t]*mate.vy;
        double dx=px-f.bx,dy=py-f.by,d=std::max(1.,std::hypot(dx,dy));
        for(double speed:{380.,590.,799.}) {
            int kx=std::lround(speed*dx/d),ky=std::lround(speed*dy/d);
            field::Path path;if(field::trajectory(f,kx,ky,path)<0)continue;
            int tx=field::arrival(path,reach[1],std::max(1,mate.cd));
            if(tx>18 || tx>=int(path.size()))continue;
            auto q=path[tx];if(q.x<6300)continue;
            int opp=std::min(field::arrival(path,reach[2],std::max(1,f.p[2].cd)),field::arrival(path,reach[3],std::max(1,f.p[3].cd)));
            if(opp<tx+1)continue;
            double clear=std::hypot(f.bx+kx-f.p[0].x-f.p[0].vx,f.by+ky-f.p[0].y-f.p[0].vy);
            double value=.27*q.x-.12*std::abs(double(q.y)-4000.)+100.*std::min(opp-tx,7)-27.*tx
                         -3.*std::max(0.,450.-clear);
            if(value>choices[index].value)choices[index]={value,kx,ky,tx,double(q.x),double(q.y)};
        }
        ++index;
    }
    for(auto r:choices)if(r.t) {
        r.value=projected_shot(f,r,1)+.15*(r.value-2200.);
        if(r.value>best.value)best=r;
    }
    return best;
}
inline Run recycle(const Frame& f) {
    Run best;
    const auto reach=field::reach_table(f);const auto& mate=f.p[1];
    double tx=std::clamp(std::min(mate.x+3*mate.vx,f.bx-1300.),1700.,8500.);
    for(double y:{mate.y,1900.,3950.,6150.}) {
        double dx=tx-f.bx,dy=y-f.by,n=std::max(1.,std::hypot(dx,dy));
        for(double speed:{240.,375.,535.,725.}) {
            int kx=std::lround(speed*dx/n),ky=std::lround(speed*dy/n);
            field::Path path;if(field::trajectory(f,kx,ky,path)<0)continue;
            int a=field::arrival(path,reach[0],6),b=field::arrival(path,reach[1],std::max(1,mate.cd));
            int ot=std::min(field::arrival(path,reach[2],std::max(1,f.p[2].cd)),field::arrival(path,reach[3],std::max(1,f.p[3].cd)));
            int t=std::min(a,b);if(t+3>=ot || t>=int(path.size()))continue;
            auto q=path[t];if(q.x<1300||q.x>f.bx-700)continue;
            double clear=std::hypot(f.bx+kx-f.p[0].x-f.p[0].vx,f.by+ky-f.p[0].y-f.p[0].vy);
            if(clear<450.)continue;
            double u=150.*std::min(ot-t,12)-17.*t+.12*q.x+.08*std::abs(q.y-4000.);
            if(u>best.value)best={u,kx,ky,t,double(q.x),double(q.y)};
        }
    }
    return best;
}
}

struct Carriage {
    CarriageHold possession{};
    int expire=-1,carrier=-1,last_score=-1,stage=-1,reserve=-1,cover_until=-1,still=0;
    void adjust(const Frame& f,Plan& p) {
        using namespace carriage;
        const Config& cfg=FLY_CARRIAGE_CONFIG;
        if(cfg.style&16384) {
            possession.adjust(f,p,cfg.tie_start,cfg.behind_start);
            return;
        }
        if(f.my+f.opp!=last_score || !f.t) {
            last_score=f.my+f.opp;expire=-1;carrier=-1;stage=-1;cover_until=-1;still=0;
        }
        const bool center=!f.bvx && !f.bvy && f.bx==6000 && !f.p[0].vx && !f.p[1].vx;
        if(center || f.my>f.opp)return;
        if((cfg.style&8192) && f.my==f.opp)return;
        if((cfg.style&8) && f.my==f.opp && f.left>cfg.tie_start)return;
        if((cfg.style&16) && f.my<f.opp && f.left>cfg.behind_start && f.my+1==f.opp)return;
        const auto& me=f.p[0];const auto& mate=f.p[1];
        const double d0=distance(me,f.bx,f.by),d1=distance(mate,f.bx,f.by);
        const double ed=std::min(distance(f.p[2],f.bx,f.by),distance(f.p[3],f.bx,f.by));
        const double bv=std::hypot(f.bvx,f.bvy);
        still=bv<65 && ed>cfg.trigger ? still+1:0;
        auto cover=[&] {
            double gx=std::clamp(f.bx*.105,360.,1050.);
            p.tx=gx;p.ty=4000+(f.by-4000.)*gx/std::max(f.bx,650.);
            field::Path path;int goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
            if(goal>=0)return;
            const auto reach=field::reach_table(f);
            int j=std::clamp(field::arrival(path,reach[0],me.cd),1,int(path.size())-1);
            aim(me,p,path[j].x,path[j].y,j);
        };
        if((cfg.style&64) && f.idx==reserve && cover_until>=f.t && d0>500) {cover();return;}
        if(ed<cfg.release && std::min(d0,d1)>ed+250) {expire=-1;carrier=-1;return;}
        bool safe=ed>cfg.trigger && bv<190 && f.bx<10200;
        if(cfg.style&128)safe=still>=5;
        if(safe && (expire<f.t || carrier<0)) {
            carrier=d0+.01*f.idx<d1+.01*(f.idx^1)?f.idx:(f.idx^1);
            expire=f.t+70;stage=f.t;reserve=carrier^1;
        }
        if(f.t>expire || carrier<0)return;
        if(std::min(d0,d1)+1000<ed)expire=f.t+65;
        if(f.t-stage>15 && ((d0<500 && d1>900)||(d1<500 && d0>900)))
            carrier=d0<d1?f.idx:(f.idx^1);
        bool kicker=d0<=500 && !me.cd;
        if(f.idx!=carrier && !kicker) {
            if(cfg.style&512) {
                if(bv>285) {
                    field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
                    const auto reach=field::reach_table(f);
                    int self=field::arrival(path,reach[0],me.cd),other=field::arrival(path,reach[1],mate.cd);
                    if(self+1<other && self<int(path.size())) {
                        auto q=path[self];aim(me,p,q.x,q.y,self);return;
                    }
                }
                p.tx=std::clamp(f.bx+1350.,5550.,9050.);
                p.ty=4000.+(f.by>4000?-1.:1.)*1580.;
                return;
            }
            if(cfg.style&64){cover_until=f.t+40;cover();return;}
            if(cfg.style&4) {
                double x=std::clamp(f.bx*.16,470.,1750.);
                p.tx=x;p.ty=4000+(f.by-4000)*x/std::max(f.bx,650.);
                return;
            }
            double tx=std::clamp(f.bx+3000.,6900.,10500.);
            double y=4000+(f.by>=4000?-1.:1.)*(cfg.style&1?1600.:1000.);
            p.tx=tx;p.ty=y;
            return;
        }
        if(kicker) {
            double confidence=-1e20;
            if(f.bx>=5300 || ed<cfg.press) {
                auto shot=finish(f);
                confidence=shot.margin;
                if((cfg.style&1024) && ed<cfg.press+300. && shot.margin<cfg.risk && f.bx>4550 && f.left>34) {
                    auto retreat=recycle(f);
                    if(retreat.t) {
                        p.kx=retreat.x;p.ky=retreat.y;
                        if(distance(mate,retreat.target_x,retreat.target_y)<distance(me,retreat.target_x,retreat.target_y)) {
                            carrier=f.idx^1;reserve=f.idx;p.tx=std::max(1600.,f.bx-1900.);p.ty=4000.;
                        } else aim(me,p,retreat.target_x,retreat.target_y,retreat.t);
                        return;
                    }
                }
                if((cfg.style&512) && f.bx>6000 && shot.margin<cfg.risk+80) {
                    auto cross=pass(f,cfg);
                    if(cross.t && cross.value>std::max(shot.margin+110.,-300.)) {
                        p.kx=cross.x;p.ky=cross.y;carrier=f.idx^1;reserve=f.idx;
                        p.tx=std::max(1800.,f.bx-2700.);p.ty=4000.+(f.by-4000.)*.2;
                        return;
                    }
                }
                if(shot.kx && (shot.margin>cfg.risk || (f.bx>cfg.shoot && ed<cfg.press)
                     || ((cfg.style&2) && f.bx>cfg.shoot))) {
                    p.kx=shot.kx;p.ky=shot.ky;expire=-1;return;
                }
            }
            if((cfg.style&2048) && f.bx>4400 && ed>cfg.release && confidence<cfg.risk
                 && std::min(f.by,8000.-f.by)>420) {
                // Let player-to-ball contact advance the ball while keeping the
                // next kick available. A diagonal entrance makes room on the
                // far post and keeps a quick counterpass in range.
                double end_y=4000+(f.by>4000?1.:-1.)*740.;
                double ux=12000.-f.bx,uy=end_y-f.by;
                double length=std::max(1.,std::hypot(ux,uy));ux/=length;uy/=length;
                double along=(f.bx-me.x)*ux+(f.by-me.y)*uy;
                double cross=(f.bx-me.x)*uy-(f.by-me.y)*ux;
                if(along>200 && std::abs(cross)<385) {
                    p.kx=p.ky=0;p.tx=f.bx+ux*1500.;p.ty=f.by+uy*1500.;
                    return;
                }
                if(bv<125.) {
                    p.kx=p.ky=0;
                    p.tx=f.bx-ux*445.;p.ty=f.by-uy*445.;
                    return;
                }
            }
            if(ed<cfg.release+160) {expire=-1;return;}
            auto run=advance(f,cfg);
            if(run.t) {
                p.kx=run.x;p.ky=run.y;aim(me,p,run.target_x,run.target_y,run.t);
                return;
            }
        }
        field::Path route;field::trajectory(f,int(f.bvx),int(f.bvy),route);
        auto reach=field::reach_table(f);int t=field::arrival(route,reach[0],me.cd);
        auto& q=route[std::clamp(t,0,int(route.size())-1)];
        aim(me,p,q.x,q.y,t);
    }
};
