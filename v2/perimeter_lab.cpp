#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 4194304
#include "lab.cpp"
#include "../src/perimeter_match.hpp"
#include "recovery.hpp"
#include "posts.hpp"
#if __has_include("pressing_weights.inc")
#include "learned_press.hpp"
#endif
int main(int argc,char** argv){
    if(argc!=4)return 2;
    int first=std::stoi(argv[1]),n=std::stoi(argv[2]),mode=std::stoi(argv[3]);
    std::cout<<"seed,side,for,against\n";
    for(int i=0;i<n;++i)for(int side:{0,1}) {
        soccer::Game g(soccer::Config{},first+i,0);
        PerimeterPlayer players[2];
        Posts posts[2];
#if __has_include("pressing_weights.inc")
        LearnedPress pressers[2];
#endif
        int start=-1;double sy=0;
        while(!g.over){
            soccer::Action actions[4];
            for(int j=0;j<4;++j){
                if(j/2!=side){actions[j]=astra_action(g,j);continue;}
                auto f=to_frame(g.observe(j));
                auto p=plan(f);
                const auto& front=f.p[f.idx];
                if(f.bx==6000&&!f.bvx&&!f.bvy&&!front.vx&&!front.vy&&f.p[f.idx^1].x==2000)
                    start=front.x==4500?f.t:-1;
                if(start>=0&&f.t==start+1)sy=recovery::sign(f);
                int v=mode%256;
                if(v>0&&v<=64&&start>=0&&f.my==f.opp&&f.t>start) recovery::steer(f,p,v,f.t-start-1,sy);
                else if(v>=65&&v<=128)posts[j%2].adjust(f,p,v-65);
#if __has_include("pressing_weights.inc")
                else if(v==129)pressers[j%2].adjust(f,p);
#endif
                auto a=players[j%2].act(f,mode/256,v,&p);
                actions[j]=a;
            }
            g.step(actions);
        }
        std::cout<<first+i<<','<<(side?'B':'A')<<','<<g.score[side]<<','<<g.score[1-side]<<std::endl;
    }
}
