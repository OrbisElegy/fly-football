#pragma once
#include "defense_predict.hpp"
#if __has_include("defense_end_weights.inc")
#include "defense_finish.hpp"
#endif
namespace defense_play {
struct Settings {
    double keeper_depth=900, depth_factor=.18, challenge=1.0, pressure=0.55, advance=0.45, axis=1.0;
    int hold=4, shape=9, anticipatory=0, finish=0;
};
#ifndef DEFENSE_SETTINGS
#define DEFENSE_SETTINGS {}
#endif
inline const Settings cfg DEFENSE_SETTINGS;

inline double dist(const Body& b,double x,double y) { return std::hypot(x-b.x,y-b.y); }
inline void predict(const Body& me,Plan& p,double x,double y,int ticks) {
    int n=std::clamp(ticks,1,field::horizon);
    p.tx=x-(field::geo.coast[n]-4)*me.vx;
    p.ty=y-(field::geo.coast[n]-4)*me.vy;
}
inline double guard_x(double x) {
    return std::clamp(cfg.keeper_depth+cfg.depth_factor*(x-6000),350.,4400.);
}
inline Frame release_frame(const Frame& f,const field::Path& path,int delay,int shooter) {
    if(delay==0)return f;
    Frame s=f;
    const auto& q=path[std::min(delay,int(path.size())-1)];
    s.bx=q.x;s.by=q.y;s.bvx=q.vx;s.bvy=q.vy;s.t+=delay;s.left-=delay;
    for(auto& b:s.p){
        b.x=std::clamp(b.x+field::geo.coast[delay]*b.vx,300.,11700.);
        b.y=std::clamp(b.y+field::geo.coast[delay]*b.vy,300.,7700.);
        b.cd=std::max(0,b.cd-delay);
    }
    auto& b=s.p[shooter];double dx=s.bx-b.x,dy=s.by-b.y;
    double d=std::hypot(dx,dy);
    if(d>475) {
        const double inv=1/d;
        b.x+=dx*(d-475.)*inv;b.y+=dy*(d-475.)*inv;
        b.vx=.7*b.vx+.3*240.*dx*inv;b.vy=.7*b.vy+.3*240.*dy*inv;
    }
    return s;
}
inline void follow_release(const Frame& f,const field::Path& original,Plan& p,int en,int us,int shooter) {
    if(p.kx||p.ky||en>=us+1||en>10) return;
    Frame forecast=release_frame(f,original,en,shooter);
    const auto modes=predict_opponent_kick(forecast,shooter);
    const auto reach=field::reach_table(f);
    double nx=0,ny=0,total=0;
    int count=cfg.anticipatory==2?1:5;
    for(int i=0;i<count;++i){
        const auto& k=modes[i];
        if(k.prob<.055)continue;
        field::Path path;
        const int goal=field::trajectory(forecast,int(std::lround(k.kx)),int(std::lround(k.ky)),path);
        path.insert(path.begin(),original.begin(),original.begin()+en);
        if(path.size()>field::horizon+1)path.resize(field::horizon+1);
        const int a=field::arrival(path,reach[0],std::max(en+1,f.p[0].cd));
        const int b=field::arrival(path,reach[1],std::max(en+1,f.p[1].cd));
        const int last=int(path.size())-1;
        bool first=a<b||(a==b && f.idx==0);
        int t=std::clamp(a,1,last);
        double x=p.tx,y=p.ty;
        if(first || (goal<0 && a<=last && (b>=last-2 || a<=b+3))){
            x=path[t].x-(field::geo.coast[t]-4)*f.p[0].vx;
            y=path[t].y-(field::geo.coast[t]-4)*f.p[0].vy;
        }else if(goal<0){
            x=360.;y=std::clamp(double(path.back().y),2950.,5050.);
        }else{
            int opp=std::min(field::arrival(path,reach[shooter],en+6),field::arrival(path,reach[5-shooter],en+1));
            const auto& q=path[std::min(opp,last)];
            x=guard_x(q.x);
            y=std::clamp(4000.+(q.y-4000.)*x/std::max(500.,double(q.x)),2200.,5800.);
        }
        double dx=x-f.p[0].x-4*f.p[0].vx,dy=y-f.p[0].y-4*f.p[0].vy;
        double d=std::max(150.,std::hypot(dx,dy));
        double weight=k.prob*(goal<0?1.65:1.);
        nx+=weight*dx/d;ny+=weight*dy/d;total+=weight;
    }
    if(total>0) {
        p.tx=f.p[0].x+4*f.p[0].vx+850*nx/total;
        p.ty=f.p[0].y+4*f.p[0].vy+850*ny/total;
    }
}
struct RayPoint {int tick; double x,y;};
struct Ray { std::array<RayPoint,32> points{}; int length=0; double weight=1; };

// Move before the opponent strikes. For each potential scoring line, compare
// how much of the line both defenders could still reach after an initial run.
inline void cover_shots(const Frame& f,int their,int us,const soccer::BallPt& from,Plan& p) {
    if(their>9 || their>=us || from.x<280 || from.x>9800 || p.kx || p.ky) return;
    std::array<Ray,23> rays{};
    int nr=0;
    for (int aim_y : {3025,3330,3690,4000,4310,4670,4975}) {
        for(int bank : {0,-1,1}) {
            double dy=aim_y-from.y;
            if(bank<0) dy=150.-from.y-(aim_y-150.)/.8;
            if(bank>0) dy=7850.-from.y+(7850.-aim_y)/.8;
            const double dx=-50.-from.x, h=std::hypot(dx,dy);
            std::vector<soccer::BallPt> flight;
            const int goal=soccer::predict_ball(field::geo.cfg,from.x,from.y,
                std::lround(800*dx/h),std::lround(800*dy/h),29,flight);
            if(goal!=-1) continue;
            auto& ray=rays[nr++];
            ray.weight=bank==0?1.45:.65;
            for(int k=0;k<int(flight.size());++k) {
                const auto& b=flight[k];
                if(b.x < -370) break;
                ray.points[ray.length++]={their+k+1,double(b.x),double(b.y)};
            }
        }
    }
    if(nr==0) return;
    // Low-cost rival controls should still be challenged at the point of contact.
    auto& pressure=rays[nr++];
    pressure.weight=3.2;
    pressure.points[pressure.length++]={std::max(1,their),double(from.x),double(from.y)};
    constexpr int headings=12, choices=headings+1;
    struct Unit {double x,y;};
    static const auto unit=[] {
        std::array<Unit,choices> out{};
        for(int a=0;a<headings;++a) {
            const double rad=a*6.28318530718/headings;
            out[a]={std::cos(rad),std::sin(rad)};
        }
        return out;
    }();
    double coverage[2][choices][23]{};
    const int commit=std::clamp(their+1,2,6);
    for(int pl=0;pl<2;++pl) {
        const auto& b=f.p[pl];
        for(int a=0;a<choices;++a) {
            for(int r=0;r<nr;++r) {
                const auto& ray=rays[r]; double margin=-3000;
                for(int i=0;i<ray.length;++i) {
                    const auto& s=ray.points[i]; const int t=s.tick, left=std::max(0,t-commit);
                    const double reach=field::geo.radius[left];
                    const double initial=field::geo.radius[t]-reach;
                    double x=b.x+b.vx*field::geo.coast[t]+initial*unit[a].x;
                    double y=b.y+b.vy*field::geo.coast[t]+initial*unit[a].y;
                    x=std::clamp(x,300.,11700.); y=std::clamp(y,300.,7700.);
                    const double dx=s.x-x, dy=s.y-y;
                    margin=std::max(margin,reach+455-std::sqrt(dx*dx+dy*dy));
                }
                // Covers the path with diminishing returns as margin grows.
                coverage[pl][a][r]=margin/(240+std::abs(margin));
            }
        }
    }
    int best_a=0; double best=-1e9;
    for(int a=0;a<choices;++a) for(int b=0;b<choices;++b) {
        double value=0, worst=1;
        for(int r=0;r<nr;++r) {
            double v=std::max(coverage[0][a][r],coverage[1][b][r]);
            value+=rays[r].weight*v;
            if(r<nr-1) worst=std::min(worst,v);
        }
        value+=2.8*worst;
        if(value>best) {best=value;best_a=a;}
    }
    const auto& me=f.p[0];
    const double horizon=7;
    p.tx=me.x+4*me.vx+field::geo.radius[(int)horizon]*unit[best_a].x;
    p.ty=me.y+4*me.vy+field::geo.radius[(int)horizon]*unit[best_a].y;
}
}

