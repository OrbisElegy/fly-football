#define DEFENSE_RECOVER_LIBRARY
#include "defense_recover.cpp"
int main(int argc,char**argv) {
    int first=std::atoi(argv[1]),n=std::atoi(argv[2]),checks=0,goals=0;
    for(int k=0;k<n;++k) {
        soccer::Game g(soccer::Config{},first+k,0);std::array<Trial,2> team{};
        while(!g.over) {
            std::array<soccer::Action,4>a;
            for(int j=0;j<4;++j)a[j]=j<2?team[j].act(g.observe(j),0):astra_action(g,j);
            if(DefensePerimeter::immediate_goal(to_frame(g.observe(0)))) {
                auto fork=g;auto shot=a;
                for(int j=0;j<2;++j) {
                    auto component=team[j].perimeter;auto f=to_frame(g.observe(j));Plan p{};
                    component.adjust(f,p,true,true);shot[j].kx=p.kx;shot[j].ky=p.ky;
                }
                ++checks;if(fork.step(shot.data())==0)++goals;
            }
            g.step(a.data());
        }
    }
    std::cout<<checks<<" "<<goals<<std::endl;
    return checks>0 && checks==goals?0:1;
}
