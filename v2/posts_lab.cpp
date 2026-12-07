#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#define DEFENSE_SETTINGS {900,.18,0,.55,.45,1,4,10,0,1}
#include "lab.cpp"
#include "posts.hpp"
int main(int argc,char**argv) {
    if(argc!=4)return 2;
    int start=std::stoi(argv[1]),n=std::stoi(argv[2]),mode=std::stoi(argv[3]);
    std::cout<<"seed,side,for,against\n";
    for(int i=0;i<n;++i)for(int side:{0,1}) {
        soccer::Game g(soccer::Config{},start+i,0);
        Candidate c[2];Posts posts[2];
        while(!g.over){
            soccer::Action a[4];
            for(int j=0;j<4;++j) if(j/2==side) {
                auto o=g.observe(j);auto f=to_frame(o);auto p=plan(f);
                posts[j%2].adjust(f,p,mode);
                a[j]=c[j%2].act(o,2,&p);
            } else a[j]=astra_action(g,j);
            g.step(a);
        }
        std::cout<<start+i<<','<<(side?'B':'A')<<','<<g.score[side]<<','<<g.score[1-side]<<std::endl;
    }
}
