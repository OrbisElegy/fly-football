#pragma once
#include "../v2/defense_perimeter.hpp"

// The default match policy uses the same perception-to-movement circuit as V1.
// Each process owns one copy of this state and sees only its legal observations.
struct PerimeterPlayer {
    MotorCircuit motor{};
    DefensePerimeter level_play{},equalizer{};
    int restart_score=-1;
    bool rebuilding=false;

    soccer::Action act(const Frame& f,int early=0,int press=0,const Plan* alternative=nullptr) {
        if(f.t==0){motor.reset();level_play={};equalizer={};restart_score=-1;rebuilding=false;}
        auto p=plan(f);
        if(press&&alternative){p.tx=alternative->tx;p.ty=alternative->ty;}
        if(f.my>=f.opp) {
            rebuilding=false;restart_score=-1;
            bool advance=f.my==f.opp;
            level_play.adjust(f,p,advance,advance&&f.left<=8);
        } else if(f.opp==f.my+1) {
            const auto& striker=f.p[f.idx];
            bool own_restart=f.bx==6000&&f.bvx==0&&f.bvy==0&&striker.x==5500&&striker.y==f.by;
            if(own_restart&&restart_score!=f.my+f.opp) {
                rebuilding=true;restart_score=f.my+f.opp;equalizer={};
            }
            if(rebuilding) {
                bool shoot=f.left<=8 || (early>0&&f.left>early&&f.bx>11400);
                equalizer.adjust(f,p,true,shoot);
            }
        } else {
            rebuilding=false;restart_score=-1;
        }
        std::array<float,MotorCircuit::WIDTH> activity{};
        motor.step(motor_sensors(f,p),activity);
        auto a=motor_readout(activity,false);
        return {a[0],a[1],p.kx,p.ky,p.msg};
    }
};
