// Meet a short touch that a striker follows toward the side board.
struct FlankDefense {
    int start=-100,side=0;
    int switch_tick=5,target_x=4350,offset_y=2500;
    double origin=0;
    bool route(const Frame& f,Plan& p){
        if(f.idx)return false;
        if(f.bx==6000 && !f.bvx && !f.bvy && (f.p[0].x==4500 || f.p[0].x==5500)){
            start=f.p[0].x==4500?f.t:-100;
            side=0;origin=f.by;
        }
        int age=f.t-start;
        if(age==1 && f.p[2].cd==5 && f.bvx>=-45. && f.bvx<=65. &&
           std::abs(f.bvy)>=115. && std::abs(f.bvy)<=235.)
            side=f.bvy<0?-1:1;
        if(!side || age>28)return false;
        const auto& me=f.p[0];
        if(!me.cd && std::hypot(me.x-f.bx,me.y-f.by)<=500.){
            if(!p.kx && !p.ky){p.kx=760;p.ky=-side*240;}
            side=0;return true;
        }
        if(age<=switch_tick){
            p.tx=target_x;p.ty=std::clamp(origin+side*offset_y,170.,7830.);
        }else{
            field::Path path;
            field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            int dt=field::arrival(path,reach[0],me.cd);
            if(dt>=int(path.size()) || dt>18){side=0;return false;}
            auto q=path[dt];p.tx=q.x-(field::geo.coast[dt]-4.)*me.vx;
            p.ty=q.y-(field::geo.coast[dt]-4.)*me.vy;
        }
        p.kx=p.ky=0;return true;
    }
};
