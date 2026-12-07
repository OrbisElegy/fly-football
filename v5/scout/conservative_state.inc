    struct Shape { int ball, defender, keeper; };
    std::array<Shape,12> success{};
    Shape starting{};
    int count=0,next=0,old_my=-1,old_opp=-1,losses=0;
    bool owned=false,trial=false,earned=false,blocked=false;
    bool begin(const Frame& f,bool ours){
        if(f.my==old_my && f.opp==old_opp)return false;
        if(owned){
            if(f.my>old_my){
                success[next]=starting;next=(next+1)%12;count=std::min(12,count+1);
                if(trial)earned=true;
                losses=0;
            }else if(f.opp>old_opp){
                ++losses;
                if(trial){earned=false;blocked=true;}
            }
        }
        owned=ours;trial=false;old_my=f.my;old_opp=f.opp;stage=0;
        if(!ours)return false;
        starting={int(f.by)-4000,int(f.p[2].y)-4000,int(f.p[3].y)-4000};
        int familiar=0;
        for(int i=0;i<count;++i){
            int gap=9999;
            for(int sign:{-1,1})gap=std::min(gap,std::abs(starting.ball-sign*success[i].ball)
                +std::abs(starting.defender-sign*success[i].defender)+std::abs(starting.keeper-sign*success[i].keeper));
            familiar+=gap<710;
        }
        bool late=f.my+1==f.opp && f.left>=22 && f.left<=36;
        trial=!blocked && f.left>=22 && f.my<=f.opp &&
            (late || ((earned || losses) && familiar<2));
        return trial;
    }
