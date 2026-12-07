#pragma once
namespace fly_move {
struct FreeBall {
    int until=-1,front=-1;double rx=0,ry=0;
    bool adjust(const Frame& f,const Race& race,Plan& p,int style) {
        if(f.t==0 || (f.bx==6000 && !f.bvx && !f.bvy))until=-1;
        if(f.my>f.opp) return false;
        auto& me=f.p[0];auto& mate=f.p[1];
        const double es=std::min(std::hypot(f.p[2].x-f.bx,f.p[2].y-f.by),std::hypot(f.p[3].x-f.bx,f.p[3].y-f.by));
        const double speed=std::hypot(f.bvx,f.bvy);
        const double limit=style%3==0?65:style%3==1?145:265;
        bool free=es>1900 && speed<limit && f.bx<9400;
        if(style>=6 && f.my==f.opp && f.left>90)free=false;
        if(!free) {
            if(f.t<=until && f.idx==front && race.goal==0 && race.enemy_t>3) {
                int t=race.t[f.idx];auto q=race.point(t);
                target(me,p,q.x,q.y,t);return true;
            }
            return false;
        }
        int next=std::min(12,std::max(2,race.friend_t));
        auto spot=race.point(next);
        double bx=spot.x,by=spot.y;
        double d0=std::hypot(me.x-bx,me.y-by),d1=std::hypot(mate.x-bx,mate.y-by);
        if(until<f.t || front<0) {
            int passer=d0+.001*f.idx<d1+.001*(f.idx^1)?f.idx:(f.idx^1);
            front=passer^1;
            const auto& receiver=f.p[front^f.idx];
            double best=-1e20;
            // Allow a feeder and receiver time to align. Space beyond a defender
            // has little value if the slowest pass spends the whole trip exposed.
            for(double x:{6900.,8000.,9200.,10300.})for(double y:{1300.,2500.,4000.,5500.,6700.}) {
                double opp=20000, lane=20000;
                double vx=x-bx,vy=y-by,dd=vx*vx+vy*vy;
                for(int j:{2,3}) {
                    const auto& o=f.p[j];
                    double a=std::clamp(((o.x-bx)*vx+(o.y-by)*vy)/std::max(1.,dd),.15,1.);
                    lane=std::min(lane,std::hypot(o.x-bx-vx*a,o.y-by-vy*a));
                    opp=std::min(opp,std::hypot(o.x-x,o.y-y));
                }
                double score=.68*x+.68*std::min(lane,2500.)+.41*std::min(opp,2400.)
                           -.24*std::abs(y-4000)-.16*std::hypot(receiver.x-x,receiver.y-y);
                if(style%6>=3)score+=.24*x-.15*std::abs(by-y);
                if(score>best) {best=score;rx=x;ry=y;}
            }
        }
        until=f.t+12;
        if(f.idx==front) {p.tx=rx;p.ty=ry;return true;}
        if(style%6<3 && std::hypot(mate.x-rx,mate.y-ry)>1100 && es>3100) {
            double nx=rx-bx,ny=ry-by,n=std::max(1.,std::hypot(nx,ny));
            p.tx=bx-845*nx/n;p.ty=by-845*ny/n;
        } else target(me,p,bx,by,next);
        return true;
    }
};
}
