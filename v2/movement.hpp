#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace fly_move {
constexpr int options=11, inputs=44;
struct Race {
    field::Path path;
    std::array<int,4> t{};
    int me,friend_best,enemy_best,friend_t,enemy_t;
    double rx, ry;
    int goal;
    explicit Race(const Frame& f) {
        me=f.idx;
        const auto reach=field::reach_table(f);
        goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
        for(int j=0;j<4;++j) {
            int k=j<2 ? (f.idx^j) : j;
            t[k]=field::arrival(path,reach[j],f.p[j].cd);
        }
        auto dist=[&](int i){const auto& b=f.p[i<2 ? (i^f.idx):i];return std::hypot(f.bx-b.x,f.by-b.y);};
        auto best=[&](int i,int j){return t[i]<t[j]||(t[i]==t[j]&&dist(i)<=dist(j))?i:j;};
        friend_best=best(0,1);enemy_best=best(2,3);
        friend_t=t[friend_best];enemy_t=t[enemy_best];
        const auto& b=point(std::min(friend_t,enemy_t));
        rx=b.x;ry=b.y;
    }
    const soccer::BallPt& point(int k)const{return path[std::clamp(k,0,int(path.size())-1)];}
};
inline std::array<float,inputs> features(const Frame& f,const Race& r) {
    std::array<float,inputs> x{};
    const float mirror=f.by>=4000?1.f:-1.f;
    int k=0;
    x[k++]=float(f.bx/6000.-1);x[k++]=float((f.by-4000)/4000.)*mirror;
    x[k++]=float(f.bvx/800);x[k++]=float(f.bvy/800)*mirror;
    for(int i=0;i<4;++i) {
        const auto& p=f.p[i<2?(i^f.idx):i];
        x[k++]=float((p.x-f.bx)/6000.);x[k++]=float((p.y-f.by)/4000.)*mirror;
        x[k++]=float(p.vx/360);x[k++]=float(p.vy/360)*mirror;x[k++]=float(p.cd/6.);
        x[k++]=float(r.t[i]/32.);
        x[k++]=float((p.x-6000)/6000.);
    }
    x[k++]=float(r.goal);x[k++]=float(r.rx/6000.-1);x[k++]=float((r.ry-4000)/4000.)*mirror;
    x[k++]=float(std::clamp(r.enemy_t-r.friend_t,-12,12))/12;
    for(int t:{3,8,16}) {
        auto b=r.point(t);
        x[k++]=float((b.x-f.bx)/7000.);x[k++]=float((b.y-f.by)/4000.)*mirror;
    }
    x[k++]=float(std::clamp(f.my-f.opp,-3,3))/3;
    x[k++]=float(f.left)/1200;
    return x;
}
inline void target(const Body& body,Plan& p,double x,double y,int tick) {
    auto n=std::clamp(tick,1,field::horizon);
    p.tx=x-(field::geo.coast[n]-4.)*body.vx;
    p.ty=y-(field::geo.coast[n]-4.)*body.vy;
}
inline void apply(const Frame& f,const Race& r,Plan& p,int choice) {
    if(!choice)return;
    const auto& me=f.p[0];
    bool chaser=r.friend_best==f.idx;
    const double ex=r.point(r.enemy_t).x,ey=r.point(r.enemy_t).y;
    const auto& receiver=f.p[5-r.enemy_best];
    const double d=std::max(1.,std::hypot(ex,ey-4000));
    const double gx=-ex/d,gy=(4000-ey)/d;
    bool in_danger=r.enemy_t<=r.friend_t+1;
    int t=r.t[f.idx];
    if(r.goal<0 && t<int(r.path.size())-1 && chaser) {
        const auto& b=r.point(std::min(t+1,int(r.path.size())-2));
        target(me,p,b.x,b.y,std::max(t,1));
        return;
    }
    if(choice==9) chaser=f.idx==0;
    if(choice==10 && r.friend_t>=r.enemy_t && r.rx<7200) {
        double x=std::clamp(ex*.15,340.,1190.);
        double side=(f.p[f.idx].y < f.p[1^f.idx].y ? -1.:1.)*(f.idx?-1.:1.);
        double y=4000+(ey-4000)*x/std::max(400.,ex)+side*560.;
        target(me,p,x,y,5);
        return;
    }
    if(chaser) {
        if(choice==3 || choice==7) {
            if(in_danger && r.enemy_t<t && r.enemy_t<16) {
                double shift=choice==3?510.:1050.;
                target(me,p,ex+gx*shift,ey+gy*shift,std::max(1,r.enemy_t+2));
                return;
            }
        }
        if(choice==6 && in_danger && r.enemy_t<t && r.enemy_t<18) {
            const auto& rival=f.p[r.enemy_best];
            target(me,p,rival.x+3*rival.vx,rival.y+3*rival.vy,4);
            return;
        }
        int offset=choice==4?2:choice==5?4:0;
        const auto& b=r.point(t+offset);
        double x=b.x, y=b.y;
        if(choice==2 && r.enemy_t<=r.friend_t+2 && r.rx<7500) {
            x+=gx*200;y+=gy*200;
        }
        target(me,p,x,y,std::max(1,t+offset));
        return;
    }
    double x,y;
    if(choice==1 || choice==9) {
        x=std::clamp(.12*ex-160.,340.,1400.);
        y=4000+(ey-4000)*x/std::max(ex,400.);
    } else if(choice==2 || choice==4) {
        if(in_danger) {
            x=std::clamp(.25*ex,410.,2600.);
            y=4000+(ey-4000)*x/std::max(ex,400.);
        } else {
            x=std::clamp(r.rx+(choice==2?1500.:3300.),4400.,10700.);
            y=4000+(r.ry>4000?-1:1)*(choice==2?1050.:1680.);
        }
    } else if(choice==3 || choice==6 || choice==7) {
        if(choice==7 && in_danger) {
            x=ex+gx*std::min(2550.,.40*ex);y=ey+gy*std::min(2550.,.40*ex);
        } else if(choice==6 || (in_danger && receiver.x < ex-500)) {
            x=std::max(450.,receiver.x-540.+2.0*receiver.vx);
            y=receiver.y+2.5*receiver.vy;
        } else {
            x=std::clamp(r.rx-2050.,1100.,7900.);
            y=4000+(r.ry-4000)*.46;
        }
    } else if(choice==5 || choice==8) {
        const double distance=choice==8?1250:2400;
        x=std::clamp(r.rx-distance,480.,9900.);
        y=std::clamp(r.ry+(r.ry>=4000?-1:1)*distance*.38,700.,7300.);
    } else {
        x=std::clamp(r.rx*.31,430.,5200.); y=4000+(r.ry-4000)*x/std::max(r.rx,400.);
    }
    p.tx=std::clamp(x,300.,11700.);p.ty=std::clamp(y,300.,7700.);
}
}

