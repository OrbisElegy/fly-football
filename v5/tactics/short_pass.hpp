struct ShortPassPress {
    int restart=-100,kicked=-100,returned=-100,side=0;
    double y0=0;
    bool route(const Frame& f, Plan& p, int front_x,int spread,int rear_x,int rear_y,int style){
        const auto& me=f.p[0];
        if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
           (f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){
            restart=f.p[f.idx].x==4500?f.t:-100;kicked=returned=-100;side=0;y0=f.by;
        }
        int age=f.t-restart;
        if(age>=2 && age<=11 && f.p[2].cd==5 && f.bvx>=350 && f.bvx<=420 &&
           std::abs(f.bvy)<185 && std::abs(f.bx-6000)<1000){
            kicked=f.t;side=f.bvy<0?1:-1;
        }
        if(!side || f.t-kicked>33) return false;
        if(f.p[3].cd==5 && f.t>kicked)returned=f.t;
        if(f.p[2].cd==5 && f.t>kicked){side=0;return false;}
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.){
            if(!p.kx && !p.ky){p.kx=755;p.ky=side*235;}
            side=0;return true;
        }
        if(returned<kicked){
            if(!f.idx){
                p.tx=front_x;p.ty=std::clamp(y0+side*spread,350.,7650.);
            }else{
                p.tx=rear_x;
                p.ty=std::clamp(f.p[2].y+rear_y*side+3*f.p[2].vy,350.,7650.);
            }
        }else{
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            const auto reach=field::reach_table(f);
            int dt=field::arrival(path,reach[0],me.cd);
            if(dt>=int(path.size()) || dt>22){
                if(!f.idx || f.t-returned>14 || style==0)return false;
                p.tx=std::clamp(f.p[2].x+4*f.p[2].vx-500.,550.,3500.);
                p.ty=std::clamp(f.p[2].y+5*f.p[2].vy,450.,7550.);
            }else{
                auto q=path[dt];p.tx=q.x-(field::geo.coast[dt]-4.)*me.vx;
                p.ty=q.y-(field::geo.coast[dt]-4.)*me.vy;
            }
        }
        p.kx=p.ky=0;
        return true;
    }
};
