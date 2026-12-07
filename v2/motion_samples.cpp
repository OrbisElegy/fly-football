#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "rival_motion.hpp"
#include <random>
int main(int argc,char** argv) {
    if(argc!=4) return 2;
    std::ofstream out(argv[3],std::ios::binary);
    for(int n=0;n<std::stoi(argv[2]);++n) {
        const int seed=std::stoi(argv[1])+n, side=seed%2;
        soccer::Game g(soccer::Config{},seed,0);
        std::array<Candidate,2> players{};
        std::mt19937 rng(seed+130978);
        while(!g.over) {
            std::array<soccer::Action,4> a;
            for(int j=0;j<4;++j) {
                auto o=g.observe(j);
                if(j/2!=side || seed%5==0) {
                    a[j]=astra_action(g,j);
                    if(rng()%4==0 || o.t==0) {
                        auto x=rival::features(o);
                        float y[2]={float(a[j].ax/40.),float(a[j].ay/40.*(o.by>4000?-1.:1.))};
                        out.write(reinterpret_cast<const char*>(x.data()),sizeof(x));
                        out.write(reinterpret_cast<const char*>(y),sizeof(y));
                    }
                }
                else a[j]=players[j%2].act(o,0);
            }
            g.step(a.data());
        }
    }
    return out.flush()?0:1;
}
