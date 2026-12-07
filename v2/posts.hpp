#pragma once
struct Posts {
    bool defending=false,upper=false;
    int rescue_until=-1;
    void adjust(const Frame& f,Plan& p,int mode) {
        const auto& front=f.p[f.idx];
        bool restart=f.bx==6000&&f.bvx==0&&f.bvy==0&&front.vx==0&&front.vy==0&&
                     f.p[f.idx^1].x==2000 && f.p[3].x==10000;
        if(restart) {
            defending=front.x==4500;
            upper=f.p[0].y<f.p[1].y || (f.p[0].y==f.p[1].y&&f.idx==0);
            rescue_until=-1;
        }
        if(!defending||f.my!=f.opp)return;
        auto d=[&](int i){return std::hypot(f.p[i].x-f.bx,f.p[i].y-f.by);};
        double rival=std::min(d(2),d(3)),us=std::min(d(0),d(1));
        if(us<=500&&rival>900&&std::hypot(f.bvx,f.bvy)<85){defending=false;return;}
        const auto& me=f.p[0];
        field::Path path;int goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
        int kind=mode%4;
        double depth=std::array<double,4>{310.,520.,810.,1120.}[mode/4%4];
        double base=4000+(upper?-1.:1.)*(mode&16?680.:470.);
        double y=base+(f.by-base)*depth/std::max(950.,f.bx);
        if(goal<0 && kind!=0) {
            auto it=std::min_element(path.begin(),path.end(),[&](auto& a,auto& b){
                return std::abs(a.x-depth)<std::abs(b.x-depth);});
            int t=int(it-path.begin());
            bool covers=(it->y<4000)==upper;
            if(covers || kind==3) y=it->y;
            if(covers && kind>=2) {
                double best=-1e6;
                for(int n=1;n<=t&&n<int(path.size());++n) {
                    auto q=path[n];
                    double distance=std::hypot(q.x-me.x-me.vx*field::geo.coast[n],q.y-me.y-me.vy*field::geo.coast[n]);
                    double margin=field::geo.radius[n]+450-distance-20.*n;
                    if(margin>best){best=margin;depth=q.x;y=q.y;}
                }
            }
        }
        if((mode&32) && d(0)<=d(1)&&rival>2000&&f.bx<4400&&std::hypot(f.bvx,f.bvy)<125)rescue_until=f.t+18;
        if(f.t<rescue_until&&d(0)<d(1)){p.tx=f.bx;p.ty=f.by;return;}
        p.tx=std::clamp(depth,300.,11200.);p.ty=std::clamp(y,1900.,6100.);
    }
};
