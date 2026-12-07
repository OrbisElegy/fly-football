#pragma once
// Single shared choice of team tactics, inferred separately by each seat
// from the same public ball and opponent observations.
struct MatchPlayer {
    MotorCircuit motor{};
    PressureResponse pressure{};
    CarryExpert classic{};
    PerimeterExpert wing{};
    RunningAdviser running{};
    PassModule passing{};
    Frame start{},first{};
    ExpertValues opening{},adjustment{};
    int role=0,last_my=0,last_opp=0,last_change=0;
    bool waiting=false,observing=true;

    Plan movement(const Frame& f) {
        auto p=plan(f);
        if(f.t==0){start=f;waiting=f.p[f.idx].x==5500;observing=true;role=0;last_my=0;last_opp=0;adjustment={};}
        bool broken=pressure.update(f,1);
        if(f.t==1)first=f;
        if(f.t==FLY_SCOUT_TICKS){
            opening=competition_values(kickoff_style(start,first,f));
            role=FLY_TEAM_ROLE<0?int(std::max_element(opening.begin(),opening.end())-opening.begin()):FLY_TEAM_ROLE;
            last_change=f.t;observing=false;
        }
        if(FLY_TEAM_ROLE<0 && !observing && (last_my!=f.my||last_opp!=f.opp)) {
            // Wait for a restart and repeated losses of possession before a switch.
            adjustment[role]=std::clamp(.85*adjustment[role]+.20*((f.my-last_my)-(f.opp-last_opp)),-.8,.6);
            if(f.t-last_change>60 && f.opp>f.my+1){
                int best=role;
                for(int i=0;i<4;++i)if(opening[i]+adjustment[i]>opening[best]+adjustment[best])best=i;
                if(opening[best]+adjustment[best]>opening[role]+adjustment[role]+.12){role=best;last_change=f.t;}
            }
        }
        last_my=f.my;last_opp=f.opp;
        if(role==0){if(!broken)classic.adjust(f,p);return p;}
        bool launch=f.t==FLY_SCOUT_TICKS&&waiting&&(role==1||role==3)
                    && f.bx==start.bx&&f.by==start.by&&!f.bvx&&!f.bvy;
        if(launch){
            auto kickoff=start;kickoff.t=f.t;kickoff.left=f.left;
            if(wing.board(kickoff,p,0))return p;
        }
        if(role==1){wing.adjust(f,p);return p;}
        if(role==3 && wing.board(f,p,0))return p;
        running.adjust(f,p);passing.adjust(f,p);
        return p;
    }
    soccer::Action act(const Frame& f) {
        if(!f.t){motor.reset();pressure={};classic={};wing={};passing={};}
        auto p=movement(f);
        std::array<float,MotorCircuit::WIDTH> z{};
        motor.step(motor_sensors(f,p),z);
        auto a=motor_readout(z,false);
        return {a[0],a[1],p.kx,p.ky,p.msg};
    }
};
