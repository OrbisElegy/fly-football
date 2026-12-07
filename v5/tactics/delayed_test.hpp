struct DelayedFastPress {
    int restart=-100,kicked=-100,returned=-100,side=0;
    double start_y=0;
    bool route(const Frame& f,Plan& p,int front_x,int spread,int rear_x,int rear_y,int style){
        const auto& me=f.p[0];
        if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
           (f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){
            restart=f.p[f.idx].x==4500?f.t:-100;kicked=returned=-100;side=0;start_y=f.by;
        }
        int age=f.t-restart;
        if(age>=2 && age<=5 && f.p[2].cd==5 && f.bvx>=140 && f.bvx<=355 &&
           std::abs(f.bvy)>635 && std::abs(f.bx-6000)<500){
            kicked=f.t;side=f.bvy>0?1:-1;
        }
        if(!side || f.t-kicked>35)return false;
        if(f.p[3].cd==5 && f.t>kicked && returned<kicked)returned=f.t;
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.){
            if(!p.kx && !p.ky){p.kx=755;p.ky=-side*235;}
            side=0;return true;
        }
        if(returned<kicked){
            p.tx=f.idx?rear_x:front_x;
            p.ty=std::clamp(start_y+side*(f.idx?rear_y:spread),350.,7650.);
        }else{
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            int dt=field::arrival(path,reach[0],me.cd);
            if(dt>=int(path.size()) || dt>16){
                if(style==0)return false;
                const auto& rival=f.p[2];int lead=f.idx?9:4;
                p.tx=std::clamp(rival.x+lead*rival.vx-(f.idx?950.:240.),350.,8100.);
                p.ty=std::clamp(rival.y+lead*rival.vy,300.,7700.);
            }else{
                const auto& q=path[dt];p.tx=q.x-(field::geo.coast[dt]-4.)*me.vx;
                p.ty=q.y-(field::geo.coast[dt]-4.)*me.vy;
            }
        }
        p.kx=p.ky=0;return true;
    }
};
