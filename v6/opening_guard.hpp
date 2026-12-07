struct OpeningChoice {
    int started=-1000, prior_total=-1, prior_opp=0, misses=0, side=1, stage=0, bank_losses=0;
    bool previous_ours=false, previous_bank=false;
    int opponent_start=-1000, observed=0, wide_returns=0;
    static bool close(const Frame& f,const Body& b){
        return !b.cd && std::hypot(f.bx-b.x,f.by-b.y)<=500.;
    }
    static int intercept(const std::vector<soccer::BallPt>& path,const Body& b){
        for(int t=1;t<int(path.size());++t){
            if(t<b.cd)continue;
            double dx=path[t].x-b.x-field::geo.coast[t]*b.vx,dy=path[t].y-b.y-field::geo.coast[t]*b.vy;
            double r=425.+.95*field::geo.radius[t];
            if(dx*dx+dy*dy<r*r)return t;
        }
        return field::horizon+1;
    }
    static void receive(const Frame& f,Plan& p,int vx,int vy){
        field::Path path;field::trajectory(f,vx,vy,path);
        int t=std::min(intercept(path,f.p[0]),int(path.size())-1);
        p.tx=path[t].x-(field::geo.coast[t]-4.)*f.p[0].vx;
        p.ty=path[t].y-(field::geo.coast[t]-4.)*f.p[0].vy;
    }
    static std::array<int,2> bank(const Frame& f){
        const Body& rear=f.p[1^f.idx];field::Path path;double best=-1e20;
        std::array<int,2> move{};
        for(int vx : {-225,-255,-285,-315,-345}) for(int side : {-1,1}){
            int vy=side*int(std::sqrt(798.*798.-vx*vx));
            field::trajectory(f,vx,vy,path);
            int t=intercept(path,rear);
            if(t>20)continue;
            double value=-125.*t+.18*path[t].x-.05*std::abs(path[t].y-4000.);
            for(int i=2;i<4;++i)value+=.07*std::min(4300.,std::hypot(path[t].x-f.p[i].x,path[t].y-f.p[i].y));
            if(value>best){best=value;move={vx,vy};}
        }
        return move;
    }
    bool route(const Frame& f,Plan& p){
        if(f.t==opponent_start+1){
            ++observed;
            if(f.bvx>120 && f.bvx<480 && std::abs(f.bvy)>600)++wide_returns;
        }
        auto& front=f.p[f.idx];auto& rear=f.p[f.idx^1];
        bool restart=f.bx==6000&&!f.bvx&&!f.bvy&&(front.x==5500||front.x==4500)&&!front.vx&&!front.vy;
        if(restart && prior_total!=f.my+f.opp){
            bool own=front.x==5500;
            if(!own)opponent_start=f.t;
            if(own && f.opp>prior_opp && previous_ours){++misses;if(previous_bank)++bank_losses;}
            prior_total=f.my+f.opp;prior_opp=f.opp;previous_ours=own;previous_bank=false;stage=0;
            bool request=misses>0 && !bank_losses && f.my<=f.opp && f.left>34 && wide_returns && 3*wide_returns>=2*observed;
            if(own && request){
                auto k=bank(f);if(!k[0])return false;
                previous_bank=true;started=f.t;stage=1;side=k[1]>0?1:-1;p.kx=p.ky=0;
                if(!f.idx){p.kx=k[0];p.ky=k[1];p.tx=12000.;p.ty=4000.-side*900.;}
                else receive(f,p,k[0],k[1]);
                return true;
            }
        }
        if(!stage)return false;
        int age=f.t-started;
        if(age>32||f.p[2].cd||f.p[3].cd){stage=0;return false;}
        if(stage==1 && age>1 && rear.cd)stage=2;
        if(stage==2 && (age>7 && front.cd)){stage=0;return false;}
        if(stage==2 && (f.idx||close(f,front))){stage=0;return false;}
        p.kx=p.ky=0;
        if(stage==1){
            if(f.idx){
                receive(f,p,int(f.bvx),int(f.bvy));
                if(close(f,rear)){
                    auto kick=LateLayoff::delivery(f,-side);
                    if(!kick[0]&&!kick[1]){auto q=plan(f);p.kx=q.kx;p.ky=q.ky;}
                    else{p.kx=kick[0];p.ky=kick[1];}
                }
            }else{p.tx=12000.;p.ty=4000.-side*900.;}
        } else receive(f,p,int(f.bvx),int(f.bvy));
        return true;
    }
};
