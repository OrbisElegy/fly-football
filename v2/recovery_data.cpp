#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#define DEFENSE_SETTINGS {900,.18,0,.55,.45,1,4,10,0,1}
#include "lab.cpp"
#include "recovery.hpp"

int main(int argc,char** argv) {
    if(argc!=4)return 2;
    int seed=std::stoi(argv[1]),count=std::stoi(argv[2]);
    std::ofstream out(argv[3],std::ios::binary);
    for(int i=0;i<count;++i) {
        soccer::Game start(soccer::Config{},seed+i,0);
        std::array<Candidate,2> first{};
        soccer::Action a[4];
        for(int j=0;j<4;++j)a[j]=j<2?astra_action(start,j):first[j%2].act(start.observe(j),2);
        start.step(a);
        auto begin=to_frame(start.observe(2));
        double s=recovery::sign(begin);
        auto x=recovery::features(begin,s);
        out.write(reinterpret_cast<char*>(x.data()),sizeof x);
        for(int m=0;m<recovery::count;++m) {
            auto g=start;auto team=first;
            int settled=0,own=0,enemy=0;
            while(g.t<140&&!g.score[0]&&!g.score[1]&&settled<20) {
                auto frame=to_frame(g.observe(2));
                double d=1e6,e=1e6;
                for(int j=0;j<4;++j){
                    double dist=std::hypot(g.px[j]-g.bx,g.py[j]-g.by);
                    auto& v=j<2?e:d;v=std::min(v,dist);
                    if(j>=2){
                        auto o=g.observe(j);auto f=to_frame(o);
                        Plan p=plan(f);
                        recovery::steer(f,p,m,g.t-1,s);
                        a[j]=team[j%2].act(o,2,m&&g.t<=43?&p:nullptr);
                    } else a[j]=astra_action(g,j);
                    if(!g.cd[j]&&dist<=500&&(a[j].kx||a[j].ky)) (j>=2?own:enemy)++;
                }
                settled=d<=503&&e>540&&std::hypot(g.bvx,g.bvy)<28?settled+1:0;
                g.step(a);
            }
            std::array<float,4> y{float(g.score[1]-g.score[0]),float(settled>=20),float(own),float(enemy)};
            out.write(reinterpret_cast<char*>(y.data()),sizeof y);
        }
    }
    return !out;
}