struct Defense {
    int last_tap=0;
    int lead_mode=0;
    int burst_until=-1;
    int screen_runner=-1;
    int post_pass=-100;
    int wing_runner=-1, wing_stamp=-1, pass_stamp=-1;
    double wing_y=0;
    void adjust(const Frame& f,Plan& p) {
        using namespace defense_play;
        const Body& me=f.p[0]; const Body& mate=f.p[1];
        if(f.t==0){burst_until=-1;wing_stamp=pass_stamp=-1;wing_runner=-1;post_pass=-100;}
        if(f.t==0 || f.my!=f.opp || f.left>cfg.axis+cfg.depth_factor)screen_runner=-1;
        if(cfg.finish && f.my==f.opp) {
            if(f.t<burst_until)return;
#if __has_include("defense_end_weights.inc")
            if(cfg.finish>=3000 && f.left<=cfg.axis && f.left>=8 &&
               defense_finish::release(f,p,cfg.finish-3100,f.bx>8000)) {
                burst_until=f.t+f.left+1;return;
            }
            if(cfg.finish>=2000 && cfg.finish<3000 && f.left<=cfg.axis && f.left>=16 &&
               defense_finish::release(f,p,cfg.finish-2000)) {
                burst_until=f.t+std::min(f.left,40);return;
            }
            if(cfg.finish>=1000 && cfg.finish<2000 && f.left==int(cfg.axis) &&
               defense_finish::give_and_go(f,p,cfg.pressure,cfg.advance)) {
                burst_until=f.t+int(cfg.axis)+1;return;
            }
            if(cfg.finish>=300 && cfg.finish<1000 && f.left<=cfg.axis && defense_finish::shoot_window(f,p,cfg.pressure,cfg.finish-300)) {
                burst_until=f.t+int(cfg.axis)+1;return;
            }
            if(cfg.finish<300 && f.left<=40 && f.left>=16 && (40-f.left)%8==0 &&
               defense_finish::release(f,p,cfg.finish-100)) {
                burst_until=f.t+41;
                return;
            }
#endif
        }
        // Always leave initial attacking restarts to the opening play.
        if (f.my<=f.opp && cfg.shape!=8 && cfg.shape!=10 && f.bvx==0 && f.bvy==0 && f.bx==6000 && f.p[0].vx==0 && f.p[1].vx==0
            && std::min(dist(me,f.bx,f.by),dist(mate,f.bx,f.by))<=500.) return;
        const auto tab=field::reach_table(f);
        field::Path path;
        const int goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
        const int t0=field::arrival(path,tab[0],me.cd);
        const int t1=field::arrival(path,tab[1],mate.cd);
        const int opp0=field::arrival(path,tab[2],f.p[2].cd);
        const int opp1=field::arrival(path,tab[3],f.p[3].cd);
        const int en=std::min(opp0,opp1);
        const int ot=std::min(en,int(path.size())-1);
        const int us=std::min(t0,t1);
        bool chase=t0<t1 || (t0==t1 && (dist(me,f.bx,f.by)<dist(mate,f.bx,f.by)
                                     || (dist(me,f.bx,f.by)==dist(mate,f.bx,f.by) && f.idx==0)));
        const auto& contact=path[ot];
        if(cfg.shape>=9) {
            if(cfg.anticipatory>=2)follow_release(f,path,p,en,us,opp0<=opp1?2:3);
            if(cfg.hold && (f.my>f.opp || (cfg.shape==10 && f.my==f.opp && f.left>cfg.challenge))) hold(f,p,us,en);
            if((cfg.hold==11 || cfg.hold==12) && f.my==f.opp && f.left>100) wide_pass(f,p);
            if(cfg.anticipatory==6 && f.my==f.opp && f.left<=cfg.axis+cfg.depth_factor) screen_goalie(f,p);
            return;
        }
        const double threat_x=std::clamp(double(contact.x),400.,12000.);
        double gx=guard_x(threat_x);
        double gy=4000.+cfg.axis*(contact.y-4000.)*gx/threat_x;
        gy=std::clamp(gy,2400.,5600.);
        if(goal<0 && us<=int(path.size())-1 && chase) {
            int k=std::min(t0,int(path.size())-1);
            predict(me,p,path[k].x,path[k].y,k);
            return;
        }
        const double keeper_me=me.x+1.2*me.vx+.20*std::abs(me.y-4000);
        const double keeper_mate=mate.x+1.2*mate.vx+.20*std::abs(mate.y-4000);
        const bool goalie=keeper_me<keeper_mate || (keeper_me==keeper_mate && f.idx==1);
        const bool safe_take = t0+cfg.challenge < en && t0+2<=t1;
        if (goalie && !safe_take && !(f.bx<2300 && t0<=en && t0<t1)) {
            if(us+3<en && f.bx>6000) {
                const double advance=cfg.advance*(f.bx-6000);
                gx+=advance;
            }
            p.tx=gx;
            p.ty=gy;
        } else if (!goalie && (en+2<us || (en<=4 && en<=us))) {
            // Occupy the sightline from the future shooter, closing shoulder-first.
            double dx=400.-threat_x,dy=4000.-double(contact.y);
            double n=std::max(1.,std::hypot(dx,dy));
            const double distance=std::min(1200.,n*.35)*cfg.pressure;
            predict(me,p,contact.x+distance*dx/n,contact.y+distance*dy/n,std::max(2,ot+2));
        } else if(!goalie && !chase && us<=en+2 && f.bx<7000) {
            const double outlet=std::clamp(f.bx+1700.,2800.,9200.);
            p.tx=outlet; p.ty=std::clamp(4000.-(f.by-4000.)*.35,2100.,5900.);
        }
        if(cfg.shape>=1 && cfg.shape<=4 && f.bx>0) {
            // Two defenders can cover separate parts of the aperture before
            // abandoning their zones to challenge a loose ball.
            const bool free_win=t0+std::max(0.,cfg.challenge*.3)<en && chase;
            const bool imminent=t0<=1 && t0<=en;
            const double ex=std::max(410.,double(contact.x));
            const double ey=double(contact.y);
            const double sign=ey>=4000.?1.:-1.;
            if(!free_win && !imminent && !p.kx && !p.ky) {
                if(cfg.shape==1 || cfg.shape==2) {
                    const double bias=(goalie?-1.:1.)*sign;
                    const double depth=goalie?std::clamp(.6*gx,360.,1750.):
                                                    std::clamp(ex*(cfg.shape==1?.53:.29),680.,5500.);
                    const double edge=4000.+bias*580.;
                    p.tx=depth;
                    p.ty=std::clamp(edge+(ey-edge)*depth/ex,1450.,6550.);
                } else {
                    double guard_depth=std::clamp(gx*.55,340.,1450.);
                    const double me_y=me.y+2*me.vy, other_y=mate.y+2*mate.vy;
                    double side=me_y<other_y || (me_y==other_y && f.idx==0)?-1.:1.;
                    const double base=4000.+side*(cfg.shape==3?525.:690.);
                    p.tx=guard_depth;
                    p.ty=std::clamp(base+(ey-base)*guard_depth/ex,1800.,6200.);
                }
                if(goal<0 && t0< int(path.size()) && chase)
                    predict(me,p,path[t0].x,path[t0].y,t0);
            }
        }
        if (cfg.shape>=5 && cfg.shape<=7 && !p.kx && !p.ky) {
            const int striker=opp0<=opp1?2:3, receiver=5-striker;
            const double px=double(contact.x),py=double(contact.y);
            const double h=std::max(1.,std::hypot(px,py-4000));
            const double screen_x=px-std::min(h,700.)*px/h;
            const double screen_y=py-std::min(h,700.)*(py-4000.)/h;
            auto proximity=[&](int j) {
                const auto& b=f.p[j];
                return std::hypot(b.x+3*b.vx-screen_x,b.y+3*b.vy-screen_y);
            };
            bool closer=proximity(0)<proximity(1) || (proximity(0)==proximity(1) && f.idx==0);
            if(us+cfg.challenge<en && chase) {
                const int t=std::min(t0,int(path.size())-1);
                predict(me,p,path[t].x,path[t].y,t);
            } else if(closer && (en<us+2 || !chase)) {
                predict(me,p,screen_x,screen_y,std::max(3,ot+1));
            } else if (!closer && en<=us+2) {
                const auto& r=f.p[receiver];
                const double rx=r.x+2.7*r.vx, ry=r.y+2.7*r.vy;
                if(cfg.shape==5) {
                    p.tx=rx-610.;p.ty=ry;
                } else if (cfg.shape==6) {
                    p.tx=.58*rx+.42*px; p.ty=.58*ry+.42*py;
                } else {
                    p.tx=std::clamp(.47*px,350.,5800.);
                    p.ty=4000.+(py-4000.)*p.tx/std::max(1.,px);
                }
            }
        }
        if(cfg.shape==8 && f.my==f.opp && f.left>55) hold(f,p,us,en);
        if(cfg.anticipatory==1) cover_shots(f,en,us,contact,p);
        if(cfg.anticipatory>=2) follow_release(f,path,p,en,us,opp0<=opp1?2:3);
        if (cfg.hold && f.my>f.opp) hold(f,p,us,en);
    }
    void wide_pass(const Frame& f, Plan& p) {
        using namespace defense_play;
        const double rival=std::min(dist(f.p[2],f.bx,f.by),dist(f.p[3],f.bx,f.by));
        bool stopped=std::hypot(f.bvx,f.bvy)<50;
        if(wing_stamp==-1 && f.t>=25 && f.bx<7850 && stopped && rival>1500) {
            int j=defense_finish::striker_for(f);
            if(j<0)return;
            wing_runner=f.idx^j^1;wing_stamp=f.t;pass_stamp=-1;
            wing_y=(f.by>4000?1.:-1.)*(cfg.hold==12?-1.:1.);
        }
        if(wing_stamp<0)return;
        double tx=cfg.keeper_depth,ty=wing_y<0?680.:7320.;
        const int r=wing_runner^f.idx,k=r^1;
        const auto& receiver=f.p[r];const auto& holder=f.p[k];
        if(pass_stamp>=0) {
            if(f.t-pass_stamp>32 || (stopped && f.t-pass_stamp>7 && f.bx>8450)) {
                wing_stamp=-2; return;
            }
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            if(r==0) {
                int t=std::min(int(path.size())-1,field::arrival(path,reach[0],receiver.cd));
                predict(receiver,p,path[t].x,path[t].y,t);
                if(!receiver.cd && dist(receiver,f.bx,f.by)<=500.) {
                    double wall=wing_y<0?150.:7850.;
                    double delta=wall-f.by;
                    p.kx=0;p.ky=int(std::copysign(std::clamp(std::abs(delta)*.06+8.,4.,95.),delta));
                }
            } else {p.tx=f.bx-400.;p.ty=ty;p.kx=p.ky=0;}
            return;
        }
        if(stopped && dist(holder,f.bx,f.by)<620) {
            if(r==0) {
                p.tx=tx;p.ty=ty;p.kx=p.ky=0;
            } else {
                double dx=holder.x-f.bx,dy=holder.y-f.by,d=std::max(1.,std::hypot(dx,dy));
                p.tx=f.bx+dx*465/d;p.ty=f.by+dy*465/d;p.kx=p.ky=0;
            }
            bool ready=dist(receiver,tx,ty)<1600 || (rival<1300 && f.t-wing_stamp>=9);
            if(ready && !holder.cd && dist(holder,f.bx,f.by)<=500.) {
                field::Path path;auto reach=field::reach_table(f);
                double best=-1e10;int kx=0,ky=0;
                for(int dx:{-500,0,500})for(int dy:{-220,220})for(int v:{540,680,800}) {
                    auto shot=shots::aimed(tx+dx-f.bx,ty+dy-f.by,v);
                    field::trajectory(f,shot.x,shot.y,path);
                    int us=field::arrival(path,reach[r],std::max(1,receiver.cd));
                    int them=std::min(field::arrival(path,reach[2],1),field::arrival(path,reach[3],1));
                    if(us>22 || us>=int(path.size()))continue;
                    auto point=path[us];
                    double rank=.65*point.x-.6*std::abs(point.y-ty)+380.*std::clamp(them-us,-8,7)-us*19;
                    if(rank>best){best=rank;kx=shot.x;ky=shot.y;}
                }
                if(best>3000.) {
                    if(!k){p.kx=kx;p.ky=ky;}
                    pass_stamp=f.t;
                }
            }
        }else if(f.t-wing_stamp>2)wing_stamp=-2;
    }
    void screen_goalie(const Frame& f,Plan& p) {
        using namespace defense_play;
        if(screen_runner<0) {
            if(std::hypot(f.bvx,f.bvy)>90. || f.bx<7400.)return;
            bool ready0=!f.p[f.idx].cd && dist(f.p[f.idx],f.bx,f.by)<=500.;
            bool ready1=!f.p[f.idx^1].cd && dist(f.p[f.idx^1],f.bx,f.by)<=500.;
            if(!ready0&&!ready1)return;
            int striker=ready0&&(!ready1||f.p[f.idx].x<f.p[f.idx^1].x)?0:1;
            screen_runner=striker^1;
        }
        if(f.idx==screen_runner) {
            int k=f.p[2].x>f.p[3].x?2:3;
            const auto& goalie=f.p[k];
            p.tx=std::min(11700.,goalie.x+350.);
            p.ty=std::clamp(goalie.y+.7*goalie.vy,2700.,5300.);
            p.kx=p.ky=0;
        }else{
            const auto& b=f.p[0];double dx=b.x-f.bx,dy=b.y-f.by;
            double d=std::max(1.,std::hypot(dx,dy));
            p.tx=f.bx+465*dx/d;p.ty=f.by+465*dy/d;
            if(d<=500. && !b.cd) {
                p.kx=p.ky=0;
                if(std::hypot(f.bvx,f.bvy)>12.) {
                    p.kx=int(std::lround(2*dx/d));p.ky=int(std::lround(2*dy/d));
                }
            }
        }
    }
    void hold(const Frame& f,Plan& p,int us,int them) {
        using namespace defense_play;
        const auto& me=f.p[0]; const auto& mate=f.p[1];
        const bool left_or_right=(f.by<4000);
        const double wall=left_or_right?150.:7850.;
        const double s=left_or_right?1.:-1.;
        double h=std::abs(f.by-wall),speed=std::hypot(f.bvx,f.bvy);
        if (f.bx<850 || (cfg.hold<13 && f.bx>11200)) { lead_mode=0; return; }
        if(cfg.hold>=13) {
            // Parallel, diagonal and end boards form one continuous route.
            // Offset both bodies along its local tangent to roll the pin forward.
            double v=left_or_right?f.by:8000.-f.by;
            double gap[3]={v-150.,(11000.-f.bx+v)*.707106781187-150.,11850.-f.bx};
            double nearest=std::min({gap[0],gap[1],gap[2]});
            bool can=!me.cd && dist(me,f.bx,f.by)<=500.;
            if(f.my==f.opp && f.left<=8 && f.bx>11400. && (nearest<390. || f.t-post_pass<4)) {
                // Cross the goal line on this step. After the ball leaves the
                // field it can still be blocked by a body before the goal test.
                double dy=std::max(0.,3020.-v);
                if(dy<795.) {
                    int ky=std::lround(dy),kx=int(std::floor(std::sqrt(799.*799.-ky*ky)));
                    if(f.bx+kx>12005.) {
                        p.kx=can?kx:0;p.ky=can?int(s)*ky:0;return;
                    }
                }
                if(v>1410. && f.t-post_pass>5 && f.left>=2) {
                    int front=(mate.y-me.y)*s>0?1:0;
                    const auto& recv=f.p[front];const auto& back=f.p[front^1];
                    if(!recv.cd && !back.cd && dist(back,f.bx,f.by)<=500.) {
                        double dx=f.bx-recv.x-recv.vx;
                        double offset=std::sqrt(std::max(0.,480.*480.-dx*dx));
                        double signal=s*(recv.y+recv.vy-f.by)+offset;
                        int amount=int(std::clamp(signal,500.,799.));
                        if(v+amount>2240.) {
                            p.kx=0;p.ky=front==1?int(s)*amount:0;post_pass=f.t;return;
                        }
                    }
                }
            }
            if(nearest<155 && speed<90 && us<=them+3)lead_mode=1;
            if(lead_mode && nearest<390 && speed<140) {
                double wt[3];
                for(int i=0;i<3;++i)wt[i]=std::exp(-(gap[i]-nearest)/180.);
                double ax=wt[0]+.707106781187*wt[1];
                double ay=.707106781187*wt[1]+wt[2];
                double len=std::hypot(ax,ay);ax/=len;ay/=len;
                double d=(me.x-mate.x)*ax+(me.y-mate.y)*s*ay;
                double side=d<0 || (d==0 && f.idx==0)?-1.:1.;
                bool attack=f.my==f.opp;
                bool parked=f.bx>11370 && v>cfg.keeper_depth;
                double pace=attack && !parked?cfg.pressure:0.;
                double along=side*317.+pace;
                p.tx=f.bx+ax*along-ay*195.;
                p.ty=f.by+s*(ay*along+ax*195.);
                p.kx=p.ky=0;
                if(can && ((pace && side<0 && speed<23) || f.t-last_tap>183)) {
                    double impulse=pace?12.:0.;
                    p.kx=std::lround(impulse*ax+6.*ay);
                    p.ky=std::lround(s*(impulse*ay-6.*ax));
                    last_tap=f.t;
                }
                return;
            }
        }
        if (h<140 && speed<80 && us<=them+3) lead_mode=1;
        const bool can=me.cd==0 && dist(me,f.bx,f.by)<=500;
        if (lead_mode && h<410 && speed<120) {
            // Both bodies close the two approaches parallel to the side board.
            double side=(me.x<mate.x || (me.x==mate.x && f.idx==0))?-1.:1.;
            double push=(cfg.hold>=10 && f.my==f.opp && f.bx<cfg.keeper_depth)?cfg.pressure:0;
            p.tx=f.bx+side*317.+push; p.ty=wall+s*195.;
            if(can) {
                p.kx=p.ky=0;
                if(push>0 && side<0 && speed<24) {p.kx=10;p.ky=-int(s)*5;last_tap=f.t;}
                else if(f.t-last_tap>=182) { p.ky=-int(s)*4; last_tap=f.t; }
            }
            return;
        }
        const double rival=std::min(dist(f.p[2],f.bx,f.by),dist(f.p[3],f.bx,f.by));
        const double usdist=std::min(dist(me,f.bx,f.by),dist(mate,f.bx,f.by));
        if (cfg.hold>=2 && (us<=them+1 || (usdist<525 && rival>800)) && rival>(cfg.hold>=4?505:650)
            && ((can && rival>(cfg.hold>=4?520:795)) || (speed<90 && usdist<635))) {
            // Slow the ball while an opponent is covering the goal. The first
            // player keeps a body between the nearest rival and the ball.
            int nearest=dist(f.p[2],f.bx,f.by)<dist(f.p[3],f.bx,f.by)?2:3;
            double dx=f.p[nearest].x-f.bx,dy=f.p[nearest].y-f.by;
            double length=std::max(1.,std::hypot(dx,dy));dx/=length;dy/=length;
            bool close=dist(me,f.bx,f.by)+(f.idx?0.1:0)<dist(mate,f.bx,f.by)+(f.idx?0:0.1);
            double limit=cfg.hold>=8 && cfg.hold<10 ? cfg.keeper_depth : 10100.;
            bool late=cfg.hold<8 || cfg.hold>=10 || f.left<(limit-6000.)/7.+100;
            bool carry=cfg.hold>=5 && (cfg.hold<11 || cfg.hold>=13 || wing_stamp==-2) && f.my==f.opp && f.t>35 && late && f.bx<limit
                  && dist(me,f.bx,f.by)<1200 && dist(mate,f.bx,f.by)<1200 && rival>920;
            if(carry) close=me.x<mate.x || (me.x==mate.x && f.idx==0);
            if(close) {
                // Settle on the current side, without running through the ball.
                double rx=me.x-f.bx,ry=me.y-f.by;
                double norm=std::max(1.,std::hypot(rx,ry));
                p.tx=f.bx+rx*463./norm; p.ty=f.by+ry*463./norm;
                if(carry) {
                    p.tx=f.bx-420.; p.ty=f.by+std::clamp((f.by-4000.)/35.,-55.,55.);
                    if(cfg.hold>=14) {
                        double dir=f.by<4000?-1.:1.;
                        p.tx=f.bx-452.+3.5*f.bvx;
                        p.ty=f.by+3.5*f.bvy+dir*100.;
                    }
                }
            }
            else {
                double rx=mate.x-f.bx,ry=mate.y-f.by;
                double norm=std::max(1.,std::hypot(rx,ry)); rx/=norm;ry/=norm;
                if(cfg.hold>=4) {
                    double angle=std::atan2(me.y-f.by,me.x-f.bx);
                    double wanted=std::atan2(dy,dx);
                    double holder=std::atan2(ry,rx);
                    double gap=std::remainder(wanted-holder,6.28318530718);
                    if(std::abs(gap)<1.52) wanted=holder+std::copysign(1.52,gap);
                    double turn=std::remainder(wanted-angle,6.28318530718);
                    double through=std::remainder(holder-angle,6.28318530718);
                    if(turn*through>0 && std::abs(through)<std::abs(turn) && std::abs(through)>.16)
                        turn-=std::copysign(6.28318530718,turn);
                    double radius=std::abs(turn)>.55 ? 810. : 475.;
                    if(carry && cfg.hold==9 && rival>1450)radius=640.;
                    angle+=std::clamp(turn,-.65,.65);
                    p.tx=f.bx+std::cos(angle)*radius;p.ty=f.by+std::sin(angle)*radius;
                } else {
                double side=(me.x-f.bx)*(-ry)+(me.y-f.by)*rx>0?1.:-1.;
                p.tx=f.bx-rx*300.-ry*side*850.; p.ty=f.by-ry*300.+rx*side*850.;
                // Detour around the ball and the holder whenever a direct path crosses them.
                double ux=p.tx-me.x,uy=p.ty-me.y;
                const double l2=std::max(1.,ux*ux+uy*uy);
                double t=std::clamp(((f.bx-me.x)*ux+(f.by-me.y)*uy)/l2,0.,1.);
                if(std::hypot(me.x+t*ux-f.bx,me.y+t*uy-f.by)<720) {
                    p.tx=f.bx-ry*side*1150.+rx*440.;
                    p.ty=f.by+rx*side*1150.+ry*440.;
                }
                }
            }
            if(cfg.anticipatory==5 && f.my==f.opp && f.left<=cfg.axis+cfg.depth_factor && !close) {
                double side=f.by<4000?-1.:1.;
                p.tx=std::min(10500.,f.bx+1700.);
                p.ty=std::clamp(f.by+side*1250.,1600.,6400.);
            }
            if(cfg.anticipatory==4 && f.my==f.opp && f.left<=cfg.axis && !close) {
                // The blocker turns into a runner on the far side of the nearest marker.
                double free_side=f.p[nearest].y>f.by?-1.:1.;
                p.tx=std::min(10700.,f.bx+2050.);
                p.ty=std::clamp(f.by+free_side*1350.,1300.,6700.);
            }
            if(can) {
                p.kx=p.ky=0;
                if(carry && close) {
                    int pace=cfg.hold==5?14:(cfg.hold==6||cfg.hold>=10)?25:40;
                    p.kx=pace;p.ky=int(std::clamp((4000.-f.by)/90.,-8.,8.));
                    if(cfg.hold>=14){p.kx=cfg.hold==14?8:18;p.ky=f.by<4000?-32:32;}
                    last_tap=f.t;
                } else if(!carry && (speed>20 || f.t-last_tap>=220)) {
                    double mx=me.x-f.bx,my=me.y-f.by;
                    double md=std::max(1.,std::hypot(mx,my));
                    p.kx=int(std::round(3*mx/md));p.ky=int(std::round(3*my/md));
                    last_tap=f.t;
                }
            }
            return;
        }
        if (can && rival>1000. && (h<2200 || cfg.hold>=3)) {
            // Choose the speed by integer stopping distance so the ball reaches
            // the board slowly enough for both teammates to get there first.
            int v=1;
            for(;v<320;++v) { int run=0; for(int a=v;a;a=a*97/100)run+=a; if(run>=h+18)break; }
            p.kx=0; p.ky=-int(s*v);
            p.tx=f.bx; p.ty=wall+s*195.;
            last_tap=f.t;
        }
    }
};
