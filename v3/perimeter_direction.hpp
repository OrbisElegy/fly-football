#pragma once
// A sideline outlet against a compressing front. Candidate passes are ranked
// by the next control point and by how close the defenders can get en route.
struct PerimeterExpert {
    int variant=32;
    int sideline=0,rail_push=24;
    struct Outlet { double value=-1e12; int kx=0,ky=0,receiver=0,time=0; double x=0,y=0; };
    double target_x=0,target_y=0;
    int until=-1,runner=-1;
    DefensePerimeter wall{};
    int gather_until=-1,wall_side=1;
    double gather_x=0,gather_y=0;
    int check_at=-1;
    double check_x=0.,check_y=0.;
    bool stalled=false;

    static bool contact(const Frame& f,int j) {
        return !f.p[j].cd && std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by)<=500.;
    }
    // Both runners commit from the instant of the pass. A first touch beside
    // the board brakes the ball before the opponent can reach it.
    bool board(const Frame& f,Plan& p,int mode){
        const auto& striker=f.p[f.idx];
        bool start=f.bx==6000. && !f.bvx && !f.bvy && striker.x==5500. &&
             striker.y==f.by && !striker.vx && !striker.vy && f.p[f.idx^1].x==2000.;
        if(start){
            wall={};
            double best=-1e18; int ux=0,uy=0;
            field::Path path;
            for(int sign:{-1,1}){
                if(sideline && sign!=sideline)continue;
                double line=sign>0?150.:7850.;
                for(int speed=270;speed<=800;speed+=40)for(int deg=78;deg<=160;deg+=4){
                    double angle=deg*.0174532925199433;
                    int vx=int(std::lround(speed*std::cos(angle))),vy=-sign*int(std::lround(speed*std::sin(angle)));
                    field::trajectory(f,vx,vy,path);
                    for(int t=10;t<std::min(36,int(path.size()));++t){
                        const auto& q=path[t];
                        if(std::abs(q.y-line)>330 || q.x<1450 || q.x>9400)continue;
                        auto slack=[&](int j,double x,double y){
                            const auto& b=f.p[j];
                            return field::geo.radius[t]-std::hypot(x-b.x,y-b.y);
                        };
                        double a=slack(f.idx,q.x+300,q.y+200*sign),b=slack(f.idx^1,q.x-300,q.y+200*sign);
                        double them=std::max(slack(2,q.x,q.y),slack(3,q.x,q.y))+490.;
                        // Prefer a brief window with two teammates in reach
                        // and enough time for the first to stop a bouncing ball.
                        double score=std::min(100.,std::min(a,b))-.65*std::max(0.,them+150.)
                               -.16*std::abs(q.y-line)-.14*std::hypot(q.vx,q.vy)+.065*q.x-4*t;
                        if(mode&2)score+=.25*(std::min(400.,std::min(a,b))-std::clamp(them,-1500.,1500.));
                        if(mode&4)score+=.27*q.x;
                        if(score>best){best=score;ux=vx;uy=vy;gather_x=q.x;gather_y=line;wall_side=sign;gather_until=f.t+t+4;}
                    }
                }
            }
            if(best>-1e17){p.kx=f.idx==0?ux:0;p.ky=f.idx==0?uy:0;}
        }
        if(start)check_at=-1;
        if(f.t<=gather_until) {
            p.tx=gather_x+(f.idx==0?317.:-317.);
            p.ty=gather_y+wall_side*195.;
            if(!start){
                p.kx=p.ky=0;
                if(contact(f,0)&&std::abs(f.by-gather_y)<685.) {
                    p.ky=-wall_side*int(std::clamp(std::abs(f.by-gather_y)*.15,5.,80.));
                    if(std::abs(f.by-gather_y)<135.){gather_until=-1;wall.pinned=true;}
                }
                if(contact(f,2)||contact(f,3))gather_until=-1;
            }
            return true;
        }
        if(wall.pinned || std::min(f.by,8000.-f.by)<160.) {
            bool active=wall.adjust(f,p,true,f.left<=8);
            if(active&&wall.pinned&&f.left>8)drive(f,p);
            return active;
        }
        return false;
    }
    void drive(const Frame& f,Plan& p){
        double sign=f.by<4000.?1.:-1.,depth=std::min(f.by,8000.-f.by);
        if(f.bx>11370&&depth>2390.)return;
        if(check_at<0 || f.t-check_at>=32){
            stalled=check_at>=0 && std::hypot(f.bx-check_x,f.by-check_y)<300.;
            check_at=f.t;check_x=f.bx;check_y=f.by;
        }
        if(!stalled)return;
        const double gaps[3]={depth-150.,(11000.-f.bx+depth)*.70710678-150.,11850.-f.bx};
        double near=std::min({gaps[0],gaps[1],gaps[2]});
        if(near>230.)return;
        double side=std::exp(-(gaps[0]-near)/150.),corner=std::exp(-(gaps[1]-near)/150.),
               end=std::exp(-(gaps[2]-near)/150.);
        double ax=side+corner*.70710678,ay=end+corner*.70710678,mag=std::hypot(ax,ay);
        ax/=mag;ay/=mag;
        double forward=(f.p[0].x-f.p[1].x)*ax+sign*(f.p[0].y-f.p[1].y)*ay;
        bool front=forward>0.||(forward==0.&&!f.idx);
        p.tx+=ax*115.;p.ty+=sign*ay*115.;
        if(front||!contact(f,0)||std::hypot(f.bvx,f.bvy)>100.)return;
        p.kx=std::lround(rail_push*ax+12.*ay);
        p.ky=std::lround(sign*(rail_push*ay-12.*ax));
    }
    void adjust(const Frame& f,Plan& p){
        if(!f.t){until=-1;runner=-1;gather_until=-1;check_at=-1;stalled=false;wall={};}
        if(board(f,p,0))return;
        bool me=contact(f,0),mate=contact(f,1);
        if((contact(f,2)||contact(f,3))&&!(me||mate))until=-1;
        int toucher=me?0:1;
        if(me&&mate)toucher=f.p[0].x<f.p[1].x?0:1;
        if((me||mate) && !(contact(f,2)||contact(f,3))) {
            auto r=field::reach_table(f);
            field::Path path;
            path.reserve(field::horizon+2);
            Outlet best;
            auto probe=[&](double dx,double dy,double force){
                double length=std::hypot(dx,dy);
                if(length<1)return;
                int kx=int(std::lround(dx*force/length)),ky=int(std::lround(dy*force/length));
                int goal=field::trajectory(f,kx,ky,path);
                const int end=int(path.size())-1;
                if(end<1)return;
                int at[4];
                for(int j=0;j<4;++j)
                    at[j]=field::arrival(path,r[j],j==toucher?6:std::max(1,f.p[j].cd));
                int a=at[0]<=at[1]?0:1,us=at[a],opp=std::min(at[2],at[3]);
                if(goal>0 && end<opp && end<=us) {
                    double v=40000.+std::min(12,opp-end)*210.-end*33.;
                    for(const auto& b:f.p) if(std::hypot(f.bx+kx-b.x-b.vx,f.by+ky-b.y-b.vy)<455.)v-=12000.;
                    if(v>best.value)best={v,kx,ky,a,end,double(path.back().x),double(path.back().y)};
                    return;
                }
                int t=std::min({us,opp,end});
                if(t<1)return;
                auto q=path[t];
                const int lead=std::clamp(opp-us,-9,9);
                double v=lead*(lead<0?680.:250.)+(us<opp?1900.:-1700.)+q.x*.7-24.*t;
                // A wide exit isolates the nearby challenger, while a receiver
                // in the crease needs the full shooting aperture.
                if(q.x<9300.)v+=std::abs(q.y-4000.)*.30;
                else v-=std::abs(q.y-4000.)*.45;
                if(variant&4)v+=.32*q.x;
                // Consecutive early touches are wasteful when coasting to
                // a teammate already running clear of the closest defender.
                if(a==toucher&&us>=6 && us<opp)v+=350.;
                for(const auto& b:f.p) {
                    double d=std::hypot(f.bx+kx-b.x-b.vx,f.by+ky-b.y-b.vy);
                    if(d<455.)v-=(455.-d)*40.;
                }
                if(goal<0&&end<=us+1)v-=25000.;
                if(v>best.value)best={v,kx,ky,a,us,double(q.x),double(q.y)};
            };
            for(int y=3025;y<5000;y+=115){
                const double dx=12075.-f.bx;
                probe(dx,y-f.by,800.);
                probe(dx,150.-f.by-(y-150.)/.8,800.);
                probe(dx,7850.-f.by+(7850.-y)/.8,800.);
            }
            constexpr double tau=6.283185307179586;
            for(int d=0;d<40;++d) {
                const double a=tau*d/40,dx=1000.*std::cos(a),dy=1000.*std::sin(a);
                for(int power:{180,280,390,540,680,800})probe(dx,dy,power);
            }
            if(best.value>-1e11) {
                p.kx=toucher==0?best.kx:0;p.ky=toucher==0?best.ky:0;
                runner=best.receiver^f.idx;
                until=f.t+std::clamp(best.time,3,22);
                target_x=best.x;target_y=best.y;
            }
        }
        if(f.t<=until && runner==f.idx) {
            const auto& b=f.p[0];
            int t=std::clamp(until-f.t,1,field::horizon);
            p.tx=target_x-(field::geo.coast[t]-4.)*b.vx;
            p.ty=target_y-(field::geo.coast[t]-4.)*b.vy;
        } else if(f.t<=until && f.bx>5500. && target_x>7000. && (variant&8)) {
            p.tx=std::clamp(target_x-1700.,4000.,9000.);
            p.ty=std::clamp(4000.+(4000.-target_y)*.5,2000.,6000.);
        }
    }
};
