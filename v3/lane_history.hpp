#pragma once
// Score each attempted sideline separately. Keep the selected lane for the
// whole possession and use the other side at a restart if the defence repeatedly
// wins the ball or prevents the planned terminal finish.
struct LaneHistory {
    double bonus[2]{};
    int attempted=-1,last_total=-1,last_my=0;
    void update(const Frame& f,const ExpertValues& opening,int& role){
        if(f.t==0)*this={};
        int score=f.my+f.opp;
        if(last_total>=0 && score!=last_total && attempted>=0){
            double reward=f.my>last_my?.33:-.65;
            bonus[attempted]=std::clamp(.72*bonus[attempted]+reward,-1.20,.60);
            bonus[1-attempted]*=.88;attempted=-1;
        }
        const auto& front=f.p[f.idx];
        bool restart=f.bx==6000.&&f.bvx==0&&f.bvy==0&&front.x==5500&&front.y==f.by&&f.p[f.idx^1].x==2000.;
        if((score!=last_total&&restart)||(f.t==FLY_SCOUT_TICKS&&f.p[f.idx].x>=5480&&score==0&&f.bx==6000.)){
            if(role==1||role==3){
                int current=role==3,other=1-current;
                double values[2]={opening[1]+bonus[0],opening[3]+bonus[1]};
                if(values[other]>values[current]+.12)current=other;
                role=current?3:1;attempted=current;
            }
        }
        last_my=f.my;last_total=score;
    }
};
