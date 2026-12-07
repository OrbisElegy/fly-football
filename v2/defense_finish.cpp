// Counterfactual endings from a naturally held 0:0. This lab alone queries Astra.
#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#include "lab.cpp"
#include "shots.hpp"

using Team = std::array<Candidate,2>;
using Moves = std::array<soccer::Action,4>;
static Moves act(const soccer::Game& g, Team& c,int mask) {
    Moves a;
    for(int j=0;j<2;++j)a[j]=c[j].act(g.observe(j),mask);
    for(int j=2;j<4;++j)a[j]=astra_action(g,j);
    return a;
}
int main(int argc,char**argv) {
    if(argc!=5) return 2;
    int first=std::atoi(argv[1]), count=std::atoi(argv[2]), samples=std::atoi(argv[3]);
    std::ofstream output(argv[4],std::ios::binary);
    for(int seed=first;seed<first+count;++seed) {
        soccer::Game g(soccer::Config{},seed,0);
        Team c{};
        int chances=0,wins=0,losses=0; bool want_examples=std::getenv("D_EXAMPLES")!=nullptr;
        while(!g.over) {
            if(g.t>=1160 && (g.t-1160)%(32/samples)==0 && g.t<1192 && g.score[0]==g.score[1]) {
                int kicker=-1;
                for(int j=0;j<2;++j) {
                    if(!g.cd[j] && std::hypot(g.px[j]-g.bx,g.py[j]-g.by)<=500)kicker=j;
                    if(kicker>=0 && g.px[kicker]<g.bx)break;
                }
                if(kicker>=0) {
                    Frame f=to_frame(g.observe(kicker)); shots::Situation state(f);
                    auto menu=shots::menu(f); field::Path path;
                    for(int action=1;action<int(menu.size());++action) {
                        bool wing=std::getenv("D_WING")!=nullptr;
                        if(action>51) {
                            int angle=(action-52)/5, speed=(action-52)%5;
                            if(wing) {
                                if(speed!=0 && !(speed==2 && angle%2==0) && !(speed>=3 && angle%4==0))continue;
                            } else if(action%5!=2 || menu[action].x<0)continue;
                        }
                        const auto k=menu[action];const auto feat=state.encode(k,path);
                        soccer::Game future=g; Team team=c;
                        int before=g.t;
                        std::string events;
                        while(!future.over && g.score[0]==future.score[0] && g.score[1]==future.score[1]) {
                            auto a=act(future,team,0);
                            if(future.t==before) {
                                a[kicker].kx=k.x;a[kicker].ky=k.y;
                                a[kicker^1].kx=a[kicker^1].ky=0;
                            }
                            auto old=std::array<long long,4>{future.kicks[0],future.kicks[1],future.kicks[2],future.kicks[3]};
                            int x=future.bx, y=future.by;
                            future.step(a.data());
                            if(want_examples && wins<4)for(int j=0;j<4;++j)if(old[j]!=future.kicks[j])
                                events+=" ["+std::to_string(future.t-before)+"/"+std::to_string(j)+" "+std::to_string(x)+","+std::to_string(y)+" ->"+std::to_string(a[j].kx)+","+std::to_string(a[j].ky)+"]";
                        }
                        int result=(future.score[0]>g.score[0])-(future.score[1]>g.score[1]);
                        if(want_examples && result>0 && wins<4)std::cerr<<"goal "<<seed<<":"<<before<<" action "<<action<<" in "<<future.t-before<<events<<std::endl;
                        float head[6]={float(seed),float(before),float(action),float(k.x),float(k.y),float(result)};
                        output.write(reinterpret_cast<char*>(head),sizeof(head));
                        output.write(reinterpret_cast<const char*>(feat.data()),sizeof(feat));
                        ++chances;wins+=result>0;losses+=result<0;
                    }
                }
            }
            auto a=act(g,c,2);g.step(a.data());
        }
        std::cerr<<seed<<" "<<chances<<" "<<wins<<" "<<losses<<std::endl;
        output.flush();
    }
}
