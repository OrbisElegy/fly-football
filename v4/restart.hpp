// Learn from an opponent's successful set pieces within this match. Both
// seats independently record the same ball and attacking-player positions.
struct RestartDefense {
    static constexpr int horizon=32, capacity=10;
    struct Sample { double x,y,vx,vy,att_x[2],att_y[2];int cd[2]; };
    struct Sequence { std::array<Sample,horizon> s{};int count=0;bool scored=false; };
    std::array<Sequence,capacity> seq{};
    int slot=-1,started=-100,last_my=0,last_opp=0;
    bool tracking=false;
    void update(const Frame& f){
        if(f.my!=last_my || f.opp!=last_opp || f.t==0){
            if(tracking && f.opp>last_opp && f.t-started<=100)seq[slot].scored=true;
            tracking=f.p[f.idx].x==4500. && f.bx==6000.;
            if(tracking){slot=(slot+1)%capacity;seq[slot]={};started=f.t;}
            last_my=f.my;last_opp=f.opp;
        }
        int t=f.t-started;
        if(!tracking || t<0 || t>=horizon)return;
        auto& entry=seq[slot];entry.count=t+1;
        entry.s[t]={f.bx,f.by,f.bvx,f.bvy,{f.p[2].x,f.p[3].x},{f.p[2].y,f.p[3].y},{f.p[2].cd,f.p[3].cd}};
    }
    bool intercept(const Frame& f,Plan& p,attacking_expert_ns::FlyMotorInverse& inv){
        using namespace attacking_expert_ns;
        int age=f.t-started;
        if(!tracking || age<2 || age>19 || p.kx || p.ky)return false;
        const auto& now=seq[slot];
        double best=380.;int source=-1,reflect=1;
        for(int j=0;j<capacity;++j){
            const auto& other=seq[j];
            if(!other.scored || other.count<=age+4 || j==slot)continue;
            for(int sign:{1,-1}){
                double off=now.s[0].y-sign*other.s[0].y;
                const auto& a=now.s[age];const auto& b=other.s[age];
                double err=std::hypot(a.x-b.x,a.y-b.y*sign-off)
                    +2.5*std::hypot(a.vx-b.vx,a.vy-b.vy*sign);
                for(int k=0;k<2;++k)
                    err+=.13*std::hypot(a.att_x[k]-b.att_x[k],a.att_y[k]-b.att_y[k]*sign-off);
                if(err<best){best=err;source=j;reflect=sign;}
            }
        }
        if(source<0)return false;
        const auto& h=seq[source];double val=-1e6;V target{};int selected=-1,delay=0;
        bool changed=false;
        for(int tick=age+1;tick<std::min(h.count,age+18);++tick){
            const auto& a=h.s[tick];
            if(tick>age+1 && (a.cd[0]>h.s[tick-1].cd[0] || a.cd[1]>h.s[tick-1].cd[1]))changed=true;
            if(!changed)continue;
            int dt=tick-age;
            V point{a.x,reflect*(a.y-h.s[0].y)+now.s[0].y};
            if(point.x>7500 || point.y<150 || point.y>7850)continue;
            for(int i=0;i<2;++i){
                const auto& b=f.p[i];
                double inertia=9.*(1.-std::pow(.9,dt));
                double error=std::hypot(point.x-b.x-inertia*b.vx,point.y-b.y-inertia*b.vy);
                double reach=400.*(dt-inertia/.9)+445.;
                if(error>reach-50.)continue;
                double score=std::min(300.,reach-error)-45.*dt;
                if(score>val){val=score;target=point;selected=i;delay=dt;}
            }
        }
        if(selected!=0)return false;
        const auto& b=f.p[0];PState me{{b.x,b.y},{b.vx,b.vy},b.cd};
        inv.apply(f,steer_intercept(me,target,delay),p);
        return true;
    }
};
