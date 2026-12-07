struct SlowRestartCounter {
    int start=-100,side=0;
    double landing=0;
    bool route(const Frame& f,Plan& p){
        if(f.idx)return false;
        const auto& me=f.p[0];
        if(f.bx==6000 && !f.bvx && !f.bvy && (me.x==4500 || me.x==5500)){
            start=me.x==4500?f.t:-100;side=0;
        }
        const int age=f.t-start;
        if(age==1 && f.bvx>175 && f.bvx<360 && std::abs(f.bvy)>185 && std::abs(f.bvy)<355 &&
           f.p[2].vx>0 && f.bvy*f.p[3].vy>0){
            side=f.bvy<0?1:-1;landing=0;
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            for(const auto& q:path)if((side>0?q.y:8000-q.y)<305){landing=q.x;break;}
            if(landing<7500)side=0;
        }
        if(!side || age>48)return false;
        if(age>4 && (std::abs(f.bvy)>370 || f.bvx<-330)){side=0;return false;}
        p.ty=side>0?120:7880;
        if(age<24){
            double dx=landing-300-me.x,dy=p.ty-me.y;
            double scale=2500/std::max(1.,std::hypot(dx,dy));
            p.tx=me.x+4*me.vx+dx*scale;
            p.ty=me.y+4*me.vy+dy*scale;
        }else p.tx=f.bx-250+std::clamp(f.bvx,-120.,40.)*2.2;
        p.kx=p.ky=0;
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500){
            p.kx=450;p.ky=side*659;side=0;
        }
        return true;
    }
};
