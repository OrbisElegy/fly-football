// Keep examples of our useful and unsuccessful restarts in this match.
struct OpeningMemory {
    struct Sample {int ball_y=0,back_y=0,enemy_y=0,kx=0,ky=0,result=0;};
    std::array<Sample,16> history{};
    Sample current{};
    int count=0,slot=0,start=-100,last_my=0,last_opp=0;
    bool waiting=false,played=false;

    static double formation(const Sample& a,const Sample& b,int flip){
        return .4*std::abs(a.ball_y-flip*b.ball_y)+
               .65*std::abs(a.back_y-flip*b.back_y)+.9*std::abs(a.enemy_y-flip*b.enemy_y);
    }
    bool adjust(const Frame& f,Plan& p){
        if(f.idx)return false;
        if(f.t==0 || f.my!=last_my || f.opp!=last_opp){
            if(played){
                current.result=f.my>last_my?1:-1;
                history[slot]=current;slot=(slot+1)%int(history.size());
                count=std::min(count+1,int(history.size()));
            }
            last_my=f.my;last_opp=f.opp;played=false;
            waiting=f.bx==6000 && f.bvx==0 && f.bvy==0 && f.p[0].x==5500;
            start=f.t;
            current={int(f.by)-4000,int(f.p[1].y-f.by),int(f.p[2].y-f.by)};
        }
        if(!waiting || f.t-start>3 || !(!f.p[0].cd && std::hypot(f.p[0].x-f.bx,f.p[0].y-f.by)<=500.) ||
           !(p.kx || p.ky))return false;
        waiting=false;played=true;
        current.kx=p.kx;current.ky=p.ky;
        double bad=1e9,good=1e9,alternative=1e9;
        int kx=0,ky=0;
        for(int j=0;j<count;++j){
            const Sample& example=history[j];
            for(int sign:{1,-1}){
                double shape=formation(current,example,sign);
                double direction=std::hypot(p.kx-example.kx,p.ky-sign*example.ky);
                if(direction<145.){
                    double cost=shape+1.6*direction;
                    if(example.result<0)bad=std::min(bad,cost);
                    else good=std::min(good,cost);
                }
                if(example.result>0 && direction>180. && shape<alternative){
                    alternative=shape;kx=example.kx;ky=sign*example.ky;
                }
            }
        }
        if(bad>900. || good<bad+90. || alternative>900.)return false;
        p.kx=current.kx=kx;p.ky=current.ky=ky;
        return true;
    }
};
