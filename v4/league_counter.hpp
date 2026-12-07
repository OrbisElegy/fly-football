// Cover the return lane after a high-speed backward pass off the side board.
struct LeagueCounter {
    int start=-100, side=0;
    bool returning=false;
    bool route(const Frame& f,Plan& p){
        if(f.idx)return false;
        if(f.bx==6000 && !f.bvx && !f.bvy && f.p[0].x==4500 && f.p[1].x==2000){
            start=f.t;side=0;returning=false;
        }
        const int age=f.t-start;
        if(age==1 && f.bvx>=155 && f.bvx<=335 && std::abs(f.bvy)>=675 && f.p[2].vx<0)
            side=f.bvy>0?1:-1;
        if(!side || age<1 || age>23)return false;
        if(age>=8 && f.bvx<-230)returning=true;
        if(!returning && age>=15){side=0;return false;}
        auto& me=f.p[0];
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.){
            if(!p.kx && !p.ky){p.kx=750;p.ky=-side*220;}
            side=0;return true;
        }
        if(!returning){
            p.tx=4700.;p.ty=4000.+side*3180.;
        }else{
            if(f.bvx>110 || f.bx<1500){side=0;return false;}
            field::Path path;
            field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            int dt=std::clamp(field::arrival(path,reach[0],me.cd),1,int(path.size())-1);
            auto q=path[dt];
            p.tx=q.x-(field::geo.coast[dt]-4.)*me.vx;
            p.ty=q.y-(field::geo.coast[dt]-4.)*me.vy;
        }
        p.kx=p.ky=0;
        return true;
    }
};
