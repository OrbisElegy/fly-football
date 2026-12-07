#pragma once
namespace fly_move {
constexpr int waypoint_inputs=112;
using WaypointFeatures=std::array<float,waypoint_inputs>;
struct WaypointObservation {
    WaypointFeatures x{};
    float mirror;
    WaypointObservation(const Frame& f,const Race& r, int kx,int ky,int owner) {
        // Stable orientation around the pitch centre; channel order is ego, mate,
        // then the opponents. Both dimensions stay in the player's attack frame.
        mirror=f.by<4000?-1.f:1.f;
        int n=0;
        auto put=[&](double a){x[n++]=std::clamp(float(a),-4.f,4.f);};
        put(f.idx);put(f.left/1200.);put(std::clamp(f.my-f.opp,-3,3)/3.);
        put((f.bx-6000)/6000);put((f.by-4000)/4000*mirror);put(f.bvx/800);put(f.bvy/800*mirror);
        put(kx/800.);put(ky/800.*mirror);put(owner);
        const auto& me=f.p[0];
        for(int j=0;j<4;++j) {
            auto& b=f.p[j];double dx=f.bx-b.x,dy=f.by-b.y,d=std::hypot(dx,dy);
            put((b.x-6000)/6000);put((b.y-4000)/4000*mirror);
            put(b.vx/360);put(b.vy/360*mirror);put(b.cd/6.);put(d/6000);
            put(dx/std::max(1.,d));put(dy/std::max(1.,d)*mirror);
            put((b.x-me.x)/4500);put((b.y-me.y)/3500*mirror);
            put((b.vx-me.vx)/500);put((b.vy-me.vy)/500*mirror);
        }
        field::Path after;
        field::trajectory(f,kx||ky?kx:int(f.bvx),kx||ky?ky:int(f.bvy),after);
        const auto reach=field::reach_table(f);
        int mine_ear=owner==1?6:me.cd;
        for(int j=0;j<4;++j) {
            const auto& b=f.p[j];int earliest=j==0?mine_ear:(j==1&&owner==-1?6:b.cd);
            int t=field::arrival(after,reach[j],earliest);
            const auto& point=after[std::min(t,int(after.size())-1)];
            const double span=field::geo.coast[std::clamp(t,1,field::horizon)];
            const double dx=point.x-b.x-b.vx*span, dy=point.y-b.y-b.vy*span;
            const double dist=std::max(1.,std::hypot(dx,dy));
            put(std::min(40,t)/32.);put(dx/dist);put(dy/dist*mirror);
            put((point.x-6000)/6000.);put((point.y-4000)/4000.*mirror);
        }
        for(int t:{2,5,9,15}) {
            const auto& b=after[std::min(t,int(after.size())-1)];
            put((b.x-me.x)/2800.);put((b.y-me.y)/2800.*mirror);
            put(b.vx/800.);put(b.vy/800.*mirror);
        }
        put(r.goal);put(std::clamp(r.enemy_t-r.friend_t,-15,15)/15.);
        put(r.friend_best==f.idx);put((r.rx-6000)/6000);put((r.ry-4000)/4000*mirror);
        for(int mode:{1,3,4,5,6,7}) {
            Plan p{};apply(f,r,p,mode);
            const double dx=p.tx-me.x-4*me.vx,dy=p.ty-me.y-4*me.vy;
            const double d=std::max(150.,std::hypot(dx,dy));
            put(dx/d);put(dy/d*mirror);
        }
        put(std::hypot(f.bvx,f.bvy)/800.);
    }
};
}
