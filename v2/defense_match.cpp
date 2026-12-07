#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#include "lab.cpp"
int main(int argc,char**argv) {
    if(argc!=4)return 2;
    int first=std::atoi(argv[1]),n=std::atoi(argv[2]),side=std::atoi(argv[3]);
    for(int seed=first;seed<first+n;++seed) {
        soccer::Game g(soccer::Config{},seed,0);std::array<Candidate,2> team{};
        int final_x=0,final_y=0;
        while(!g.over) {
            if(g.t==1159){final_x=g.bx;final_y=g.by;}
            std::array<soccer::Action,4>a;
            for(int i=0;i<4;++i)a[i]=i/2==side?team[i%2].act(g.observe(i),2):astra_action(g,i);
            g.step(a.data());
        }
        std::cout<<seed<<","<<side<<","<<g.score[side]<<","<<g.score[1-side]<<","<<final_x<<","<<final_y<<std::endl;
    }
}
