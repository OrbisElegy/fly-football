#pragma once
#include "pass_search.inc"

struct PassModule {
    std::array<Body,4> previous{};
    int receiver=-1,until=-1;
    pass_search::V destination{};
    void adjust(const Frame& f,Plan& target) {
        namespace lib=pass_search;
        static const bool initialized=[] {lib::init();return true;}();
        (void)initialized;
        std::array<Body,4> current{};
        for(int i=0;i<4;++i) current[i]=f.p[i<2?i^f.idx:i];
        auto available=[&](int j) {
            return !current[j].cd&&std::hypot(current[j].x-f.bx,current[j].y-f.by)<=500;
        };
        if(f.t==0) {receiver=-1;until=-1;}
        if(!available(0)&&!available(1)) {
            if(f.idx==receiver&&f.t<=until&&!available(2)&&!available(3)) {
                int delay=std::clamp(until-f.t+1,1,25);
                const auto& me=f.p[0];
                target.tx=destination.x-(field::geo.coast[delay]-4)*me.vx;
                target.ty=destination.y-(field::geo.coast[delay]-4)*me.vy;
            }
            if(available(2)||available(3)) receiver=-1;
            previous=current;
            return;
        }
        for(int j=0;j<4;++j) {
            auto& q=current[j];
            lib::p[j]={{q.x,q.y},{q.vx,q.vy},q.cd};
            auto& prev=previous[j];
            lib::V a{q.x-prev.x-prev.vx,q.y-prev.y-prev.vy};
            lib::lastAccel[j]=(f.t>0&&a.sq()<43*43)?a:lib::V{};
        }
        previous=current;
        lib::remaining=f.left;lib::tick=f.t;lib::score=f.my;lib::against=f.opp;
        lib::idx=f.idx;lib::msg=f.msg;
        lib::ball={int(f.bx),int(f.by),int(f.bvx),int(f.bvy)};
        lib::kickoff=(f.bx==6000&&f.bvx==0&&f.bvy==0&&current[1].x==2000&&current[3].x==10000);
        lib::deadline=f.left<=40&&f.my<=f.opp;
        lib::simulatedTime=0;
        lib::urgency=f.my<f.opp?std::clamp((390.-f.left)/320.,0.,1.):0.;
        lib::protect=f.my>f.opp?std::clamp((760.-f.left)/600.+.28*(f.my-f.opp-1),0.,1.):0.;
        lib::rebuild_reach();
        int shooter=available(0)&&(!available(1)||current[0].x<=current[1].x)?0:1;
        auto proposal=lib::select_kick(shooter);
        receiver=proposal.receiver;
        until=f.t+proposal.receivingTime;
        destination=proposal.receivingPoint;
        if(shooter==f.idx) {
            target.kx=proposal.kick.x;target.ky=proposal.kick.y;
            target.tx=f.p[0].x+4*f.p[0].vx+15*proposal.run.x;
            target.ty=f.p[0].y+4*f.p[0].vy+15*proposal.run.y;
        } else {
            target.kx=target.ky=0;
            if(receiver==f.idx&&proposal.receivingTime>0) {
                auto delay=std::clamp(proposal.receivingTime,1,25);
                target.tx=destination.x-(field::geo.coast[delay]-4)*f.p[0].vx;
                target.ty=destination.y-(field::geo.coast[delay]-4)*f.p[0].vy;
            }
        }
    }
};
