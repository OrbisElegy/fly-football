#include "../src/field.inc"
#include "radio.hpp"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::string header;
    for(int i=0;i<7;++i)if(!std::getline(std::cin,header))return 1;
    Frame f{};
    std::istringstream(header)>>f.idx;
    TeamRadio radio;
    while(std::cin>>f.t>>f.left>>f.my>>f.opp>>f.msg>>f.bx>>f.by>>f.bvx>>f.bvy) {
        for(auto& p:f.p)std::cin>>p.x>>p.y>>p.vx>>p.vy>>p.cd;
#ifdef RADIO_OPPONENT
        if(!f.t)std::fprintf(stderr,"opponent-only diagnostic\n");
        std::cout<<"0 0 0 0 "<<240+f.idx<<std::endl;
#else
        // Deliberately disagree, then watch the signed movement of player 1.
        int nominated=f.idx==0?int(f.t<8):int(f.t>=8);
        bool specialist=f.t<20;
        int lead=radio.role(f,specialist,nominated);
        Plan p{};
        p.msg=f.t==8 || !specialist?167:0;
        radio.finish(f,p,specialist?5:2);
        if(f.t<4)std::fprintf(stderr,"probe t=%d rx=%d\n",f.t,f.msg);
        std::cout<<(f.idx==lead?40:-40)<<" 0 0 0 "<<p.msg<<std::endl;
#endif
    }
}
