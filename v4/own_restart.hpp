// The gate picks one team tactic for each possession. A player who leaves a
// wall carry uses the same live motor state to evaluate open-play movement.
// Admit the optional two-player slow restart only after our existing tactics
// have shown that this opponent will let both players control the wall.
struct OwnRestartEvidence {
    int own_restarts=0,along_wall=0,at_post=0;
    double initial_x=0;
    bool demonstrated=false,attempted=false,failed=false;

    void observe(const Frame& f,bool own_kick,bool score,int previous_opp) {
        if(f.t==0)*this={};
        if(f.t==0 || score) {
            if(score && attempted && f.opp>previous_opp)failed=true;
            attempted=false;
            if(own_kick)++own_restarts;
            along_wall=at_post=0;
        }
        if(demonstrated||failed)return;
        const double depth=std::min(f.by,8000.-f.by);
        const double board=std::min({depth-150.,(11000.-f.bx+depth)*.70710678118-150.,11850.-f.bx});
        if(f.bx<=5500. || board>240. || std::hypot(f.bvx,f.bvy)>150.){along_wall=at_post=0;return;}
        auto distance=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        if(std::max(distance(0),distance(1))>650. || std::min(distance(2),distance(3))<=600.){
            along_wall=at_post=0;return;
        }
        if(!along_wall)initial_x=f.bx;
        ++along_wall;
        at_post=f.bx>11400. && depth>1400. ? at_post+1 : 0;
        demonstrated=(along_wall>=8 && f.bx-initial_x>600.) || at_post>=4;
    }
    bool allow() const {return own_restarts>=2 && demonstrated && !failed;}
};
