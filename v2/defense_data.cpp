#define V2_COMPONENT_MASK 0
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "defense_features.hpp"
#include <random>
#include <fstream>

int main(int argc,char** argv) {
    if(argc!=5)return 2;
    const int seed=std::atoi(argv[1]),count=std::atoi(argv[2]),copies=std::atoi(argv[3]);
    if(seed<1000 || seed+count>20000)return 2;
    std::mt19937 gen(seed*4353u+71);
    std::normal_distribution<double> normal(0,1);
    std::uniform_real_distribution<double> rand(0,1);
    std::ofstream out(argv[4],std::ios::binary);
    std::uint64_t rows=0;
    for(int match=0;match<count;++match){
        soccer::Game g(soccer::Config{},seed+match,match%2);
        Candidate own[2];
        while(!g.over) {
            soccer::Action acts[4];
            for (int j=0;j<2;++j) acts[j]=own[j].act(g.observe(j),0);
            for (int e=2;e<4;++e) {
                acts[e]=astra_action(g,e);
                if(g.cd[e] || std::hypot(g.px[e]-g.bx,g.py[e]-g.by)>500.)continue;
                for(int a=0;a<=copies;++a) {
                    soccer::Game state=g;
                    if(a){
                        const double scale=a%6==0?1.7:a%3==0?.25:.8;
                        const bool kickoff=g.bx==6000 && g.bvx==0 && g.bvy==0;
                        if(kickoff && a%3!=0) {
                            state.by=std::clamp<soccer::i64>(g.by+std::lround(normal(gen)*360.),3400,4600);
                            state.py[e]=state.by;
                            for(int j=0;j<4;++j) if(j!=e) state.py[j]=std::clamp<soccer::i64>(g.py[j]+std::lround(normal(gen)*360.),3400,4600);
                        } else {
                            const int oldx=int(g.bx),oldy=int(g.by);
                            state.bx=std::clamp(oldx+int(normal(gen)*760*scale),170,11830);
                            state.by=std::clamp(oldy+int(normal(gen)*630*scale),170,7830);
                            const double angle=std::atan2(double(g.py[e]-g.by),double(g.px[e]-g.bx))+normal(gen)*.55*scale;
                            const double radius=std::clamp(std::hypot(g.py[e]-g.by,g.px[e]-g.bx)+normal(gen)*45*scale,240.,499.);
                            state.px[e]=std::clamp<int>(int(state.bx+radius*std::cos(angle)),300,11700);
                            state.py[e]=std::clamp<int>(int(state.by+radius*std::sin(angle)),300,7700);
                            if(std::hypot(state.px[e]-state.bx,state.py[e]-state.by)>500)continue;
                            for(int j=0;j<4;++j){
                                if(j!=e) {
                                    state.px[j]=std::clamp<int>(int(g.px[j]+(state.bx-oldx)*.35+normal(gen)*1000*scale),300,11700);
                                    state.py[j]=std::clamp<int>(int(g.py[j]+(state.by-oldy)*.35+normal(gen)*730*scale),300,7700);
                                }
                                state.pvx[j]=std::clamp<int>(int(g.pvx[j]+normal(gen)*100*scale),-355,355);
                                state.pvy[j]=std::clamp<int>(int(g.pvy[j]+normal(gen)*100*scale),-355,355);
                            }
                            state.bvx=std::clamp<int>(int(g.bvx+normal(gen)*85*scale),-790,790);
                            state.bvy=std::clamp<int>(int(g.bvy+normal(gen)*85*scale),-790,790);
                        }
                    }
                    soccer::Action action=a?astra_action(state,e):acts[e];
                    Frame f=to_frame(state.observe(0));
                    auto x=defense_forecast::inputs(f,e);
                    float head[3]={a?0.f:1.f,float(-action.kx/800.),float(defense_forecast::reflection(f,e)*action.ky/800.)};
                    out.write(reinterpret_cast<char*>(head),sizeof(head));
                    out.write(reinterpret_cast<char*>(x.data()),sizeof(x));
                    ++rows;
                }
            }
            g.step(acts);
        }
    }
    std::cout<<seed<<" "<<rows<<" rows"<<std::endl;
}
