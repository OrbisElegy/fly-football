#pragma once
// Judge the space available for a two-player carry using only visible positions,
// cooldowns and the score. A team that breaks up the carry is met with open play.
struct PressureResponse {
    int previous_cd[2]{},seen_score=-1,start=-1,close_steps=0,breakups=0;
    double progress=0;
    bool open_play=false;
    bool update(const Frame& f,int preset) {
        if(f.t==0)*this={};
        if(open_play)return true;
        if(f.opp-f.my>=2){open_play=true;return true;}
        const bool restart=f.bx==6000 && !f.bvx&&!f.bvy&&f.p[f.idx^1].x==2000&&f.p[3].x==10000&&
                          !f.p[0].vx&&!f.p[1].vx;
        int score=f.my+f.opp;
        if(restart&&score!=seen_score) {
            if(start>=0 && f.p[f.idx].x==5500 && progress<9500)++breakups;
            seen_score=score;
            start=f.p[f.idx].x==5500?f.t:-1;
            progress=f.bx;close_steps=0;
        }
        bool enemy_kick=false;
        for(int j=0;j<2;++j) {
            int cd=f.p[j+2].cd;
            if(cd==5&&previous_cd[j]!=5)enemy_kick=true;
            previous_cd[j]=cd;
        }
        if(start>=0) {
            int age=f.t-start;progress=std::max(progress,f.bx);
            double distance=std::min(std::hypot(f.p[2].x-f.bx,f.p[2].y-f.by),std::hypot(f.p[3].x-f.bx,f.p[3].y-f.by));
            close_steps+=distance<((preset&2)?790.:620.);
            int threshold=(preset&1)?2:1;
            if(age>1 && progress<9850. && enemy_kick){++breakups;start=-1;}
            if((close_steps>((preset&4)?18:9) && progress<8400.)||breakups>=threshold)open_play=true;
            if(age>175&&progress<7600&&breakups>0)open_play=true;
        } else if(breakups>=((preset&1)?2:1))open_play=true;
        return open_play;
    }
};
