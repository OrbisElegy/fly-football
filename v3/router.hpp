#pragma once
// Both seats see these quantities in the same attacking coordinates. The two
// opposing positions are sorted by distance to the ball, independently of seat.
struct StyleGate {
    static constexpr int probe_ticks=24, features=8, experts=3;
    using Context=std::array<double,features>;
    Context opening{}, recent{};
    std::array<double,experts> prior{}, feedback{};
    int selected=0, since=0, last_my=0, last_opp=0, nearest_ticks=0;
    double start_x=6000.;
    bool own_start=false;

    static Context observe(const Frame& f) {
        auto distance=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        int a=distance(2)<=distance(3)?2:3,b=5-a;
        const auto& front=f.p[a];const auto& cover=f.p[b];
        return {std::min(distance(a)/4000.,1.5),std::min(distance(b)/6000.,1.5),
                (front.x-f.bx)/5000.,(cover.x-f.bx)/6000.,
                (front.vx*(f.bx-front.x)+front.vy*(f.by-front.y))/(320.*std::max(1.,distance(a))),
                (cover.vx*(f.bx-cover.x)+cover.vy*(f.by-cover.y))/(320.*std::max(1.,distance(b))),
                std::abs(cover.y-front.y)/4500.,std::hypot(f.bvx,f.bvy)/800.};
    }

    int choose(const Frame& f,bool disrupted,int forced) {
        if(f.t==0){*this={};own_start=f.p[f.idx].x==5500;}
        auto x=observe(f);
        for(int i=0;i<features;++i) {
            if(f.t<probe_ticks)opening[i]+=x[i]/probe_ticks;
            recent[i]=f.t==0?x[i]:recent[i]+.045*(x[i]-recent[i]);
        }
        if(f.t<probe_ticks)return 0;
        if(forced>=0)return forced;
        if(f.t==probe_ticks) {
            prior=predict(opening,own_start);
            last_my=f.my;last_opp=f.opp;start_x=f.bx;
        }
        const bool goal=f.my!=last_my||f.opp!=last_opp;
        if(goal) {
            feedback[selected]=std::clamp(.72*feedback[selected]+.38*((f.my-last_my)-(f.opp-last_opp)),-.85,.85);
            last_my=f.my;last_opp=f.opp;
        }
        nearest_ticks=recent[0]<.22 ? nearest_ticks+1:0;
        if(f.t!=probe_ticks && !goal && f.t-since<75)return selected;
        if(f.t!=probe_ticks && !goal && (f.t%12 || (std::hypot(f.bvx,f.bvy)>420. && f.t-since<200)))return selected;
        auto values=prior;
        for(int i=0;i<experts;++i)values[i]+=feedback[i];
        // Preserve a successful carry through the finish. When two consecutive
        // possessions are broken early, the off-ball game and passing gain priority.
        bool holding=f.bx>10200 && std::min(f.by,8000.-f.by)<3200 && recent[0]>.21;
        if(selected==0&&holding&&f.my+1>=f.opp)values[0]+=.70;
        if(disrupted){values[0]-=.58;values[1]+=.15;}
        if(f.opp-f.my>=2){values[0]-=.50;values[1]+=.12;}
        if(f.t-since>150&&nearest_ticks>85&&f.bx<start_x-1200)values[selected]-=.25;
        int best=int(std::max_element(values.begin(),values.end())-values.begin());
        if(f.t==probe_ticks || (best!=selected&&values[best]>values[selected]+.14)) {
            selected=best;since=f.t;start_x=f.bx;nearest_ticks=0;
        }
        return selected;
    }
    static std::array<double,experts> predict(const Context&,bool);
};
