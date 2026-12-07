struct RepeatFastPress {
    int restart=-100,kicked=-100,returned=-100,side=0,prev_opp=0,prev_my=0;
    int attempted_x=0,attempted_y=0,last_x=0,last_y=0,losses=0,last_reset=-1;
    double start_y=0;
    bool route(const Frame& f,Plan& p,int front_x,int spread,int rear_x,int rear_y,int style){
        const auto& me=f.p[0];
        bool kickoff=f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
           (f.p[f.idx].x==4500 || f.p[f.idx].x==5500);
        if(kickoff && (f.t==0 || prev_opp!=f.opp || prev_my!=f.my)){
            if(attempted_x){
                bool repeat=std::abs(attempted_x-last_x)<=1 && std::abs(attempted_y-last_y)<=1;
                if(f.opp>prev_opp && f.t-last_reset<165){
                    losses=repeat?losses+1:1;last_x=attempted_x;last_y=attempted_y;
                }else if(repeat)losses=0;
            }
            prev_opp=f.opp;prev_my=f.my;last_reset=f.t;attempted_x=0;
            restart=f.p[f.idx].x==4500?f.t:-100;kicked=returned=-100;side=0;start_y=f.by;
        }
        if(f.t==restart+1 && f.p[2].cd==5 && f.bvx>=140 && f.bvx<=355 && std::abs(f.bvy)>635){
            attempted_x=int(f.bvx);attempted_y=int(f.bvy);
            if(losses>=1 && std::abs(last_x-attempted_x)<=1 && std::abs(last_y-attempted_y)<=1){
                kicked=f.t;side=f.bvy>0?1:-1;
            }
        }
        if(!side || f.t-kicked>35)return false;
        if(f.p[3].cd==5 && f.t>kicked && returned<kicked)returned=f.t;
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.){
            if(!p.kx && !p.ky){p.kx=755;p.ky=-side*235;}
            side=0;return true;
        }
        if(returned<kicked){
            p.tx=f.idx?rear_x:front_x;p.ty=std::clamp(start_y+side*(f.idx?rear_y:spread),350.,7650.);
        }else{
            field::Path path;field::trajectory(f,int(f.bvx),int(f.bvy),path);
            auto reach=field::reach_table(f);
            int dt=field::arrival(path,reach[0],me.cd);
            if(dt>=int(path.size()) || dt>16){
                if(!style)return false;
                p.tx=f.p[2].x+3*f.p[2].vx-(f.idx?900.:220.);p.ty=f.p[2].y+4*f.p[2].vy;
            }else{
                const auto& q=path[dt];p.tx=q.x-(field::geo.coast[dt]-4.)*me.vx;
                p.ty=q.y-(field::geo.coast[dt]-4.)*me.vy;
            }
        }
        p.kx=p.ky=0;return true;
    }
};
