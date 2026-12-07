#pragma once
// A sideline outlet against a compressing front. Candidate passes are ranked
// by the next control point and by how close the defenders can get en route.
struct PerimeterExpert {
    int variant=2;
    struct Outlet { double value=-1e12; int kx=0,ky=0,receiver=0,time=0; double x=0,y=0; };
    double target_x=0,target_y=0;
    int until=-1,runner=-1;
    DefensePerimeter wall{};
    int gather_until=-1,wall_side=1;
    double gather_x=0,gather_y=0;
    int check_at=-1;
    double check_x=0.,check_y=0.;
    bool stalled=false;
    int run_start=-1,run_shirt=0,pass_time=-1;
    double run_sign=1.,mark_y=0.,mark_x=0.;
    bool pocket=false;
    int last_park=-1000;
    int relay_tick=-1000,relay_runner=0;
    struct Shape{
        double head=317.,tail=317.,normal=195.,pace=90.,tap=12.,finish=2500.,boost=60.;
    } shape;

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
                if(variant>=704 && variant<768 && sign!=((variant-704)&1?-1:1))continue;
                double line=sign>0?150.:7850.;
                for(int speed=270;speed<=800;speed+=40)for(int deg=78;deg<=160;deg+=4){
                    double angle=deg*.0174532925199433;
                    int vx=int(std::lround(speed*std::cos(angle))),vy=-sign*int(std::lround(speed*std::sin(angle)));
                    if(variant>=96 && variant<192 && std::hypot(500.+vx,vy)<470.)continue;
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
                        if(variant>=128&&variant<192){
                            // Reserve enough speed to brake at the board before
                            // a hard rebound. Receivers may coast past it if
                            // an earlier segment lies inside their two paths.
                            double shrink=std::max(0.,std::hypot(q.vx,q.vy)-100.);
                            score-=.8*shrink;
                            if(variant>=160)score-=.22*std::abs(q.x-4400.);
                        }
                        if(mode&2)score+=.25*(std::min(400.,std::min(a,b))-std::clamp(them,-1500.,1500.));
                        if(mode&4)score+=.27*q.x;
                        if(score>best){best=score;ux=vx;uy=vy;gather_x=q.x;gather_y=line;wall_side=sign;gather_until=f.t+t+4;}
                    }
                }
            }
            if(best>-1e17){p.kx=f.idx==0?ux:0;p.ky=f.idx==0?uy:0;}
        }
        if(start){run_start=-1;pass_time=-1;check_at=-1;pocket=false;}
        if(run_start>=0){
            if(f.t-run_start<95){finish_run(f,p);return true;}
            run_start=-1;check_at=-1;
        }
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
            if(variant>=256 && variant<768 && (variant<704 || ((variant-704)&4))
                 && (variant<512 || variant>=640 || f.my>=f.opp) && wall.pinned && park(f,p))return true;
            if(variant>=320 && variant<384 && wall.pinned && wait_for_finish(f)) {
                return wall.adjust(f,p,false,false);
            }
            bool active=wall.adjust(f,p,true,f.left<=8 || (mode&8&&f.bx>11350&&f.my<f.opp));
            if(variant>=832&&variant<896&&active&&wall.pinned&&f.left>8){rail(f,p);return active;}
            if(variant>=896 && active && wall.pinned && early(f,p))return true;
            if(variant>=32&&active&&wall.pinned&&f.left>8)drive(f,p);
            return active;
        }
        return false;
    }
    void rail(const Frame& f,Plan& p){
        double sign=f.by<4000.?1.:-1.,depth=std::min(f.by,8000.-f.by);
        double g[3]={depth-150.,(11000.-f.bx+depth)*.70710678-150.,11850.-f.bx};
        auto near=std::min({g[0],g[1],g[2]});
        if(near>280.||std::hypot(f.bvx,f.bvy)>140.)return;
        if(check_at<0 || f.t-check_at>=32){
            stalled=check_at>=0 && std::hypot(f.bx-check_x,f.by-check_y)<280.;
            check_at=f.t;check_x=f.bx;check_y=f.by;
        }
        double wi[3];for(int i=0;i<3;i++)wi[i]=std::exp(-(g[i]-near)/180.);
        double ax=wi[0]+.70710678*wi[1],ay=wi[2]+.70710678*wi[1],mag=std::hypot(ax,ay);
        ax/=mag;ay/=mag;
        double forward=(f.p[0].x-f.p[1].x)*ax+sign*(f.p[0].y-f.p[1].y)*ay;
        bool front=forward>0.||(forward==0.&&!f.idx);
        bool advance=f.bx<11370.||depth<shape.finish;
        double pace=advance?shape.pace+(stalled?35.:0.):0.;
        double along=(front?shape.head:-shape.tail)+pace;
        p.tx=f.bx+ax*along-ay*shape.normal;
        p.ty=f.by+sign*(ay*along+ax*shape.normal);
        p.kx=p.ky=0;
        if(contact(f,0)&&((!front&&advance&&std::hypot(f.bvx,f.bvy)<28.)||f.t-last_park>181)){
            double tap=advance?shape.tap+(stalled?shape.boost:0.):0.;
            p.kx=std::lround(tap*ax+6.*ay);
            p.ky=std::lround(sign*(tap*ay-6.*ax));last_park=f.t;
        }
    }
    void drive(const Frame& f,Plan& p){
        double sign=f.by<4000.?1.:-1.,depth=std::min(f.by,8000.-f.by);
        if(f.bx>11370&&depth>2390.)return;
        if(check_at<0 || f.t-check_at>=32){
            stalled=check_at>=0 && std::hypot(f.bx-check_x,f.by-check_y)<300.;
            check_at=f.t;check_x=f.bx;check_y=f.by;
        }
        if(!stalled)return;
        if(variant>=768 && variant<832 && f.bx>11000. && f.bx<11805. && depth>560.&&depth<1450.
           && corner_relay(f,p))return;
        const double gaps[3]={depth-150.,(11000.-f.bx+depth)*.70710678-150.,11850.-f.bx};
        double near=std::min({gaps[0],gaps[1],gaps[2]});
        if(near>230.)return;
        double side=std::exp(-(gaps[0]-near)/150.),corner=std::exp(-(gaps[1]-near)/150.),
               end=std::exp(-(gaps[2]-near)/150.);
        double ax=side+corner*.70710678,ay=end+corner*.70710678,mag=std::hypot(ax,ay);
        ax/=mag;ay/=mag;
        double forward=(f.p[0].x-f.p[1].x)*ax+sign*(f.p[0].y-f.p[1].y)*ay;
        bool front=forward>0.||(forward==0.&&!f.idx);
        if(variant>=192 && variant<256 && f.bx>11335. && depth>620. && depth<2280. && f.left<135) {
            run_start=f.t;run_shirt=front?f.idx:1-f.idx;pass_time=-1;run_sign=sign;mark_x=f.bx;mark_y=f.by;
            finish_run(f,p);return;
        }
        int v=variant>=896?2:variant>=704?((variant-704)&2):variant>=512?2:variant>=384?((variant-384)>>4)&7:variant>=320?2:variant>=256?(variant-256)%64:(variant-32)%64;
        double shift=(v&16)?325.:115.;
        p.tx+=ax*shift;p.ty+=sign*ay*shift;
        if(!contact(f,0)||std::hypot(f.bvx,f.bvy)>100.)return;
        if(front&&!(v&8))return;
        static constexpr int powers[]{24,46,75,115,180,275,410,600};
        int impulse=powers[v&7];
        int out=(v&32)?impulse/2:12;
        p.kx=std::lround(impulse*ax+out*ay);
        p.ky=std::lround(sign*(impulse*ay-out*ax));
    }
    bool corner_relay(const Frame& f,Plan& p){
        if(f.t==relay_tick+1 && f.idx==relay_runner && contact(f,0)){
            p.kx=4;p.ky=0;return true;
        }
        if(f.t-relay_tick<8 || std::hypot(f.bvx,f.bvy)>55.)return false;
        double sign=f.by<4000.?1.:-1.;
        int front=((f.p[0].y-f.p[1].y)*sign>0)?0:1;
        if(!contact(f,front^1)||f.p[front].cd>1)return false;
        auto& recv=f.p[front];double best=-1.;int best_x=0,best_y=0;
        std::vector<soccer::BallPt> path;
        for(int ky=100;ky<=630;ky+=25)for(int kx=380;kx<=775;kx+=35){
            if(kx*kx+ky*ky>639000)continue;
            double x=f.bx+kx,y=f.by+ky*sign;
            bool body=false;
            for(const auto& b:f.p)if(std::hypot(x-b.x-b.vx,y-b.y-b.vy)<478.)body=true;
            if(body)continue;
            soccer::predict_ball(field::geo.cfg,int(f.bx),int(f.by),kx,int(sign)*ky,1,path);
            if(path.empty())continue;
            auto q=path[0];
            if(std::hypot(q.x-recv.x-recv.vx,q.y-recv.y-recv.vy)>455.)continue;
            double rival=1e5;
            for(int j=2;j<4;++j){
                const auto& b=f.p[j];
                rival=std::min(rival,std::hypot(q.x-b.x-b.vx,q.y-b.y-b.vy));
            }
            if(rival<540.+55.*((variant-768)&3))continue;
            double value=ky+.22*(q.x-f.bx)+.2*std::min(900.,rival);
            if(value>best){best=value;best_x=kx;best_y=int(sign)*ky;}
        }
        if(best<0.)return false;
        relay_tick=f.t;relay_runner=f.idx^front;
        p.kx=front?best_x:0;p.ky=front?best_y:0;return true;
    }
    bool park(const Frame& f,Plan& p) {
        double sign=f.by<4000.?1.:-1.;
        double d=std::min(f.by,8000.-f.by);
        int ky=int(std::lround(std::max(0.,3020.-d)));
        bool available=false;int kx=0;
        if(f.bx>11461.&&f.bx<=12000.&&ky<795){
            kx=int(std::sqrt(799.*799.-ky*ky));
            available=f.bx+kx>12152. && (contact(f,0)||contact(f,1)) && !contact(f,2)&&!contact(f,3);
        }
        double set=0.,release=2120.;
        if(variant>=640){
            set=2355.;release=2210.;
        } else if(variant>=384&&variant!=512){
            int v=variant-384;
            set=2330.+(v&3)*55.;
            release=set-105.+((v>>2)&3)*23.;
        }
        if(available&&d>=set)pocket=true;
        if(!pocket)return false;
        if(f.bx<11430. || d<release || std::hypot(f.bvx,f.bvy)>170.){pocket=false;return false;}
        wall.adjust(f,p,false,false);
        if(variant>=640){
            int v=variant-640;
            const bool front=(f.p[0].y-f.p[1].y)*sign>0;
            const double normal=front?(170.+70.*((v>>2)&3)):175.;
            double along=front?405.+55.*(v&3):-435.;
            p.tx=f.bx-normal;p.ty=f.by+sign*along;
            p.kx=p.ky=0;
            if(contact(f,0)&&(std::hypot(f.bvx,f.bvy)>12.||f.t-last_park>170)){
                p.kx=4;last_park=f.t;
            }
        }
        if(f.left==1&&available) {
            p.kx=contact(f,0)?kx:0;p.ky=contact(f,0)?int(sign)*ky:0;
        } else if(f.left<=4&&!available)wall.adjust(f,p,true,true);
        return true;
    }
    bool wait_for_finish(const Frame& f) const {
        if(f.bx>11000.)return false;
        int v=variant-320;
        static constexpr int rests[]={5500,6900,8200,9400};
        if(f.bx<rests[v&3])return false;
        double distance=(11000.-f.bx)+1450.+1750.;
        static constexpr int rate[]={13,18,23,28};
        int travel=int(distance/rate[(v>>2)&3])+25;
        return f.left>travel;
    }
    void finish_run(const Frame& f,Plan& p){
        int elapsed=f.t-run_start,v=(variant-192);
        const bool receiver=f.idx==run_shirt;
        double toward=run_sign;
        double depth=(mark_y<4000.?mark_y:8000.-mark_y);
        double posted=mark_y+toward*std::clamp(3350.-depth,850.,2300.);
        const auto& near=f.p[receiver?0:1];
        double open_x=(v&4)?10700.:11000.;
        double staging_y=mark_y+toward*760.;
        bool staged=(mark_y-near.y)*toward< -670.;
        double receive_x=(v&2)?11150.:11580.;
        if(receiver) {
            if(pass_time<0){
                p.kx=p.ky=0;
                p.tx=staged?receive_x:open_x;p.ty=staged?posted:staging_y;
            }
        } else if(pass_time<0){
            p.kx=p.ky=0;
            p.tx=mark_x-165.;p.ty=mark_y-toward*300.;
        }
        // Both processes select a release using the teammate's visible
        // position. A finished run is treated as a new open-play possession.
        bool release=(elapsed>=(v&1?12:20) && (staged||elapsed>28));
        if(release&&pass_time<0 && contact(f,receiver?1:0)){
            pass_time=f.t;
            if(!receiver) {
                double dx=near.x+near.vx*2-f.bx;
                double dy=near.y+near.vy*2-f.by;
                if(v&8){dx=185.;dy=toward*799.;}
                if(v&16){dx=-65.;dy=toward*799.;}
                if(v&32){dx-=450.;dy+=toward*240.;}
                double mag=std::max(1.,std::hypot(dx,dy));
                p.kx=int(std::lround(dx*795./mag));p.ky=int(std::lround(dy*795./mag));
            }
        }
        if(pass_time>=0&&f.t>pass_time){
            if(receiver){
                p.tx=std::clamp(f.bx+f.bvx*2.,10200.,11700.);
                p.ty=std::clamp(f.by+f.bvy*2.,1700.,6300.);
            }
            if(f.t-pass_time>=18 || (f.bx<10000.) || contact(f,2)||contact(f,3))run_start=-1;
        }
    }
    void adjust(const Frame& f,Plan& p){
        if(!f.t){until=-1;runner=-1;gather_until=-1;check_at=-1;stalled=false;wall={};}
        if(variant>=768 && variant<832 && f.t==relay_tick+1 && f.idx==relay_runner && contact(f,0)){
            p.kx=4;p.ky=0;wall.pinned=true;return;
        }
        if(variant>=16 && board(f,p,variant>=32?0:variant-16))return;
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
    bool early(const Frame& f,Plan& p){
        if(f.bx<11461. || f.bx>12000. || contact(f,2)||contact(f,3))return false;
        double sign=f.by<4000.?1.:-1.,d=std::min(f.by,8000.-f.by);
        int ky=int(std::lround(std::max(0.,3020.-d)));
        if(ky>=795)return false;
        int kx=int(std::sqrt(799.*799.-ky*ky));
        if(f.bx+kx<=12152.)return false;
        int v=variant-896;
        int threshold=std::array<int,4>{280,450,620,750}[v&3];
        double closest=std::min(std::hypot(f.p[2].x-f.bx,f.p[2].y-f.by),std::hypot(f.p[3].x-f.bx,f.p[3].y-f.by));
        double far=std::max(std::hypot(f.p[2].x-f.bx,f.p[2].y-f.by),std::hypot(f.p[3].x-f.bx,f.p[3].y-f.by));
        bool threatened=closest<710. && far<1720.;
        if(!((f.my<f.opp&&f.left>threshold) || ((v&4) && f.my==f.opp && threatened)))return false;
        p.kx=contact(f,0)?kx:0;p.ky=contact(f,0)?int(sign)*ky:0;
        return true;
    }
};
