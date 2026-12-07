// Offline upper bound for a teacher-guided defensive movement study.
#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 1538
#define DEFENSE_SETTINGS {900,.18,0,.55,.45,1,4,10,0,1}
#include "lab.cpp"

int main(int argc,char** argv) {
    if(argc!=4)return 2;
    int seed=std::stoi(argv[1]),count=std::stoi(argv[2]),variant=std::stoi(argv[3]);
    std::cout<<"seed,side,for,against\n";
    for(int i=0;i<count;++i)for(int side:{0,1}) {
        soccer::Game g(soccer::Config{},seed+i,0);
        Candidate own[2];
        while(!g.over) {
            soccer::Action a[4];
            for(int j=0;j<4;++j) {
                auto expert=astra_action(g,j);
                if(j/2!=side) {a[j]=expert;continue;}
                const auto o=g.observe(j);
                const auto& me=o.pl[0];
                auto dist=[&](int k){auto& b=o.pl[k];return std::hypot(b.x-o.bx,b.y-o.by);};
                bool danger=std::min(dist(2),dist(3))<std::min(dist(0),dist(1))+(variant&1?620:120);
                Plan guide{me.x+4.*me.vx+expert.ax*15.,me.y+4.*me.vy+expert.ay*15.,0,0,0};
                int mask=2+((variant&4)?131072:0);
                if((variant&8)&&o.my_score<o.opp_score) mask|=1024;
                a[j]=own[j%2].act(o,mask,(danger||(variant&2))?&guide:nullptr);
                if((variant&16)&&o.my_score<o.opp_score) {
                    a[j].kx=expert.kx;a[j].ky=expert.ky;
                }
            }
            g.step(a);
        }
        std::cout<<seed+i<<','<<(side?'B':'A')<<','<<g.score[side]<<','<<g.score[1-side]<<std::endl;
    }
}
