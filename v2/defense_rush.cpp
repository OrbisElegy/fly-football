#define DEFENSE_RECOVER_LIBRARY
#include "defense_recover.cpp"
int main(int argc,char**argv) {
    if(argc!=5)return 2;
    int first=std::atoi(argv[1]),n=std::atoi(argv[2]),speed=std::atoi(argv[3]);
    std::ofstream out(argv[4]);
    for(int k=0;k<n;++k) {
        int seed=first+k;
        soccer::Game g(soccer::Config{},seed,0);std::array<Trial,2> ateam{};
        while(!g.over && g.t<17 && ateam[0].escape<0) {
            std::array<soccer::Action,4>a;
            for(int j=0;j<4;++j)a[j]=j<2?ateam[j].act(g.observe(j),560):astra_action(g,j);
            g.step(a.data());
        }
        if(ateam[0].escape<0)continue;
        std::array<int,2> diff{};
        for(int variant:{0,1}) {
            soccer::Game match(soccer::Config{},seed,0);std::array<Trial,2> ours{};
            while(!match.over) {
                std::array<soccer::Action,4>a;
                for(int j=0;j<4;++j)a[j]=j<2?ours[j].act(match.observe(j),variant?speed:0):astra_action(match,j);
                match.step(a.data());
            }
            diff[variant]=int(match.score[0]-match.score[1]);
        }
        out<<seed<<","<<ateam[0].escape<<","<<diff[0]<<","<<diff[1]<<std::endl;
    }
}
