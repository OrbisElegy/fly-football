#pragma once
// Transfer the existing two-player possession plan onto a natural restart
// following a one-goal deficit. The original score still goes to every other
// part of the player and to the simulated opponent.
struct CarriageHold {
    bool armed=false;
    int score=-1;
#if (V2_COMPONENT_MASK & 2)
    Defense shadow{};
    static bool open_finish(const Frame& f) {
        if(f.bx<11400.)return false;
        double side=f.by<4000.?1.:-1.;
        double depth=f.by<4000.?f.by:8000.-f.by;
        int ky=int(std::lround(std::max(0.,3020.-depth)));
        if(ky>=795)return false;
        int kx=int(std::floor(std::sqrt(799.*799.-ky*ky)));
        double x=f.bx+kx,y=f.by+side*ky;
        if(x<12030.)return false;
        bool ready=false;
        for(int j=0;j<4;++j) {
            auto& b=f.p[j];double here=std::hypot(f.bx-b.x,f.by-b.y);
            if(j<2 && !b.cd && here<=500.)ready=true;
            if(j>=2 && !b.cd && here<=520.)return false;
            if(std::hypot(x-b.x-b.vx,y-b.y-b.vy)<525.)return false;
        }
        return ready;
    }
    bool adjust(const Frame& f,Plan& p,int window,int early) {
        int gap=f.opp-f.my;
        if(gap!=1 || !f.t){armed=false;score=-1;return false;}
        bool restart=f.bx==6000 && !f.bvx && !f.bvy && !f.p[0].vx && !f.p[0].vy
                  && !f.p[1].vx && !f.p[1].vy;
        const auto& first=f.p[f.idx];
        if(restart && std::hypot(first.x-f.bx,first.y-f.by)<=500. && score!=f.my+f.opp) {
            armed=true;score=f.my+f.opp;shadow=Defense{};
        }
        if(!armed)return false;
        auto equivalent=f;equivalent.my=equivalent.opp;
        // First collect a secure ball, move up the board, then open the finish
        // window. A full new possession can still fit if the clock is long.
        bool early_finish=early>0 && f.left>early && open_finish(f);
        if(early_finish)equivalent.left=8;
        else equivalent.left=std::max(1,f.left-window+8);
        p=plan(equivalent);shadow.adjust(equivalent,p);
        return true;
    }
#else
    bool adjust(const Frame&,Plan&,int,int){return false;}
#endif
};
