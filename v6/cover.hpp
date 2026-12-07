// Deny the forward an uncontested return pass after a banked opposition restart.
struct RestartCover {
    int restart=-100, first=-100, second=-100;
    bool covering=false;
    double previous_vx=0, previous_vy=0, accel_x=0, accel_y=0;

    bool route(const Frame& f,Plan& p) {
        const auto& runner=f.p[2];
        const auto& me=f.p[0];
        const auto& front=f.p[f.idx];
        if(f.bx==6000. && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000. &&
           (front.x==4500. || front.x==5500.)) {
            restart=front.x==4500.?f.t:-100;
            covering=false;
            first=second=-100;
            previous_vx=previous_vy=accel_x=accel_y=0.;
        }
        const int age=f.t-restart;
        if(age<1 || age>39)return false;
        accel_x=.58*accel_x+.42*std::clamp(runner.vx/.90-previous_vx,-40.,40.);
        accel_y=.58*accel_y+.42*std::clamp(runner.vy/.90-previous_vy,-40.,40.);
        previous_vx=runner.vx;previous_vy=runner.vy;
        if(age<=4 && runner.cd==5 && f.bvx>140 && f.bvx<355 && std::abs(f.bvy)>630.) {
            first=f.t;covering=true;
        }
        if(!covering)return false;
        if(f.p[3].cd==5 && second<first)second=f.t;
        if((second>=first && runner.cd==5) || f.t-first>27 || f.bx<550.) {
            covering=false;return false;
        }
        if(!me.cd && std::hypot(f.bx-me.x,f.by-me.y)<=500.) {
            covering=false;
            if(!p.kx && !p.ky){p.kx=775;p.ky=f.by<4000.?125:-125;}
            return true;
        }
        field::Path path;
        field::trajectory(f,int(f.bvx),int(f.bvy),path);
        const auto reach=field::reach_table(f);
        int dt=field::arrival(path,reach[0],me.cd);
        if(second>=first && dt<int(path.size()) && dt<=field::arrival(path,reach[2],runner.cd)+1) {
            p.tx=path[dt].x-(field::geo.coast[dt]-4.)*me.vx;
            p.ty=path[dt].y-(field::geo.coast[dt]-4.)*me.vy;
        } else if(f.idx==0) {
            int lead=std::clamp(14-(f.t-first),3,8);
            double x=runner.x,y=runner.y,vx=runner.vx,vy=runner.vy;
            for(int i=0;i<lead;++i){
                vx=.9*(vx+accel_x);vy=.9*(vy+accel_y);
                x+=vx;y+=vy;
            }
            x=std::clamp(x,450.,11000.);y=std::clamp(y,450.,7550.);
            double dx=f.bx-x,dy=f.by-y,n=std::max(1.,std::hypot(dx,dy));
            p.tx=x+350.*dx/n-(field::geo.coast[lead]-4.)*me.vx;
            p.ty=y+350.*dy/n-(field::geo.coast[lead]-4.)*me.vy;
        } else {
            double y=std::clamp(runner.y+3.5*runner.vy,400.,7600.);
            double x=std::clamp(runner.x+3.5*runner.vx,1000.,11000.);
            p.tx=std::clamp(.16*x,650.,1520.);
            p.ty=4000.+(y-4000.)*p.tx/x;
        }
        p.kx=p.ky=0;return true;
    }
};
