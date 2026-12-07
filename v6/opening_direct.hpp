// Take an unobstructed shot when the incumbent play would pass up the goal.
struct OpeningChoice {
    struct Flight {
        std::array<double,15> coast{},radius{};
        Flight(){
            double c=1.,v=0.;
            for(int t=1;t<15;++t){
                coast[t]=coast[t-1]+c;c*=.9;
                v=.9*v+40.;radius[t]=radius[t-1]+v;
            }
        }
    };
    static double shot(const Frame& f,int kx,int ky){
        if(kx<100) return -1e5;
        static const Flight flight;
        int x=int(f.bx),y=int(f.by);
        double room=5000.;
        for(int t=1;t<15;++t){
            x+=kx;y+=ky;kx=kx*97/100;ky=ky*97/100;
            if(y<150||y>7850) return -1e5;
            bool goal=x>12000;
            if(goal && (y<3020 || y>4980)) return -1e5;
            for(int i=0;i<4;++i){
                const auto& b=f.p[i];
                double cx=std::clamp(b.x+flight.coast[t]*b.vx,300.,11700.);
                double cy=std::clamp(b.y+flight.coast[t]*b.vy,300.,7700.);
                double ax=x-cx,ay=y-cy;
                double radius=(goal||i<2||t<b.cd?450.:500.)+flight.radius[t]+1.5*t;
                double sq=ax*ax+ay*ay;
                if(sq<radius*radius) return -1e5;
                room=std::min(room,std::sqrt(sq)-radius);
            }
            if(goal) return room;
        }
        return -1e5;
    }
    bool route(const Frame& f,Plan& p){
        if(f.bx<3600 || f.p[0].cd || std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by)>500.)return false;
        for(int i=1;i<4;++i)if(!f.p[i].cd && std::hypot(f.bx-f.p[i].x,f.by-f.p[i].y)<=500.)return false;
        if(shot(f,p.kx,p.ky)>=0)return false;
        double best=8.;int sx=0,sy=0;
        for(int gy=3025;gy<=4975;gy+=75){
            double dx=std::max(35.,12080.-f.bx),dy=gy-f.by;
            double scale=799./std::hypot(dx,dy);
            int kx=std::lround(dx*scale),ky=std::lround(dy*scale);
            double room=shot(f,kx,ky);
            if(room>best){best=room;sx=kx;sy=ky;}
        }
        if(!sx)return false;
        p.kx=sx;p.ky=sy;return true;
    }
};
