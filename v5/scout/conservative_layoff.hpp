// A short layoff lets the striker run beyond the first defender before the return.
struct ConservativeLayoff {
    int began=-1000, side=1, stage=0;
    struct Shape { int ball, defender, keeper; };
    std::array<Shape,12> success{};
    Shape starting{};
    int count=0,next=0,old_my=-1,old_opp=-1,losses=0;
    bool owned=false,trial=false,earned=false,blocked=false;
    bool begin(const Frame& f,bool ours){
        if(f.my==old_my && f.opp==old_opp)return false;
        if(owned){
            if(f.my>old_my){
                success[next]=starting;next=(next+1)%12;count=std::min(12,count+1);
                if(trial)earned=true;
                losses=0;
            }else if(f.opp>old_opp){
                ++losses;
                if(trial){earned=false;blocked=true;}
            }
        }
        owned=ours;trial=false;old_my=f.my;old_opp=f.opp;stage=0;
        if(!ours)return false;
        starting={int(f.by)-4000,int(f.p[2].y)-4000,int(f.p[3].y)-4000};
        int familiar=0;
        for(int i=0;i<count;++i){
            int gap=9999;
            for(int sign:{-1,1})gap=std::min(gap,std::abs(starting.ball-sign*success[i].ball)
                +std::abs(starting.defender-sign*success[i].defender)+std::abs(starting.keeper-sign*success[i].keeper));
            familiar+=gap<710;
        }
        bool late=f.my+1==f.opp && f.left>=22 && f.left<=36;
        trial=!blocked && f.left>=22 && f.my<=f.opp &&
            (late || ((earned || losses) && familiar<2));
        return trial;
    }

    static bool near(const Frame& f,const Body& b){
        return !b.cd && std::hypot(b.x-f.bx,b.y-f.by)<=500.;
    }
    static std::array<int,2> layoff(const Frame& f,const Body& rear,int sign){
        std::array<int,2> best{};double value=-1e20;
        for(int ticks=5;ticks<=10;++ticks){
            double x=rear.x+field::geo.coast[ticks]*rear.vx+field::geo.radius[ticks]*.89;
            double y=rear.y+field::geo.coast[ticks]*rear.vy-sign*field::geo.radius[ticks]*.30;
            double n=(1.-std::pow(.97,ticks))/.03;
            double kx=(x-f.bx)/n,ky=(y-f.by)/n;
            double speed=std::hypot(kx,ky);
            if(speed>770. || kx>=-100.)continue;
            double clarity=std::hypot(f.bx+kx-f.p[f.idx].x-f.p[f.idx].vx,
                                      f.by+ky-f.p[f.idx].y-f.p[f.idx].vy);
            double q=-std::abs(speed-410.)+.15*std::min(clarity,500.);
            if(q>value){value=q;best={int(std::lround(kx)),int(std::lround(ky))};}
        }
        return best;
    }
    static std::array<int,2> delivery(const Frame& f,int sign){
        field::Path path;
        std::array<int,2> best{};double value=-1e20;
        const auto& front=f.p[1];
        auto guards=field::reach_table(f);
        for(int degrees=-72;degrees<=72;degrees+=3){
            double theta=degrees*.01745329252;
            int kx=int(std::lround(798.*std::cos(theta))),ky=int(std::lround(798.*std::sin(theta)));
            int goal=field::trajectory(f,kx,ky,path);
            double worst=1600.;int stop=std::min(27,int(path.size()));
            for(int t=1;t<stop;++t){
                const auto& b=path[t];
                for(int j=2;j<4;++j){
                    auto& g=guards[j][t];
                    double under=std::hypot(g.x-b.x,g.y-b.y)-500-field::geo.radius[t]*.65;
                    worst=std::min(worst,under);
                }
                if(goal && t==int(path.size())-1 && worst>20 && 2400+worst>value){
                    value=2400+worst;best={kx,ky};
                }
                if(t<7 || b.x<7200)continue;
                double cx=front.x+front.vx*field::geo.coast[t],cy=front.y+front.vy*field::geo.coast[t];
                double reach=field::geo.radius[t]+450.-std::hypot(cx-b.x,cy-b.y);
                if(reach<20 || b.x<front.x+200)continue;
                double bonus=.15*(b.x-8500)-.055*std::abs(b.y-4000)+.30*std::min(reach,350.)
                            +.85*std::clamp(worst,-1400.,850.)-5*t;
                if(bonus>value){value=bonus;best={kx,ky};}
            }
        }
        return best;
    }
    bool apply(const Frame& f,Plan& p){
        const auto& me=f.p[0];const auto& front=f.p[f.idx];const auto& rear=f.p[1^f.idx];
        bool own=f.bx==6000. && f.bvx==0 && f.bvy==0 && front.x==5500. && front.y==f.by && rear.x==2000.;
        bool reset=!f.bvx && !f.bvy && f.bx==6000. && (own || front.x==4500.);
        if(reset && begin(f,own)){
            began=f.t;stage=1;side=rear.y<f.by?1:-1;
        }
        if(stage==0)return false;
        int age=f.t-began;
        if(age>=38 || (age>0 && f.bx==6000. && !f.bvx && !f.bvy && front.x==4500.)){stage=0;return false;}
        if(stage==1 && (front.cd || f.bvx< -145))stage=2;
        if(stage==2 && rear.cd){stage=3;}
        if(stage==3 && age>11 && front.cd){stage=0;return false;}
        if(stage==2 && age>16 && !rear.cd && f.bx<1100.){stage=0;return false;}
        if(stage==3 && f.idx && age>=20)return false;
        if(stage==3 && !f.idx && near(f,me)){stage=0;return false;}
        int kx=0,ky=0;
        double tx=11500.,ty=f.by+side*1250.;
        if(f.idx){
            tx=f.bx+3000.;ty=f.by-side*1900.;
            if(stage==2){
                field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
                auto tabs=field::reach_table(f);int t=std::clamp(field::arrival(path,tabs[0],me.cd),1,int(path.size())-1);
                tx=path[t].x-me.vx*(field::geo.coast[t]-4.);ty=path[t].y-me.vy*(field::geo.coast[t]-4.);
                if(near(f,me)){auto kick=delivery(f,side);kx=kick[0];ky=kick[1];if(!kx&&!ky){stage=0;return false;}}
            }
            if(stage==3)return false;
        }else if(stage==1){
            if(age>=3 && near(f,me)){
                auto kick=layoff(f,rear,side);kx=kick[0];ky=kick[1];
                if(!kx&&!ky){stage=0;return false;}
            }
            if(age>=7&&!near(f,me)){stage=0;return false;}
        }else if(stage==2){
            tx=12000.;ty=4000.+side*950.;
        }else{
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto tabs=field::reach_table(f);int t=std::clamp(field::arrival(path,tabs[0],me.cd),1,int(path.size())-1);
            tx=path[t].x-me.vx*(field::geo.coast[t]-4.);ty=path[t].y-me.vy*(field::geo.coast[t]-4.);
        }
        p.tx=tx;p.ty=ty;p.kx=kx;p.ky=ky;return true;
    }
};
