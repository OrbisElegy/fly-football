#pragma once
#include "../src/controller.hpp"

#ifndef V2_COMPONENT_MASK
#define V2_COMPONENT_MASK 4525695
#endif
#if (V2_COMPONENT_MASK & 1) && __has_include("opening.hpp")
#include "opening.hpp"
#else
struct Opening { void adjust(const Frame&,Plan&) {} };
#endif
#if (V2_COMPONENT_MASK & 2) && __has_include("defense.hpp")
#include "defense.hpp"
#else
struct Defense { void adjust(const Frame&,Plan&) {} };
#endif
#if (V2_COMPONENT_MASK & 4) && __has_include("attack.hpp")
#include "attack.hpp"
#else
struct Attack { void adjust(const Frame&,Plan&) {} };
#endif
#if (V2_COMPONENT_MASK & 104) && __has_include("policy.hpp")
#include "policy.hpp"
#else
struct Policy { void adjust(const Frame&,Plan&) {} };
#endif
#if (V2_COMPONENT_MASK & 16) && __has_include("movement.hpp")
#include "movement.hpp"
#else
struct Movement { void adjust(const Frame&,Plan&) {} };
#endif

inline Frame to_frame(const soccer::Obs& o) {
    Frame f{};
    f.idx=o.idx; f.t=int(o.t); f.left=int(o.left);
    f.my=int(o.my_score); f.opp=int(o.opp_score); f.msg=int(o.mate_msg);
    f.bx=double(o.bx); f.by=double(o.by); f.bvx=double(o.bvx); f.bvy=double(o.bvy);
    for(int i=0;i<4;++i) {
        const auto& b=o.pl[i];
        f.p[i]={double(b.x),double(b.y),double(b.vx),double(b.vy),int(b.cd)};
    }
    return f;
}
#if (V2_COMPONENT_MASK & 96) && __has_include("rollout.hpp")
#include "rollout.hpp"
#else
struct Rollout { void adjust(const Frame&,Plan&) {} };
#endif
#if (V2_COMPONENT_MASK & 64) && __has_include("mentor.hpp")
#include "mentor.hpp"
#else
struct Mentor { void adjust(const Frame&,Plan&) {} };
#endif
#if (V2_COMPONENT_MASK & 512) && __has_include("setpiece_book.inc")
#include "setpiece.hpp"
#include "setpiece_book.inc"
inline void setpiece_kick(const Frame& f,Plan& p) {
    if(f.idx!=0 || !setpiece::ready(f)) return;
    auto x=setpiece::features(f);
    int index=0;
    for(int i=0;i<3;++i) {
        int b=int(std::lround((x[i]+1.)*(setpiece::bins-1)/2.));
        index=index*setpiece::bins+std::clamp(b,0,setpiece::bins-1);
    }
    auto word=unsigned(setpiece::book[index/2])-0x4e00u;
    auto k=setpiece::kick(f,(word>>(7*(index%2)))&127);
    p.kx=k[0];p.ky=k[1];
}
#else
inline void setpiece_kick(const Frame&,Plan&) {}
#endif
#if (V2_COMPONENT_MASK & 1024) && __has_include("pass_search.inc")
#include "pass_module.hpp"
#else
struct PassModule {void adjust(const Frame&,Plan&){}};
#endif
#if (V2_COMPONENT_MASK & 2048)
#include "contain.hpp"
#else
struct Contain {void adjust(const Frame&,Plan&,int){}};
#endif
#if (V2_COMPONENT_MASK & 65536) && __has_include("movement_carriage.hpp")
#include "movement_carriage.hpp"
#else
struct Carriage {void adjust(const Frame&,Plan&){}};
#endif
#if (V2_COMPONENT_MASK & 262144) && __has_include("release_weights.inc")
#include "distilled.hpp"
#else
struct Distilled {void adjust(const Frame&,Plan&,int){}};
#endif
#if (V2_COMPONENT_MASK & 4194304) && __has_include("pressing_weights.inc")
#include "learned_press.hpp"
#else
struct LearnedPress {void adjust(const Frame&,Plan&){}};
#endif

struct Candidate {
    MotorCircuit circuit{};
    Opening opening{};
    Defense defense{};
    Attack attack{};
    Policy policy{};
    Movement movement{};
    Rollout rollout{};
    Mentor mentor{};
    PassModule passes{};
    Contain contain{};
    Carriage carriage{};
    Distilled distilled{};
    LearnedPress learned_press{};

    soccer::Action act(const soccer::Obs& o,int mask,const Plan* intercept=nullptr) {
        auto f=to_frame(o);
        // Chase a deficit with the release planner and learned set plays. When the
        // score is level, the team can protect possession and wait for its run.
        if(mask&131072) {
            if(f.my<f.opp) mask|=1536;
            else mask&=~1536;
        }
        Plan p=plan(f);
        if(mask&8) policy.adjust(f,p);
        if(mask&32) rollout.adjust(f,p);
        if(mask&64) mentor.adjust(f,p);
        if(mask&4) attack.adjust(f,p);
        if(mask&16) movement.adjust(f,p);
        if(mask&1024) passes.adjust(f,p);
        if(mask&262144) distilled.adjust(f,p,(mask>>19)&7);
        if(mask&2048) contain.adjust(f,p,(mask>>12)&15);
        if(mask&4194304) learned_press.adjust(f,p);
        if(intercept){p.tx=intercept->tx;p.ty=intercept->ty;}
        if(mask&65536) carriage.adjust(f,p);
        if(mask&2) defense.adjust(f,p);
        if(mask&1) opening.adjust(f,p);
        if(mask&512) setpiece_kick(f,p);
        if(o.t==0) circuit.reset();
        std::array<float,MotorCircuit::WIDTH> features{};
        circuit.step(motor_sensors(f,p),features);
        auto a=motor_readout(features,false);
        return {a[0],a[1],p.kx,p.ky,p.msg};
    }
};