#include "movement_waypoint.hpp"
#include "movement_shape.hpp"
#include "movement_freeball.hpp"
#if __has_include("movement_waypoint_weights.inc")
#include "movement_waypoint_weights.inc"
#endif
#if !defined(FLY_WAYPOINT_FITTED) && __has_include("movement_weights.inc")
#include "movement_weights.inc"
#endif
struct Movement {
    fly_move::FreeBall freeball{};
    int strategy=0,last=-100,last_for=-1,last_against=-1,last_release=-100;
    void adjust(const Frame& f,Plan& p) {
#ifndef FLY_MOVE_PLAY_TIED
        if(f.my>=f.opp)return;
#endif
        fly_move::Race race(f);
#ifdef FLY_WAYPOINT_FITTED
#ifndef MOVEMENT_TEST_CHOICE
        const auto& me=f.p[0]; const auto& mate=f.p[1];
        int kx=p.kx,ky=p.ky,owner=(kx||ky)?1:0;
        if(!owner && !mate.cd && std::hypot(mate.x-f.bx,mate.y-f.by)<=500.) {
            Frame twin=f;std::swap(twin.p[0],twin.p[1]);twin.idx^=1;
            auto shot=field::kick(twin,field::reach_table(twin));
            kx=shot.kx;ky=shot.ky;owner=kx||ky?-1:0;
        }
        fly_move::WaypointObservation ob(f,race,kx,ky,owner);
        const auto prediction=fly_move::waypoint(ob.x);
#ifdef MOVEMENT_WAYPOINT_HORIZON
        int idx=MOVEMENT_WAYPOINT_HORIZON;
#else
        int idx=142;
#endif
        const int variant=idx/10;idx%=10;
        if(variant>=30 && freeball.adjust(f,race,p,variant-30))return;
        if(variant>=20) {
            if(last_for!=f.my || last_against!=f.opp || !f.t)last_release=-100;
            last_for=f.my;last_against=f.opp;
            if(owner)last_release=f.t;
            else if((std::hypot(f.p[2].x-f.bx,f.p[2].y-f.by)<=500. && !f.p[2].cd)
                 || (std::hypot(f.p[3].x-f.bx,f.p[3].y-f.by)<=500. && !f.p[3].cd))last_release=-100;
            auto since=f.t-last_release;
            const int method=variant-20;
            bool preserve=false;
            if(method<=3)preserve=since<=std::array<int,4>{1,5,11,22}[method];
            if(method==4)preserve=race.friend_t<=race.enemy_t;
            if(method==5)preserve=since<=10 || race.friend_t+1<race.enemy_t;
            if(method==6)preserve=since<=10 || race.rx>8200;
            if(method==7)preserve=since<=6 && race.friend_best==f.idx;
            if(method==8)preserve=(since<=6 || race.rx>6900) && race.friend_best==f.idx;
            if(method==9)preserve=(since<=10 || race.rx>6900) && race.friend_best!=f.idx;
            if(preserve)return;
        }
        if(variant>=14) {
            const auto& config=FLY_MOVE_FORMATION;
            fly_move::formation(f,race,p,config,prediction,ob.mirror);
            return;
        }
        if(variant==1 && race.friend_best!=f.idx)return;
        if(variant==2 && race.friend_best==f.idx)return;
        if(variant==3 && (race.friend_best!=f.idx || race.friend_t<5))return;
        if(variant==4 && (race.friend_best==f.idx || race.enemy_t<=race.friend_t+2))return;
        if(variant>=5) {
            const int keeper=variant<=10?1:(race.friend_best^1);
            if(f.idx==keeper) {
                const bool deep=variant==5||variant==7||variant==9||variant==11;
                double gx=deep?390.:720., gy=4000;
                const double d=std::max(gx+100.,f.bx);
                gy+=(f.by-4000.)*std::clamp(gx/d,0.,.48);
                if(variant==9 || variant==10 || variant==13)
                    gx=std::clamp(f.bx*.19,440.,1620.);
                gy=std::clamp(gy,3220.,4780.);
                if(race.goal<0) {
                    int step=1;
                    while(step<int(race.path.size())-1 && race.point(step).x>gx+300)++step;
                    auto b=race.point(step);
                    fly_move::target(me,p,b.x,b.y,step);
                } else {
                    if(race.t[f.idx]<race.enemy_t && race.rx<gx+650) {
                        auto b=race.point(race.t[f.idx]);
                        fly_move::target(me,p,b.x,b.y,std::max(1,race.t[f.idx]));
                    } else {
                        p.tx=gx;p.ty=gy;
                    }
                }
                return;
            }
            if(variant==5 || variant==6 || variant==9 || variant==11 || variant==12) {
                int arrival=race.t[f.idx];
                auto b=race.point(arrival+2);
                if(race.enemy_t+1<arrival) {
                    auto attack=race.point(race.enemy_t);
                    double d=std::max(1.,std::hypot(attack.x,attack.y-4000));
                    fly_move::target(me,p,attack.x-500*attack.x/d,attack.y-500*(attack.y-4000)/d,
                                     std::max(2,race.enemy_t+2));
                } else fly_move::target(me,p,b.x,b.y,std::max(1,arrival));
                return;
            }
        }
        const int t=std::array<int,4>{2,4,7,12}[idx];
        const double x=me.x+field::geo.coast[t]*me.vx+field::geo.radius[t]*prediction[idx*2];
        const double y=me.y+field::geo.coast[t]*me.vy+field::geo.radius[t]*prediction[idx*2+1]*ob.mirror;
        fly_move::target(me,p,x,y,t);
        return;
#endif
#endif
        if(f.t<last || f.t-last>=6 || f.my!=last_for || f.opp!=last_against) {
            last=f.t;last_for=f.my;last_against=f.opp;
#ifdef MOVEMENT_TEST_CHOICE
            strategy=MOVEMENT_TEST_CHOICE;
#elif defined(MOVEMENT_LEARNED)
            strategy=fly_move::choose(fly_move::features(f,race));
#else
            strategy=0;
#endif
        }
        fly_move::apply(f,race,p,strategy);
    }
};
