// A diagonal restart lets both teammates reach the rail together. They control
// its speed with alternating touches and choose when to finish from the near post.
// Protect an existing two-player end-board carry while both players cool down.
struct RailTapGuard {
    struct Window { int lone=0, contested=0, own=0; };
    static bool close(const soccer::Game& g,int i) {
        auto x=g.px[i]-g.bx,y=g.py[i]-g.by;
        return !g.cd[i] && x*x+y*y<=250000;
    }
    static Window predict(soccer::Game g,int id,int kx,int ky,bool press) {
        for(int tick=1;tick<=4;++tick){
            std::array<soccer::Action,4> act{};
            if(tick==1){act[id].kx=kx;act[id].ky=ky;}
            if(press)for(int i=2;i<4;++i){
                double dx=g.bx-g.px[i]-2.*g.pvx[i],dy=g.by-g.py[i]-2.*g.pvy[i];
                double mag=std::max(1.,std::hypot(dx,dy));
                act[i].ax=std::lround(-40.*dx/mag);act[i].ay=std::lround(40.*dy/mag);
            }
            g.step(act.data());
            if(g.score[0]||g.score[1])return {};
            bool ours=close(g,0)||close(g,1),theirs=close(g,2)||close(g,3);
            if(ours||theirs)return {theirs&&!ours?5-tick:0,theirs&&ours?5-tick:0,ours?5-tick:0};
        }
        return {};
    }
    static bool apply(const Frame& f,Plan& p) {
        const double depth=std::min(f.by,8000.-f.by);
        const bool end=f.bx>=11440. && depth<=3000.;
        const bool sideline=f.bx>1200. && f.bx<10900. && depth<=390.;
        if((p.kx==0&&p.ky==0)||f.left<=9||(!end&&!sideline))return false;
        double speed=std::hypot(f.bvx,f.bvy);
        if(speed>150.||std::hypot(p.kx,p.ky)>225.)return false;
        auto dist=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        if(f.p[0].cd||dist(0)>500.||dist(1)>690.)return false;
        if(std::min(dist(2),dist(3))>970.)return false;
        if((!f.p[2].cd&&dist(2)<=500.)||(!f.p[3].cd&&dist(3)<=500.))return false;
        soccer::Game g;
        g.t=g.last_kick_t=64;
        g.bx=int(f.bx);g.by=int(f.by);g.bvx=int(f.bvx);g.bvy=int(f.bvy);
        for(int i=0;i<4;++i){
            const auto& q=f.p[i<2?(i^f.idx):i];
            g.px[i]=int(q.x);g.py[i]=int(q.y);g.pvx[i]=int(q.vx);g.pvy[i]=int(q.vy);g.cd[i]=q.cd;
        }
        auto assess=[&](int x,int y) {
            auto a=predict(g,f.idx,x,y,false),b=predict(g,f.idx,x,y,true);
            return std::array<int,3>{a.lone+b.lone,a.contested+b.contested,a.own+b.own};
        };
        auto normal=assess(p.kx,p.ky);
        if(!normal[0])return false;
        auto loss=[](const std::array<int,3>& c){return 100*c[0]+3*c[1]-c[2];};
        int best=loss(normal),x=p.kx,y=p.ky;
        int sign=f.by<4000.?1:-1;
        std::array<std::array<int,2>,4> taps={{{0,0},{6,0},{6,-55*sign},{6,-115*sign}}};
        if(sideline)taps={{{0,0},{0,-6*sign},{-55,-6*sign},{-115,-6*sign}}};
        for(auto k:taps){
            auto value=assess(k[0],k[1]);
            if(value[0]<normal[0]&&loss(value)<best){best=loss(value);x=k[0];y=k[1];}
        }
        bool changed=p.kx!=x || p.ky!=y;p.kx=x;p.ky=y;return changed;
    }
};
