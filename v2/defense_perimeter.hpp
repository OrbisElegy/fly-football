#pragma once
// Original two-player possession play. The targets are executed by the FlyWire motor circuit.
struct DefensePerimeter {
    int last_tap=0,post_pass=-100;
    bool pinned=false;
    static bool immediate_goal(const Frame& f) {
        // Players have radius 300 and stop at x=11700. A ball endpoint beyond
        // x=12150 therefore clears every body before the referee checks the goal.
        if(f.bx<11461. || f.bx>12000.)return false;
        auto ready=[&](int j){const auto& b=f.p[j];return !b.cd && std::hypot(b.x-f.bx,b.y-f.by)<=500.;};
        if((!ready(0) && !ready(1)) || ready(2) || ready(3))return false;
        double v=std::min(f.by,8000.-f.by),dy=std::max(0.,3020.-v);
        if(dy>=795.)return false;
        int ky=std::lround(dy),kx=int(std::floor(std::sqrt(799.*799.-ky*ky)));
        return f.bx+kx>12152.;
    }
    bool adjust(const Frame& f,Plan& p,bool advance,bool shoot_now) {
        if(f.t==0)post_pass=-100;
        if(f.bx<850.){pinned=false;return false;}
        const auto reach=field::reach_table(f);
        field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
        int eta[4];
        for(int j=0;j<4;++j)eta[j]=field::arrival(path,reach[j],f.p[j].cd);
        const int us=std::min(eta[0],eta[1]),them=std::min(eta[2],eta[3]);
        auto dist=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        const auto& me=f.p[0];const auto& mate=f.p[1];
        bool top=f.by<4000.;double s=top?1.:-1.,wall=top?150.:7850.;
        double v=top?f.by:8000.-f.by,h=std::abs(f.by-wall),speed=std::hypot(f.bvx,f.bvy);
        double gap[3]={v-150.,(11000.-f.bx+v)*.707106781187-150.,11850.-f.bx};
        double nearest=std::min({gap[0],gap[1],gap[2]});
        bool can=!me.cd && dist(0)<=500.;
        if(shoot_now && f.bx>11400. && (nearest<390. || f.t-post_pass<4)) {
            // Aim inside the post with enough horizontal speed to cross this step.
            double dy=std::max(0.,3020.-v);
            if(dy<795.) {
                int ky=std::lround(dy),kx=int(std::floor(std::sqrt(799.*799.-ky*ky)));
                if(f.bx+kx>12005.) {
                    p.kx=can?kx:0;p.ky=can?int(s)*ky:0;return true;
                }
            }
            if(v>1410. && f.t-post_pass>5 && f.left>=2) {
                int front=(mate.y-me.y)*s>0?1:0;
                const auto& recv=f.p[front];
                if(!recv.cd && !f.p[front^1].cd && dist(front^1)<=500.) {
                    double dx=f.bx-recv.x-recv.vx;
                    double offset=std::sqrt(std::max(0.,480.*480.-dx*dx));
                    double signal=s*(recv.y+recv.vy-f.by)+offset;
                    int amount=int(std::clamp(signal,500.,799.));
                    if(v+amount>2240.) {
                        p.kx=0;p.ky=front==1?int(s)*amount:0;post_pass=f.t;return true;
                    }
                }
            }
        }
        if(nearest<155 && speed<90 && us<=them+3)pinned=true;
        if(pinned && nearest<390 && speed<140) {
            // The tangents to the side, bevel and end boards make a continuous path.
            double wt[3];
            for(int i=0;i<3;++i)wt[i]=std::exp(-(gap[i]-nearest)/180.);
            double ax=wt[0]+.707106781187*wt[1],ay=.707106781187*wt[1]+wt[2];
            double len=std::hypot(ax,ay);ax/=len;ay/=len;
            double d=(me.x-mate.x)*ax+(me.y-mate.y)*s*ay;
            double side=d<0 || (d==0 && f.idx==0)?-1.:1.;
            double pace=advance && !(f.bx>11370 && v>2500.)?90.:0.;
            double along=side*317.+pace;
            p.tx=f.bx+ax*along-ay*195.;p.ty=f.by+s*(ay*along+ax*195.);
            p.kx=p.ky=0;
            if(can && ((pace && side<0 && speed<23) || f.t-last_tap>183)) {
                double impulse=pace?12.:0.;
                p.kx=std::lround(impulse*ax+6.*ay);
                p.ky=std::lround(s*(impulse*ay-6.*ax));last_tap=f.t;
            }
            return true;
        }
        if(h<140 && speed<80 && us<=them+3)pinned=true;
        if(pinned && h<410 && speed<120) {
            double side=me.x<mate.x || (me.x==mate.x && f.idx==0)?-1.:1.;
            double push=advance && f.bx<2500.?90.:0.;
            p.tx=f.bx+side*317.+push;p.ty=wall+s*195.;
            if(can) {
                p.kx=p.ky=0;
                if(push>0 && side<0 && speed<24){p.kx=10;p.ky=-int(s)*5;last_tap=f.t;}
                else if(f.t-last_tap>=182){p.ky=-int(s)*4;last_tap=f.t;}
            }
            return true;
        }
        double rival=std::min(dist(2),dist(3)),our_distance=std::min(dist(0),dist(1));
        if((us<=them+1 || (our_distance<525 && rival>800)) && rival>505 &&
           ((can && rival>520) || (speed<90 && our_distance<635))) {
            bool carry=advance && f.t>35 && f.bx<10100. && dist(0)<1200 && dist(1)<1200 && rival>920;
            bool close=dist(0)+(f.idx?.1:0)<dist(1)+(f.idx?0:.1);
            if(carry)close=me.x<mate.x || (me.x==mate.x && f.idx==0);
            if(close) {
                if(carry) {
                    p.tx=f.bx-452.+3.5*f.bvx;p.ty=f.by+3.5*f.bvy-s*100.;
                }else{
                    double rx=me.x-f.bx,ry=me.y-f.by,n=std::max(1.,std::hypot(rx,ry));
                    p.tx=f.bx+rx*463./n;p.ty=f.by+ry*463./n;
                }
            }else{
                // The second player stays between the ball and the approaching rival,
                // keeping a route around the holder and outside the ball itself.
                int enemy=dist(2)<dist(3)?2:3;
                double dx=f.p[enemy].x-f.bx,dy=f.p[enemy].y-f.by,n=std::max(1.,std::hypot(dx,dy));
                dx/=n;dy/=n;
                double rx=mate.x-f.bx,ry=mate.y-f.by,nr=std::max(1.,std::hypot(rx,ry));
                rx/=nr;ry/=nr;
                double angle=std::atan2(me.y-f.by,me.x-f.bx),wanted=std::atan2(dy,dx),holder=std::atan2(ry,rx);
                double gap=std::remainder(wanted-holder,6.28318530718);
                if(std::abs(gap)<1.52)wanted=holder+std::copysign(1.52,gap);
                double turn=std::remainder(wanted-angle,6.28318530718),through=std::remainder(holder-angle,6.28318530718);
                if(turn*through>0 && std::abs(through)<std::abs(turn) && std::abs(through)>.16)
                    turn-=std::copysign(6.28318530718,turn);
                double radius=std::abs(turn)>.55?810.:475.;angle+=std::clamp(turn,-.65,.65);
                p.tx=f.bx+std::cos(angle)*radius;p.ty=f.by+std::sin(angle)*radius;
            }
            if(can) {
                p.kx=p.ky=0;
                if(carry && close){p.kx=8;p.ky=-int(s)*32;last_tap=f.t;}
                else if(!carry && (speed>20 || f.t-last_tap>=220)) {
                    double dx=me.x-f.bx,dy=me.y-f.by,n=std::max(1.,std::hypot(dx,dy));
                    p.kx=std::lround(3*dx/n);p.ky=std::lround(3*dy/n);last_tap=f.t;
                }
            }
            return true;
        }
        if(can && rival>1000.) {
            int power=1;
            for(;power<320;++power){int run=0;for(int a=power;a;a=a*97/100)run+=a;if(run>=h+18)break;}
            p.kx=0;p.ky=-int(s*power);p.tx=f.bx;p.ty=wall+s*195.;last_tap=f.t;return true;
        }
        return false;
    }
};
