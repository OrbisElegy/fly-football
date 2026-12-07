/* Hand-coded ball-release component from meow-ai-arena,
soccer-train/control/gpt-6.2-astra/player.cpp.
MIT License

Copyright (c) 2026 meow-ai-arena contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
namespace pass_search {
constexpr int W = 12000, H = 8000, MID = 4000, N = 56;
constexpr double PI = 3.14159265358979323846;
struct V {
    double x = 0, y = 0;
    V operator+(V p) const { return {x+p.x,y+p.y}; }
    V operator-(V p) const { return {x-p.x,y-p.y}; }
    V operator*(double k) const { return {x*k,y*k}; }
    double sq() const { return x*x+y*y; }
    double len() const { return std::sqrt(sq()); }
    V unit() const { double d=len(); return d>0.0001 ? *this*(1/d) : V{}; }
};
double limit(double x,double lo,double hi) { return std::max(lo,std::min(x,hi)); }
struct Player { V pos,vel; int cd; };
struct Ball {
    int x,y,vx,vy;
    V pos() const { return {double(x),double(y)}; }
};
struct Command { int ax=0,ay=0,kx=0,ky=0,msg=0; };
struct Kick { int x=0,y=0; };
Kick capped(int x,int y);
Kick vector_kick(V d,int power);
struct Reach { V center; };
struct Intercept { int t; V point; double gap; int aim; };
std::array<double,N+1> glide{},travel{};
std::array<V,360> heading{};
Kick polar[801][360];
V fullRun[360];
int rolloutFrames=0;
Reach reach[4][N+1];
Player p[4];
Player previous[4];
V lastAccel[4], anticipated[4][N+1];
bool measured[4];
bool kickoff;
Ball ball;
int idx,tick,remaining,score,against,msg;
int boardEpoch=0;
double protect,urgency;
bool deadline=false;
int simulatedTime=0;
std::array<double,45> flightSquared{};

void init() {
    for(int n=1,v=800,distance=0;n<int(flightSquared.size());n++,v=v*97/100) {
        distance+=v;
        flightSquared[n]=double(distance)*distance;
    }
    for (int t=1;t<=N;t++) {
        glide[t]=1+0.9*glide[t-1];
        travel[t]=travel[t-1]+39.0*glide[t];
    }
    for (int i=0;i<360;i++) {
        heading[i]={std::cos(i*PI/180),std::sin(i*PI/180)};
        fullRun[i]={std::round(40*heading[i].x),std::round(40*heading[i].y)};
        for(int speed : {65,135,185,205,210,230,275,315,350,400,410,420,435,458,
                         520,535,600,625,650,665,670,800})
            polar[speed][i]=vector_kick(heading[i],speed);
    }
}

void rebuild_reach() {
    ++boardEpoch;
    for(int i=0;i<4;i++) for(int t=0;t<=N;t++) {
        V c=p[i].pos+p[i].vel*glide[t];
        V next=c+lastAccel[i]*(0.75*glide[t]);
        anticipated[i][t]={limit(next.x,300,W-300),limit(next.y,300,H-300)};
        c.x=limit(c.x,300,W-300); c.y=limit(c.y,300,H-300);
        reach[i][t]={c};
    }
}
void make_reach() {
    kickoff=ball.x==6000 && ball.vx==0 && ball.vy==0 && p[0].vel.sq()+p[2].vel.sq()==0
        && p[1].pos.x==2000 && p[3].pos.x==10000 && p[2].pos.x-p[0].pos.x==2000
        && (p[0].pos.x==4500 || p[0].pos.x==5500);
    for(int i=0;i<4;i++) {
        V a=p[i].pos-previous[i].pos-previous[i].vel;
        measured[i]=!kickoff && tick>0 && a.sq()<43*43;
        lastAccel[i]=measured[i] ? a : V{};
        previous[i]=p[i];
    }
    rebuild_reach();
}

// Keep the referee's integer truncation, wall order, and centre-crossing rule.
template<int a,int b> void corner(Ball &s,int c) {
    int pen=212-(a*s.x+b*s.y-c);
    if(pen<=0) return;
    s.x+=a*((pen+1)/2); s.y+=b*((pen+1)/2);
    int dot=a*s.vx+b*s.vy;
    if(dot<0) { s.vx-=9*dot*a/10; s.vy-=9*dot*b/10; }
}
int walls(Ball& s) {
    if(s.y>=3000 && s.y<=5000) {
        if(s.x<0) return -1;
        if(s.x>W) return 1;
    } else {
        if(s.x<150) { s.x=150; if(s.vx<0) s.vx=-4*s.vx/5; }
        if(s.x>W-150) { s.x=W-150; if(s.vx>0) s.vx=-4*s.vx/5; }
    }
    if(s.y<150) { s.y=150; if(s.vy<0) s.vy=-4*s.vy/5; }
    if(s.y>H-150) { s.y=H-150; if(s.vy>0) s.vy=-4*s.vy/5; }
    if(s.x<1220 || s.x>W-1220) {
        corner<1,1>(s,1000); corner<-1,1>(s,1000-W);
        corner<1,-1>(s,1000-H); corner<-1,-1>(s,1000-W-H);
    }
    s.vx=s.vx*97/100; s.vy=s.vy*97/100;
    return 0;
}
int advance(Ball& s) { s.x+=s.vx; s.y+=s.vy; return walls(s); }

double gap(int i,int t,V q,int lag=0) {
    const Reach& r=reach[i][t];
    return (q-r.center).len()-travel[std::max(0,t-lag)]-500;
}

struct Route {
    std::array<Ball,N+1> state;
    int end=N,goal=0;
    void predict(Ball b) {
        state[0]=b; end=N; goal=0;
        for(int k=1;k<=N;k++) {
            goal=advance(b); state[k]=b;
            if(goal) { end=k; break; }
        }
    }
};

Intercept intercept(const Route& path,int i,int cd) {
    Intercept best{N+12,path.state[path.end].pos(),1e9,path.end};
    for(int t=0;t<=path.end;t++) {
        V q=path.state[t].pos();
        double d=gap(i,t,q);
        if(t>=cd && d<=0) return {t,q,d,t};
        if(d<best.gap) { best.point=q; best.gap=d; best.aim=t; }
    }
    return best;
}

V accelerate(V force) {
    double len=force.len();
    if(len>40) force=force*(40/len);
    return {std::round(force.x),std::round(force.y)};
}
V run_to(int i,V q,int t) {
    t=std::clamp(t,1,N);
    V dir=q-p[i].pos-p[i].vel*glide[t];
    return accelerate(dir);
}
V settle(int i,V q) {
    V d=q-p[i].pos;
    return accelerate(d*0.14-p[i].vel*0.95);
}
V contain_runner(const Player& defender,const Player& attacker,V source,int release,int arrival,V goal) {
    release=std::clamp(release,0,22);
    V inward=(goal-source).unit();
    V run=(source-attacker.pos-attacker.vel*glide[release]).unit();
    double friction=1-0.10*glide[release];
    V velocity=attacker.vel*friction+run*(352*(1-friction));
    V course=(inward*0.87+velocity*(0.43/350.)).unit();
    int lead=std::clamp(arrival-release-1,0,10);
    V q;int horizon=1;
    for(int k=0;k<=lead;k++) {
        q=source+inward*390+course*std::min(230.*k,0.62*(goal-source).len());
        q.x=limit(q.x,350,W-350);q.y=limit(q.y,380,H-380);
        horizon=std::clamp(release+k,1,N);
        V center=defender.pos+defender.vel*glide[horizon];
        if((q-center).len()<=travel[horizon]+430) break;
    }
    if((q-defender.pos).len()<470)
        return accelerate((q-defender.pos)*0.14-defender.vel*0.88);
    horizon=std::clamp(horizon+1,3,23);
    return accelerate(q-defender.pos-defender.vel*glide[horizon]);
}
int preferredHome[2][2]={{9,9},{9,9}};
double homeTrust[2][2]={};
V away_home(int model,V ref) {
    double dist=W-ref.x;
    double depth=1000,yWeight=0;
    switch(model) {
        case 6: depth=450; break;
        case 7: depth=1000; break;
        case 8: depth=1800; break;
        case 9: depth=limit(0.15*dist+150,420,1950); break;
        case 10: depth=limit(0.29*dist,550,3500); break;
        case 11: depth=limit(0.47*dist,650,5300); break;
        case 12: depth=limit(0.68*dist,600,7600); break;
        case 14: depth=limit(0.52*dist+650,1500,7200); break;
        case 15: depth=limit(0.70*dist+2100,3000,9600); break;
        case 16: depth=limit(0.86*dist+1550,2500,10800); break;
        default: depth=1000;
    }
    if(model!=17) yWeight=model>=14?-0.38:depth/std::max(900.,dist);
    return {W-depth,limit(MID+(ref.y-MID)*yWeight,2100,5900)};
}
Kick vector_kick(V d,int power) {
    d=d.unit()*power;
    int x=std::lround(d.x),y=std::lround(d.y);
    if(x*x+y*y>800*800) {
        int len=int(std::sqrt(double(x*x+y*y)));
        x=x*800/len; y=y*800/len;
    }
    return {x,y};
}

double chance(double x) {
    x=limit(0.5+0.5*x,0,1);
    return x*x*(3-2*x);
}
V kick_run(int i,Kick k) {
    return accelerate(ball.pos()+V{double(k.x),double(k.y)}*4-p[i].pos-p[i].vel*3.6);
}
struct Body { int x,y,vx,vy; };
void shorten(int& x,int& y,int m);
void resolve_bodies(const Body moved[4],Body z[4]);
void push_ball(Ball& b,const Ball& before,const Body& body) {
    int dx=before.x-body.x,dy=before.y-body.y,d2=dx*dx+dy*dy;
    if(d2>=202500) return;
    if(!d2) { dy=1;d2=1; }
    int d=int(std::sqrt(double(d2))),pen=451-d;
    b.x+=pen*dx/d; b.y+=pen*dy/d;
    long long dot=(before.vx-body.vx)*dx+(before.vy-body.vy)*dy;
    if(dot<0) {
        b.vx-=int(3*dot*dx/(2*d2)); b.vy-=int(3*dot*dy/(2*d2));
    }
}
struct FirstFrame { int epoch; Body bodies[4]; };
FirstFrame frameCache[4][81][81];
void first_touch(Ball& b,int shooter,V ownA) {
    int ix=std::clamp(int(ownA.x),-40,40),iy=std::clamp(int(ownA.y),-40,40);
    FirstFrame& f=frameCache[shooter][ix+40][iy+40];
    if(f.epoch!=boardEpoch) {
        Body moved[4];
        for(int i=0;i<4;i++) {
            int ax=i==shooter?ix:int(lastAccel[i].x);
            int ay=i==shooter?iy:int(lastAccel[i].y);
            shorten(ax,ay,40);
            int vx=int(p[i].vel.x)+ax,vy=int(p[i].vel.y)+ay;
            moved[i]={int(p[i].pos.x)+vx,int(p[i].pos.y)+vy,vx,vy};
        }
        resolve_bodies(moved,f.bodies);
        f.epoch=boardEpoch;
    }
    Ball before=b;
    for(const Body& body:f.bodies) push_ball(b,before,body);
}
void outgoing_route(Route& path,Ball b,int shooter,V run) {
    path.end=N;path.goal=0;path.state[0]=b;
    for(int t=1;t<=N;t++) {
        b.x+=b.vx;b.y+=b.vy;
        if(t==1) first_touch(b,shooter,run);
        path.goal=walls(b);path.state[t]=b;
        if(path.goal) {path.end=t;break;}
    }
}
// Return the best first touch or a shot that goes all the way through.
double enemy_gap(int i,int t,V q,bool goal) {
    if(goal && q.x>W+149) return 5000;
    double radius=travel[t-1]+(goal || t<p[i].cd ? 446 : 500);
    return (q-anticipated[i][t]).len()-radius;
}
double handover(V q) {
    return -0.54+0.000038*q.x-0.10*chance((2800-q.x)/1800);
}
double time_cost(V q,int left) {
    if(!deadline) return 0;
    double dy=std::max(0.,std::abs(q.y-MID)-1000);
    double dx=W-q.x,sq=dx*dx+dy*dy;
    int steps=int(std::upper_bound(flightSquared.begin(),flightSquared.end(),sq)-flightSquared.begin());
    int slack=left-steps;
    if(slack>=5) return 0;
    if(slack<0) return (score<against?0.91:0.60)+0.018*std::min(8,-slack);
    return (score<against?0.076:0.052)*(5-slack);
}
double terminal_value() {return score<against?-0.79:0.055;}
double control_value(V q,int t,int receiver) {
    double forward=(q.x-6000)/6000;
    double behind=12000;
    for(int i=2;i<4;i++) {
        V d=anticipated[i][t]-q;
        double weighted=d.x+0.40*std::abs(d.y);
        behind=std::min(behind,weighted);
    }
    double breakaway=chance((-behind-350)/1650);
    double motion=limit((q.x-p[receiver].pos.x)/2200,-1.,1.);
    return 0.42+0.25*forward+0.13*breakaway+0.045*motion
           -0.035*std::abs(q.y-MID)/4000-time_cost(q,remaining-simulatedTime-t);
}
double exposed_transition(const Player& left,const Player& right,V next) {
    double rear=std::max(left.pos.x+3.5*left.vel.x,right.pos.x+3.5*right.vel.x);
    double advanced=limit((W-rear-1750)/4100.,0,1);
    double solo=limit((next.x-rear+150)/1900.,0,1);
    return std::max(advanced,0.82*solo);
}

struct Choice {
    Kick kick;
    double value=-1e20;
    V run{};
    int receiver=-1,delay=0;
    V receivingPoint{};
    int receivingTime=0;
};
double rate_finish(int shooter,Kick k,V a) {
    Ball s=ball;
    s.vx=k.x; s.vy=k.y;
    double margin=1e5,loss=-0.30;
    int horizon=deadline?std::min(36,remaining-simulatedTime):36;
    for(int n=1;n<=horizon;n++) {
        s.x+=s.vx; s.y+=s.vy;
        if(n==1) first_touch(s,shooter,a);
        int goal=walls(s);
        if(goal) {
            if(goal<0) break;
            double prob=chance((margin+110)/590);
            double gain=1.14;
            if(deadline && score<against) gain+=0.20*limit((23.-horizon)/17.,0,1);
            return prob*(gain-0.002*n)+(1-prob)*(loss+0.065);
        }
        V q=s.pos();
        if((p[2].cd>n)==(p[3].cd>n)) {
            double sq=std::min((q-anticipated[2][n]).sq(),(q-anticipated[3][n]).sq());
            double d=std::sqrt(sq)-travel[n-1]-(p[2].cd>n?360:500);
            if(d<margin) { margin=d; loss=handover(q); }
        } else {
            for(int i=2;i<4;i++) {
                double d=(q-anticipated[i][n]).len()-travel[n-1]-(p[i].cd>n?360:500);
                if(d<margin) {margin=d;loss=handover(q);}
            }
        }
        if(margin<-640) break;
        if(n==2 || n==3) {
            V c=reach[shooter^1][n].center;
            if((c-q).sq()<340*340) margin=std::min(margin,-180.0);
        }
    }
    return -2;
}
Choice shooting_options(int who) {
    Choice best;
    auto test=[&](Kick k,V a) {
        double s=rate_finish(who,k,a);
        if(s>best.value) best={k,s,a};
    };
    for(int power : {800,765,712,644}) for(int bank=-1;bank<=1;bank++) {
        double wall=bank<0?150:7850;
        for(int target=2470;target<=5540;target+=102) {
            double y=bank ? wall+(wall-target)/0.8 : target;
            Kick k=vector_kick({W+180.-ball.x,y-ball.y},power);
            test(k,kick_run(who,k));
        }
    }
    for(int a=0;a<360;a+=3) {
        Kick k=polar[800][a];
        test(k,kick_run(who,k));
    }
    if(best.value>-0.5) {
        double angle=std::atan2(best.kick.y,best.kick.x);
        double speed=std::sqrt(double(best.kick.x*best.kick.x+best.kick.y*best.kick.y));
        for(int j=-5;j<=5;j++) {
            double theta=angle+j*0.0055;
            V dir{std::cos(theta),std::sin(theta)};
            for(int delta : {-26,0,26}) {
                Kick k=vector_kick(dir,int(limit(speed+delta,90,800)));
                test(k,kick_run(who,k));
            }
        }
    }
    return best;
}
struct Offer {
    Kick k{};
    double base=-2, pass=-2, shot=-2, safe=0;
    V point;
    int at=0,receiver=-1;
};
// An opponent still needs to reach the clearance and then get back to our
// goal. In the closing seconds this can be worth the entire game.
Choice run_out_clock(int who) {
    Choice best;
    if(score<=against || remaining>36) return best;
    for(int i=2;i<4;i++) if(!p[i].cd && (p[i].pos-ball.pos()).sq()<=250000) return best;
    for(int speed : {800,625,410}) for(int ang=0;ang<360;ang+=5) {
        Kick k=polar[speed][ang];
        V a=kick_run(who,k);
        Ball s{ball.x,ball.y,k.x,k.y};
        double firstDanger=remaining+25,after=0;
        bool ownGoal=false;
        for(int n=1;n<=remaining;n++) {
            s.x+=s.vx; s.y+=s.vy;
            if(n==1) first_touch(s,who,a);
            int goal=walls(s);
            if(goal) {
                if(goal<0) ownGoal=true;
                break;
            }
            V q=s.pos();
            for(int i=2;i<4;i++) if(gap(i,n,q)<160) {
                double bound=n+std::max(0.,(q.x-500)/900.);
                firstDanger=std::min(firstDanger,bound);
            }
            after+=q.x/(12000.*remaining);
        }
        if(!ownGoal && firstDanger>=remaining+2.2) {
            double v=1.5+0.008*std::min(15.,firstDanger-remaining)+0.04*after;
            if(v>best.value) best={k,v,a};
        }
    }
    return best;
}
double kick_value(Kick k,int shooter,Offer& offer) {
    Ball b=ball;
    b.vx=k.x; b.vy=k.y;
    const V firstA=kick_run(shooter,k);
    double worst=1e6,best=-2,loss=-0.45;
    bool reached=false;
    int horizon=deadline?std::min(42,remaining-simulatedTime):42;
    for(int t=1;t<=horizon;t++) {
        b.x+=b.vx; b.y+=b.vy;
        if(t==1) first_touch(b,shooter,firstA);
        int goal=walls(b);
        V q=b.pos();
        double en;
        if((p[2].cd<=t && p[3].cd<=t) && !goal) {
            double d=std::min((q-anticipated[2][t]).sq(),(q-anticipated[3][t]).sq());
            en=std::sqrt(d)-travel[t-1]-500;
        } else en=std::min(enemy_gap(2,t,q,goal!=0),enemy_gap(3,t,q,goal!=0));
        worst=std::min(worst,en);
        if(en<0 && !reached) { loss=handover(q); reached=true; }
        if(goal) {
            if(goal<0) return std::max(best,-1.2);
            double prob=chance((worst+100)/640);
            double shot=prob*(1.13-0.002*t)+(1-prob)*(loss+0.08);
            offer.shot=shot;
            return std::max(best,shot);
        }
        for(int i=0;i<2;i++) {
            if(t<(i==shooter ? 6:p[i].cd)) continue;
            V center=i==shooter ? p[i].pos+(p[i].vel+firstA)*glide[t] : reach[i][t].center;
            if(i==shooter) { center.x=limit(center.x,300,W-300); center.y=limit(center.y,300,H-300); }
            double radius=travel[t-(i==shooter)]+480;
            if((q-center).sq()>radius*radius) continue;
            double prob=chance((worst+120)/650);
            double v=prob*control_value(q,t,i)+(1-prob)*handover(q)-0.003*t;
            v+=protect*(0.15*(prob-0.8)+0.0025*std::min(t,25)+0.045*chance((worst-500)/900));
            v+=urgency*(0.000018*(q.x-ball.x)-0.002*t);
            if(v>offer.pass) {
                offer.pass=v; offer.safe=prob;
                offer.point=q; offer.at=t; offer.receiver=i;
            }
            best=std::max(best,v);
        }
        if(reached) best=std::max(best,loss-0.02);
        if(deadline && t==horizon && !reached) best=std::max(best,terminal_value());
        if((worst<-950 && reached) || (worst<-580 && best>0.22)) {
            break;
        }
    }
    return best;
}

soccer::Game snapshot() {
    soccer::Game g;
    g.t=simulatedTime;
    g.cfg.stall=0;
    g.bx=ball.x; g.by=ball.y; g.bvx=ball.vx; g.bvy=ball.vy;
    for(int i=0;i<4;i++) {
        g.px[i]=int(p[i].pos.x); g.py[i]=int(p[i].pos.y);
        g.pvx[i]=int(p[i].vel.x); g.pvy[i]=int(p[i].vel.y); g.cd[i]=p[i].cd;
    }
    return g;
}
Player read_player(const soccer::Game& g,int i) {
    return {{double(g.px[i]),double(g.py[i])},{double(g.pvx[i]),double(g.pvy[i])},int(g.cd[i])};
}
template<int a,int b> void player_corner(Body& z,int c) {
    int pen=424-(a*z.x+b*z.y-c);
    if(pen<=0) return;
    z.x+=a*((pen+1)/2); z.y+=b*((pen+1)/2);
    int dot=a*z.vx+b*z.vy;
    if(dot<0) { z.vx-=dot*a/2; z.vy-=dot*b/2; }
}
void player_walls(Body& z) {
    if(z.x<300) { z.x=300; z.vx=std::max(0,z.vx); }
    if(z.x>W-300) { z.x=W-300; z.vx=std::min(0,z.vx); }
    if(z.y<300) { z.y=300; z.vy=std::max(0,z.vy); }
    if(z.y>H-300) { z.y=H-300; z.vy=std::min(0,z.vy); }
    if(z.x<1425 || z.x>W-1425) {
        player_corner<1,1>(z,1000); player_corner<-1,1>(z,1000-W);
        player_corner<1,-1>(z,1000-H); player_corner<-1,-1>(z,1000-W-H);
    }
}
void shorten(int& x,int& y,int m) {
    int s=x*x+y*y;
    if(s>m*m) { int d=int(std::sqrt(double(s))); x=x*m/d; y=y*m/d; }
}
void resolve_bodies(const Body moved[4],Body z[4]) {
    std::copy(moved,moved+4,z);
    for(int i=0;i<4;i++) for(int j=i+1;j<4;j++) {
        const Body& a=moved[i]; const Body& o=moved[j];
        int dx=o.x-a.x,dy=o.y-a.y,d2=dx*dx+dy*dy;
        if(d2>=360000) continue;
        int pen=601;
        if(!d2) {
            dx=a.vx-o.vx;dy=a.vy-o.vy;
            if(!dx && !dy) { if(i/2!=j/2) dx=1; else dy=1; }
            d2=dx*dx+dy*dy;
        } else pen-=int(std::sqrt(double(d2)));
        int d=int(std::sqrt(double(d2)));
        int sx=pen*dx/(2*d),sy=pen*dy/(2*d);
        z[i].x-=sx;z[i].y-=sy;z[j].x+=sx;z[j].y+=sy;
        long long dot=(o.vx-a.vx)*dx+(o.vy-a.vy)*dy;
        if(dot<0) {
            int jx=int(3*dot*dx/(4*d2)),jy=int(3*dot*dy/(4*d2));
            z[i].vx+=jx;z[i].vy+=jy;z[j].vx-=jx;z[j].vy-=jy;
        }
    }
    for(int i=0;i<4;i++) player_walls(z[i]);
}
// Forecast frames use the fixed competition dimensions. A goal ends the
// branch immediately, so kickoff bookkeeping is outside this inner loop.
int forecast_step(soccer::Game& g,const soccer::Action act[4]) {
    ++rolloutFrames;
    Body moved[4],z[4];
    Ball b{int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
    bool kicks=false;
    int kx=0,ky=0;
    for(int i=0;i<4;i++) {
        int x=int(g.px[i]),y=int(g.py[i]),vx=int(g.pvx[i]),vy=int(g.pvy[i]);
        int ax=int(act[i].ax),ay=int(act[i].ay),sx=int(act[i].kx),sy=int(act[i].ky);
        if(i>=2) {ax=-ax;sx=-sx;}
        int dx=b.x-x,dy=b.y-y;
        if((sx || sy) && !g.cd[i] && dx*dx+dy*dy<=250000) {
            shorten(sx,sy,800); kx+=sx;ky+=sy;kicks=true;g.cd[i]=5;
        } else if(g.cd[i]) --g.cd[i];
        shorten(ax,ay,40);
        vx+=ax;vy+=ay;
        moved[i]={x+vx,y+vy,vx,vy};
    }
    if(kicks) {shorten(kx,ky,800);b.vx=kx;b.vy=ky;}
    b.x+=b.vx;b.y+=b.vy;
    resolve_bodies(moved,z);
    Ball before=b;
    for(int i=0;i<4;i++) {
        const Body& body=z[i];
        push_ball(b,before,body);
        g.px[i]=body.x;g.py[i]=body.y;
        g.pvx[i]=body.vx*9/10;g.pvy[i]=body.vy*9/10;
    }
    int goal=walls(b);
    g.bx=b.x;g.by=b.y;g.bvx=b.vx;g.bvy=b.vy;
    ++g.t;
    return goal==0 ? -1 : goal==1 ? 0:1;
}
// Estimate the best finish available at a possible second touch.
double finish_value(const soccer::Game& g,int who) {
    V origin{double(g.bx),double(g.by)};
    V center[2][31];
    Player shooter=read_player(g,who);
    V nearShooter[3]={{},shooter.pos+shooter.vel*glide[1],shooter.pos+shooter.vel*glide[2]};
    int earliest=1+int((W-std::max(1450.,origin.x))/802.);
    double upper=1.09-0.002*std::max(1,earliest);
    for(int j=0;j<2;j++) {
        Player op=read_player(g,j+2);
        for(int n=1;n<=30;n++) {
            V c=op.pos+op.vel*glide[n];
            center[j][n]={limit(c.x,300,W-300),limit(c.y,300,H-300)};
        }
    }
    double best=-1;
    int horizon=deadline?std::min(30,remaining-int(g.t)):30;
    auto try_shot=[&](Kick k) {
        if(best>=upper) return;
        Ball s{int(g.bx),int(g.by),k.x,k.y};
        double margin=2e4;
        for(int n=1;n<=horizon;n++) {
            int goal=advance(s);
            if(goal) {
                if(goal>0) best=std::max(best,chance((margin+90)/650)*(1.09-0.002*n));
                break;
            }
            V q=s.pos();
            if(n<=2) {
                if((q-nearShooter[n]).sq()<414*414) return;
            }
            double dist=std::min((q-center[0][n]).sq(),(q-center[1][n]).sq());
            margin=std::min(margin,std::sqrt(dist)-travel[n-1]-495);
            if(margin<-720) break;
        }
    };
    for(int bank=-1;bank<=1;bank++) {
        double w=bank<0?150:7850;
        for(int y=2630;y<5400;y+=230) {
            double aim=bank ? w+(w-y)/0.8 : y;
            try_shot(vector_kick({W-origin.x,aim-origin.y},800));
        }
    }
    for(int a=0;a<360;a+=10) try_shot(polar[800][a]);
    return best;
}

// Both teams give chase until the first new kick opportunity. A free ball
// uses integer physics, including body deflections and the five dead ticks.
struct Recovery {
    soccer::Game game;
    std::array<V,4> accel{};
    int owner=-1,at=0;
    double finish=-2;
};
void install(const soccer::Game& g,const std::array<V,4>& accelerations) {
    simulatedTime=int(g.t);
    for(int i=0;i<4;i++) { p[i]=read_player(g,i); lastAccel[i]=accelerations[i]; }
    ball={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
    rebuild_reach();
}
double continuation(const Offer& off,int shooter,const soccer::Game& initial,Recovery* recovery=nullptr,
                    bool alternate=false) {
    soccer::Game g=initial;
    const int horizon=std::min(30,off.at+7);
    Ball trace[64];
    int traceGoal[64],traceTail=-1;
    for(int step=0;step<=horizon;step++) {
        Player pl[4];
        for(int i=0;i<4;i++) pl[i]=read_player(g,i);
        V here{double(g.bx),double(g.by)};
        if(step>0) {
            if(deadline && g.t>=remaining) return terminal_value();
            int owner=-1;
            bool enemy=false;
            for(int i=0;i<4;i++) if(pl[i].cd==0 && (pl[i].pos-here).sq()<=250000) {
                if(i<2) owner=i; else enemy=true;
            }
            if(owner>=0) {
                if(recovery && !enemy) {
                    recovery->game=g; recovery->owner=owner; recovery->at=step;
                }
                double shot=finish_value(g,owner);
                if(recovery && !enemy) recovery->finish=shot;
                double positional=0.41+(here.x-6000)*0.000042-time_cost(here,remaining-int(g.t));
                double after=std::max(positional,0.10+0.85*shot);
                double prob=0.32+0.68*off.safe;
                if(enemy) prob*=0.50;
                return prob*after+(1-prob)*handover(here)-step*0.003;
            }
            if(enemy) return 0.35*off.base+0.65*handover(here);
        }
        soccer::Action act[4];
        if(step==0) {
            for(int i=0;i<4;i++) {
                V a=lastAccel[i];
                if(i==shooter) a=kick_run(i,off.k);
                else if(i==off.receiver) a=run_to(i,off.point,off.at);
                else if(alternate && i>=2) {
                    V q=p[i].pos.x>p[i^1].pos.x ? V{W-900.,MID}:here;
                    a=accelerate(a*0.45+settle(i,q)*0.55);
                }
                act[i].ax=int(i<2?a.x:-a.x); act[i].ay=int(a.y);
            }
            act[shooter].kx=off.k.x; act[shooter].ky=off.k.y;
        } else {
            Ball b{int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
            if(traceTail<step || trace[step].x!=b.x || trace[step].y!=b.y ||
               trace[step].vx!=b.vx || trace[step].vy!=b.vy) {
                trace[step]=b;traceTail=step;
            }
            int times[4]={35,35,35,35};
            V targets[4]={here,here,here,here};
            for(int n=1;n<=33;n++) {
                int k=step+n;
                if(k>traceTail) {
                    trace[k]=trace[k-1];
                    traceGoal[k]=advance(trace[k]);
                    traceTail=k;
                }
                V q=trace[k].pos();
                for(int i=0;i<4;i++) if(times[i]==35 && n>=pl[i].cd) {
                    V c=pl[i].pos+pl[i].vel*glide[n];
                    c.x=limit(c.x,300,W-300); c.y=limit(c.y,300,H-300);
                    targets[i]=q;
                    double r=travel[n]+490;
                    if((q-c).sq()<=r*r) times[i]=n;
                }
                if(traceGoal[k] || (times[0]<35 && times[1]<35 && times[2]<35 && times[3]<35)) break;
            }
            int ours=times[0]<=times[1]?0:1;
            int theirs=times[2]<=times[3]?2:3;
            V guard[2];
            for(int team=0;team<2;team++) {
                int candidate=team?theirs:ours, rival=team?ours:theirs;
                V src=targets[rival];
                double dist=team?W-src.x:src.x;
                double depth=limit(0.20*dist+200,430,2700);
                guard[team]={team?W-depth:depth,
                             limit(MID+(src.y-MID)*depth/std::max(950.,dist),2830,5170)};
                V home=guard[team];
                int deep=(pl[2*team].pos+pl[2*team].vel*4-home).len()<
                         (pl[2*team+1].pos+pl[2*team+1].vel*4-home).len()?2*team:2*team+1;
                if((!alternate || team==0) && candidate==deep && times[rival]<=times[candidate]+2 &&
                   (pl[deep^1].pos+pl[deep^1].vel*4-home).len()>1200 &&
                   (targets[deep]-home).len()>1000) {
                    if(team) theirs^=1; else ours^=1;
                }
            }
            for(int i=0;i<4;i++) {
                V a;
                int team=i/2,our=team?theirs:ours,other=team?ours:theirs;
                V theirPoint=targets[other],ownPoint=targets[our];
                if(i==ours || i==theirs) {
                    if((!alternate || team==0) && times[other]+1<times[i]) {
                        V goal{team?double(W):0.,MID};
                        if(team==0) a=contain_runner(pl[i],pl[other],theirPoint,times[other],times[i],goal);
                        else {
                            V q=theirPoint+(goal-theirPoint).unit()*440;
                            int n=std::clamp(times[other]+2,4,18);
                            a=accelerate(q-pl[i].pos-pl[i].vel*glide[n]);
                        }
                    } else a=accelerate(targets[i]-pl[i].pos-pl[i].vel*glide[times[i]]);
                } else {
                    V home=guard[team];
                    double advantage=times[other]-times[our];
                    if(team==0) {
                        double w=limit((advantage+1.)/7,0,1);
                        w*=1-0.35*exposed_transition(pl[2],pl[3],ownPoint);
                        V outlet{limit(2100+0.70*ownPoint.x,3000,9600),
                                 limit(MID-0.38*(ownPoint.y-MID),2500,5500)};
                        home=home*(1-w)+outlet*w;
                    } else {
                        int context=times[other]+1<times[our];
                        V ref=context?theirPoint:ownPoint;
                        V fitted=away_home(preferredHome[i-2][context],ref);
                        V normal=away_home(9,theirPoint);
                        double w=homeTrust[i-2][context];
                        home=normal*(1-w)+fitted*w;
                        if(alternate) {
                            double dist=W-theirPoint.x;
                            double depth=limit(0.10*dist+165,360,1350);
                            home={W-depth,MID+(theirPoint.y-MID)*depth/std::max(900.,dist)};
                        }
                    }
                    a=accelerate((home-pl[i].pos)*0.14-pl[i].vel*0.95);
                }
                act[i].ax=int(i<2?a.x:-a.x); act[i].ay=int(a.y);
            }
        }
        if(recovery) for(int i=0;i<4;i++)
            recovery->accel[i]={double(i<2?act[i].ax:-act[i].ax),double(act[i].ay)};
        int goal=forecast_step(g,act);
        if(goal>=0) return goal==0 ? 1.06-step*0.002 : -1.05;
    }
    return off.base-0.10;
}

// At the second touch there may be no shot yet. Try several different outlets
// and allow a third player-ball contact to supply the finish.
double following_play(const Recovery& rec) {
    int owner=rec.owner;
    Offer options[144];
    int count=0;
    double best=rec.finish*1.06-0.06;
    if(best>0.98) return best;
    auto sample=[&](Kick k) {
        Offer& off=options[count++];
        off.k=k; off.base=kick_value(k,owner,off);
        best=std::max(best,off.shot);
    };
    int stride=rolloutFrames>480?24:16;
    for(int power : {185,315,458,625,800}) for(int a=0;a<360;a+=stride)
        sample(polar[power][a]);
    Player mate=p[owner^1];
    for(int n : {5,11,18}) {
        V d=mate.pos+mate.vel*glide[n]-ball.pos();
        sample(vector_kick(d,int(limit(d.len()/(0.93*n),100,800))));
    }
    std::sort(options,options+count,[](const Offer& a,const Offer& b){return a.base>b.base;});
    V tested[3];
    int ntest=0;
    int limitTests=rolloutFrames>640?0:rolloutFrames>460?1:3;
    for(int j=0;j<count && ntest<limitTests;j++) {
        const Offer& off=options[j];
        if(off.receiver<0 || off.safe<0.34) continue;
        bool similar=false;
        for(int u=0;u<ntest;u++) if((tested[u]-off.point).sq()<950*950) similar=true;
        if(similar) continue;
        tested[ntest++]=off.point;
        best=std::max(best,0.28*off.base+0.72*continuation(off,owner,rec.game));
    }
    return std::max(best,0.77*options[0].base-0.04);
}

// Taking a touch without kicking leaves the foot available on the next frame.
// Search short carries, including the first-step acceleration that creates them.
void consider_carries(int who,const soccer::Game& initial,Choice& pick) {
    if(pick.value>1.015) return;
    for(int i=2;i<4;i++) if(!p[i].cd && (p[i].pos-ball.pos()).sq()<=250000) return;
    V bestRun;
    double best=pick.value;
    struct Carry { Recovery next; double rank=-2,safe=0; V move; };
    Carry cases[12];
    for(int mode=0;mode<12;mode++) {
        static constexpr int angles[]={0,28,55,90,140,180,220,270,305,332};
        soccer::Game g=initial;
        V first;
        double nearest=1e6;
        for(int n=1;n<=7;n++) {
            if(deadline && g.t>=remaining) break;
            V q{double(g.bx),double(g.by)},bv{double(g.bvx),double(g.bvy)};
            Player carrier=read_player(g,who);
            V drive;
            if(mode<10) drive=fullRun[angles[mode]];
            else if(mode==10) drive=accelerate(q+bv*2.7-carrier.pos-carrier.vel*2.7);
            else drive=accelerate(carrier.vel*(-0.8));
            if(n==1) first=drive;
            soccer::Action act[4];
            act[who].ax=int(drive.x); act[who].ay=int(drive.y);
            int front=2;
            double close=1e20;
            for(int i=2;i<4;i++) {
                Player z=read_player(g,i);
                double dist=(z.pos+z.vel*4.0-q-bv*3.0).len();
                if(dist<close) { close=dist; front=i; }
            }
            for(int i=0;i<4;i++) if(i!=who) {
                Player z=read_player(g,i);
                V a;
                if(n==1) a=lastAccel[i];
                else if(i==front) a=accelerate(q+bv*3.5-z.pos-z.vel*3.8);
                else {
                    double dist=i<2?q.x:W-q.x;
                    double x=limit(150+0.16*dist,420,1900);
                    V home{i<2?x:W-x, MID+(q.y-MID)*x/std::max(950.,dist)};
                    a=accelerate((home-z.pos)*0.14-z.vel*0.95);
                }
                act[i].ax=int(i<2?a.x:-a.x); act[i].ay=int(a.y);
            }
            int goal=forecast_step(g,act);
            if(goal>=0) {
                if(goal==0 && nearest>100 && 1.08-n*0.005>best) {
                    best=1.08-n*0.005; bestRun=first;
                }
                break;
            }
            q={double(g.bx),double(g.by)};
            bool challenged=false;
            for(int i=2;i<4;i++) {
                Player z=read_player(g,i);
                if(!z.cd && (z.pos-q).sq()<=250000) challenged=true;
                nearest=std::min(nearest,enemy_gap(i,n,q,false));
            }
            if(challenged || nearest<-400) break;
            carrier=read_player(g,who);
            if((q-carrier.pos).sq()>250000) continue;
            double s=finish_value(g,who);
            double field=0.40+(q.x-6000)*0.000042-time_cost(q,remaining-int(g.t));
            double safety=chance((nearest+150)/510);
            double future=std::max(field,0.97*s-0.035);
            double v=safety*future+(1-safety)*handover(q)-0.012*n-0.042;
            if(v>best) {best=v; bestRun=first;}
            double potential=v+0.055*limit((q.x-ball.x)/850.,-1,1);
            if(safety>0.70 && potential>cases[mode].rank) {
                auto& c=cases[mode];
                c.rank=potential;c.safe=safety;c.move=first;
                c.next.game=g;c.next.owner=who;c.next.at=n;
                c.next.finish=s;
                for(int i=0;i<4;i++) c.next.accel[i]={double(i<2?act[i].ax:-act[i].ax),double(act[i].ay)};
            }
        }
    }
    std::sort(cases,cases+12,[](const Carry& a,const Carry& b){return a.rank>b.rank;});
    std::array<V,4> original;
    std::copy(lastAccel,lastAccel+4,original.begin());
    bool opening=kickoff;
    V checked[3];int used=0;
    for(const Carry& c:cases) {
        if(used==3 || c.next.owner<0 || rolloutFrames>630) break;
        V at{double(c.next.game.bx),double(c.next.game.by)};
        bool duplicate=false;
        for(int j=0;j<used;j++) if((checked[j]-at).sq()<150*150) duplicate=true;
        if(duplicate) continue;
        checked[used++]=at; kickoff=false; install(c.next.game,c.next.accel);
        double after=following_play(c.next);
        double v=c.safe*(0.028+0.98*after)+(1-c.safe)*handover(at)-0.010*c.next.at-0.028;
        if(v>best) {best=v;bestRun=c.move;}
    }
    if(used) {kickoff=opening; install(initial,original);}
    if(best>pick.value) pick={{0,0},best,bestRun};
}
Choice select_kick(int shooter) {
    rolloutFrames=0;
    Choice flowing;
    if(ball.vx!=0 || ball.vy!=0) {
        Route flight; flight.predict(ball);
        if(flight.goal>0 && flight.end<=remaining) {
            for(int angle=0;angle<360;angle+=45) {
                V a=fullRun[angle];
                double value=rate_finish(shooter,{ball.vx,ball.vy},a)+0.004;
                if(value>flowing.value) flowing={{0,0},value,a};
            }
            if(flowing.value>1.085) return flowing;
        }
    }
    Choice clearance=run_out_clock(shooter);
    if(clearance.value>1.4) return clearance;
    Choice direct=shooting_options(shooter);
    if(direct.value>1.073) return direct;
    Choice pick;
    Offer offers[850];
    int size=0;
    auto test=[&](Kick k) {
        Offer& off=offers[size++];
        off.k=k;
        double v=kick_value(k,shooter,off);
        off.base=v;
        if(v>pick.value) pick={k,v,kick_run(shooter,k)};
    };
    for(int y=2620;y<=5380;y+=62) test(vector_kick({double(W-ball.x),double(y-ball.y)},800));
    for(int a=0;a<360;a+=2) test(polar[800][a]);
    for(int speed : {665,535,435,350,275,205,135,65}) for(int a=0;a<360;a+=8) test(polar[speed][a]);
    for(int r=0;r<2;r++) {
        V goal=(V{W,MID}-p[r].pos).unit(),across{-goal.y,goal.x};
        V near=p[(p[r].pos-p[2].pos).sq()<(p[r].pos-p[3].pos).sq()?2:3].pos;
        V away=(p[r].pos-near).unit();
        V directions[]={goal,(goal+across*0.85).unit(),(goal-across*0.85).unit(),
                        p[r].vel.unit(),(goal+away*1.2).unit()};
        for(int n : {6,9,13,18,24}) {
            double glideBall=(1-std::pow(0.97,n))/0.03;
            for(V dir:directions) {
                V q=p[r].pos+p[r].vel*glide[n]+dir*(0.81*travel[n]+330);
                q.x=limit(q.x,250,11750);q.y=limit(q.y,250,7750);
                for(int bank=0;bank<=int(n>=13);bank++) {
                    double wall=ball.y+q.y<H?150:7850;
                    double y=bank ? wall+(wall-q.y)/0.8 : q.y;
                    V delta{q.x-ball.x,y-ball.y};
                    if(delta.len()>glideBall*855) continue;
                    V v=delta*(1./glideBall)+delta.unit()*(0.31*n);
                    test(capped(int(std::round(v.x)),int(std::round(v.y))));
                }
            }
        }
    }
    if(pick.value>1.065) return direct.value>pick.value ? direct : pick;
    std::sort(offers,offers+size,[](const Offer& a,const Offer& b){return a.base>b.base;});
    int used=0;
    constexpr int WIDTH=15;
    Offer plans[WIDTH];
    Recovery leaves[WIDTH];
    double ratings[WIDTH];
    soccer::Game initial=snapshot();
    pick=direct;
    for(int j=0;j<size;j++) {
        const Offer& off=offers[j];
        if(off.shot>pick.value) pick={off.k,off.shot,kick_run(shooter,off.k)};
        if(off.receiver<0 || off.safe<0.32 || used>=WIDTH) continue;
        bool similar=false;
        for(int u=0;u<used;u++) {
            if(plans[u].receiver==off.receiver && (plans[u].point-off.point).sq()<740*740 &&
               std::abs(plans[u].at-off.at)<6) { similar=true; break; }
        }
        if(similar) continue;
        plans[used]=off;
        ratings[used]=0.22*off.base+0.78*continuation(off,shooter,initial,&leaves[used]);
        ++used;
    }
    std::array<V,4> original;
    std::copy(lastAccel,lastAccel+4,original.begin());
    bool wasKickoff=kickoff;
    int order[WIDTH];
    for(int j=0;j<used;j++) order[j]=j;
    std::sort(order,order+used,[&](int a,int b){return ratings[a]>ratings[b];});
    for(int rank=0;rank<std::min(3,used) && rolloutFrames<340;rank++) {
        int j=order[rank];
        if(leaves[j].owner<0 || ratings[j]>0.99) continue;
        V v{double(plans[j].k.x),double(plans[j].k.y)},dir=v.unit(),perp{-dir.y,dir.x};
        for(V shift : {dir*27,dir*(-27),perp*22,perp*(-22)}) {
            V trial=v+shift;
            Offer off; off.k=capped(int(std::round(trial.x)),int(std::round(trial.y)));
            off.base=kick_value(off.k,shooter,off);
            if(off.receiver<0 || off.safe<0.32 || off.base+0.17<plans[j].base) continue;
            Recovery refined;
            double rating=0.22*off.base+0.78*continuation(off,shooter,initial,&refined);
            if(rating>ratings[j]+0.004) {
                plans[j]=off; leaves[j]=refined; ratings[j]=rating;
            }
        }
    }
    std::sort(order,order+used,[&](int a,int b){return ratings[a]>ratings[b];});
    Recovery alternative[WIDTH];
    double altRating[WIDTH]{},robust[WIDTH]{};
    int shortlist=std::min(used,7);
    for(int rank=0;rank<shortlist;rank++) {
        int j=order[rank];
        const Offer& off=plans[j];
        altRating[j]=0.22*off.base+0.78*continuation(off,shooter,initial,&alternative[j],true);
        robust[j]=0.66*ratings[j]+0.34*altRating[j]-0.08*std::abs(ratings[j]-altRating[j]);
    }
    std::sort(order,order+shortlist,[&](int a,int b){return robust[a]>robust[b];});
    for(int rank=0;rank<std::min(shortlist,5);rank++) {
        int j=order[rank];
        const Offer& off=plans[j];
        const Recovery& rec=leaves[j];
        auto evaluate=[&](const Recovery& state,double v) {
            if(state.owner<0) return v;
            kickoff=false; install(state.game,state.accel);
            double after=following_play(state);
            double prob=0.32+0.68*off.safe;
            double longer=prob*(0.055+0.91*after)+(1-prob)*handover(ball.pos())-0.0035*state.at;
            v=0.34*v+0.66*longer;
            double retain=0.32+0.32*off.safe+0.006*std::min(state.at,25)+0.000006*ball.x;
            if(ball.x<2300) retain-=0.13;
            return (1-0.60*protect)*v+0.60*protect*retain;
        };
        double primary=evaluate(rec,ratings[j]);
        const auto& other=alternative[j];
        double alt=altRating[j];
        if(other.owner>=0 && rank<3) alt=evaluate(other,alt);
        else if(rec.owner>=0 && other.owner==rec.owner)
            alt+=0.70*(primary-ratings[j]);
        double v=0.68*primary+0.32*alt-0.065*std::abs(primary-alt);
        if(v>pick.value) {
            int receiver=rec.owner>=0?rec.owner:off.receiver;
            int at=rec.owner>=0?rec.at:off.at;
            pick={off.k,v,{},receiver,at};
            if(receiver==(shooter^1) && off.receiver==receiver) {
                pick.receivingPoint=off.point;pick.receivingTime=off.at;
            }
        }
    }
    kickoff=wasKickoff; install(initial,original);
    pick.run=kick_run(shooter,pick.kick);
    if(pick.value<-1) pick={offers[0].k,offers[0].base,kick_run(shooter,offers[0].k)};
    consider_carries(shooter,initial,pick);
    return flowing.value>pick.value?flowing:pick;
}

Kick capped(int x,int y) {
    int d=int(std::sqrt(double(x*x+y*y)));
    if(d>800) { x=x*800/d; y=y*800/d; }
    return {x,y};
}

} // namespace pass_search
