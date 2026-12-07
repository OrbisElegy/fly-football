#pragma once
struct CarryExpert {
    DefensePerimeter steady{},chase{};
    int restart_score=-1;
    bool rebuilding=false;
    void adjust(const Frame& f,Plan& p) {
        if(f.my>=f.opp) {
            rebuilding=false;restart_score=-1;
            bool advance=f.my==f.opp;
            steady.adjust(f,p,advance,advance&&f.left<=8);
        } else if(f.opp==f.my+1) {
            const auto& striker=f.p[f.idx];
            if(f.bx==6000 && !f.bvx && !f.bvy && striker.x==5500 && striker.y==f.by
               && f.my+f.opp!=restart_score) {
                restart_score=f.my+f.opp;rebuilding=true;chase={};
            }
            if(rebuilding)chase.adjust(f,p,true,f.left<=8);
        } else {rebuilding=false;restart_score=-1;}
    }
};

struct MatchPlayer {
    MotorCircuit motor{};
    StyleGate gate{};
    PressureResponse pressure{};
    CarryExpert carry{};
    PassModule pass{};
    soccer::Action act(const Frame& f) {
        if(f.t==0){motor.reset();carry={};pass={};}
        auto p=plan(f);
        bool disrupted=pressure.update(f,1);
        int expert=gate.choose(f,disrupted,FLY_FIXED_EXPERT);
        // Keep track of concessions and restart ownership even when another
        // expert plays, so a late handover can still finish an equalizer.
        if(expert==0)carry.adjust(f,p);
        else {
            if(f.my!=f.opp){Plan unused=p;carry.adjust(f,unused);}
            if(expert==1)pass.adjust(f,p);
        }
        std::array<float,MotorCircuit::WIDTH> activity{};
        motor.step(motor_sensors(f,p),activity);
        const auto a=motor_readout(activity,false);
        return {a[0],a[1],p.kx,p.ky,p.msg};
    }
};
