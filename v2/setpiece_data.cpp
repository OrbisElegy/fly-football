#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 0
#include "lab.cpp"
#include "setpiece.hpp"
#include <cstdio>

int main(int argc,char** argv) {
    if(argc!=5) return 2;
    const int first=std::stoi(argv[1]),count=std::stoi(argv[2]),steps=std::stoi(argv[3]);
    std::ofstream out(argv[4],std::ios::binary);
    if(!out)return 3;
    for(int seed=first;seed<first+count;++seed) {
        soccer::Game start(soccer::Config{},seed,0);
        Frame f=to_frame(start.observe(0));
        auto x=setpiece::features(f);
        out.write(reinterpret_cast<char*>(x.data()),sizeof x);
        Candidate initial[2];
        soccer::Action opening[4];
        for(int j=0;j<4;++j) opening[j]=j<2?initial[j].act(start.observe(j),0):astra_action(start,j);
        for(int m=0;m<setpiece::offers;++m) {
            auto g=start;
            Candidate ours[2]={initial[0],initial[1]};
            auto k=setpiece::kick(f,m);
            opening[0].kx=k[0];opening[0].ky=k[1];
            g.step(opening);
            int us=0,them=0;
            while(!g.score[0]&&!g.score[1]&&g.t<steps) {
                soccer::Action a[4];
                for(int j=0;j<4;++j) {
                    a[j]=j<2?ours[j].act(g.observe(j),0):astra_action(g,j);
                    if(!g.cd[j] && (a[j].kx||a[j].ky) &&
                       std::hypot(g.bx-g.px[j],g.by-g.py[j])<=500)
                        (j<2?us:them)++;
                }
                g.step(a);
            }
            float outcome=float(g.score[0]-g.score[1]);
            float val=outcome*(1.18f-.002f*g.t);
            if(!outcome) val=float(.16*(g.bx/6000.-1.)+.05*std::clamp(us-them,-3,3));
            std::array<float,2> y{outcome,val};
            out.write(reinterpret_cast<char*>(y.data()),sizeof y);
        }
    }
    return !out;
}
