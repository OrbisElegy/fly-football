// Cover the receiver's return after a delayed bank or an immediate pass with a forward near-side run.
struct DelayedReturnDefense {
    int restart=-100,kicked=-100,returned=-100,side=0;
    double restart_y=0;
    bool immediate=false;
    bool route(const Frame& f,Plan& p){
        const auto& me=f.p[0];
        if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
           (f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){
            restart=f.p[f.idx].x==4500?f.t:-100;
            kicked=returned=-100;side=0;restart_y=f.by;immediate=false;
        }
        int age=f.t-restart;
        bool forward_run=age==1 && f.p[2].vx<=-33. && f.p[2].vy*f.bvy<0. && std::abs(f.p[2].vy)<=11.;
        if((forward_run || (age>=2 && age<=5)) && f.p[2].cd==5 && f.bvx>=140 && f.bvx<=355 &&
           std::abs(f.bvy)>635 && std::abs(f.bx-6000)<500){
            kicked=f.t;side=f.bvy>0?1:-1;immediate=forward_run;
        }
        if(!side || f.t-kicked>35)return false;
        if(f.p[3].cd==5 && f.t>kicked && returned<kicked)returned=f.t;
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.){
            if(!p.kx && !p.ky){p.kx=755;p.ky=-side*235;}
            side=0;return true;
        }
        if(returned<kicked){
            p.tx=f.idx?1000.:4700.;
            double offset=immediate?(f.idx?0.:500.):(f.idx?-1600.:-650.);
            p.ty=std::clamp(restart_y+side*offset,350.,7650.);
        }else{
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            const int dt=field::arrival(path,reach[0],me.cd);
            if(dt>=int(path.size()) || dt>16)return false;
            const auto& q=path[dt];p.tx=q.x-(field::geo.coast[dt]-4.)*me.vx;
            p.ty=q.y-(field::geo.coast[dt]-4.)*me.vy;
        }
        p.kx=p.ky=0;return true;
    }
};
