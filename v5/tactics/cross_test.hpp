struct CrossKeeper {
    int start=-100,side=0,second=-100;
    double origin=0;
    bool saw_cross=false;
    bool route(const Frame& f,Plan& p,int x,int lead_y,int gain,bool after_seen){
        if(!f.idx)return false;
        const auto& me=f.p[0];
        if(f.bx==6000 && !f.bvx && !f.bvy && (f.p[1].x==4500 || f.p[1].x==5500)){
            start=f.p[1].x==4500?f.t:-100;side=0;origin=f.by;second=-100;
        }
        int age=f.t-start;
        if(age==1 && f.p[2].cd==5 && f.bvx>=-45 && f.bvx<=65 && std::abs(f.bvy)>=115 && std::abs(f.bvy)<=235)
            side=f.bvy>0?1:-1;
        if(!side||age>32)return false;
        if(age>=5 && f.p[2].cd==5 && second<0){
            if(side*f.bvy<-210 && std::abs(f.bvx)<325){saw_cross=true;second=f.t;}
            else {side=0;return false;}
        }
        if(after_seen&&!saw_cross)return false;
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.){
            if(!p.kx && !p.ky){p.kx=755;p.ky=side*235;}
            side=0;return true;
        }
        if(second<0){
            p.tx=x;p.ty=std::clamp(origin-side*lead_y,300.,7700.);
        }else{
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            int dt=field::arrival(path,reach[0],me.cd);
            if(dt>=int(path.size()) || dt>22)return false;
            auto q=path[dt];p.tx=q.x-(field::geo.coast[dt]-gain)*me.vx;
            p.ty=q.y-(field::geo.coast[dt]-gain)*me.vy;
        }
        p.kx=p.ky=0;return true;
    }
};
