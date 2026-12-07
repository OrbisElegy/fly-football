// Counterfactual teacher. Simulated opponent actions are only used in the lab.
#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#define DEFENSE_SETTINGS {900,.18,0,.55,.45,1,4,10,0,1}
#include "lab.cpp"
#include "foresee.hpp"

foresee::Path rollout_ball(soccer::Game game,int side) {
    foresee::Path path;
    auto start=game.score[0]+game.score[1];
    for(int t=1;t<=foresee::horizon;++t) {
        soccer::Action a[4];
        for(int j=0;j<4;++j) {
            if(j/2!=side){a[j]=astra_action(game,j);continue;}
            auto f=to_frame(game.observe(j));
            auto p=plan(f);
            auto m=teacher_move(f,p);
            a[j]={m[0],m[1],p.kx,p.ky,0};
        }
        game.step(a);
        if(game.score[0]+game.score[1]!=start)break;
        auto o=game.observe(2*side);
        double rival=std::min(std::hypot(o.pl[2].x-o.bx,o.pl[2].y-o.by),
                              std::hypot(o.pl[3].x-o.bx,o.pl[3].y-o.by));
        path.push_back({double(o.bx),double(o.by),rival,t,o.bx<1600});
        if(game.over)break;
    }
    return path;
}
int main(int argc,char** argv) {
    if(argc!=4)return 2;
    int seed=std::stoi(argv[1]),count=std::stoi(argv[2]),variant=std::stoi(argv[3]);
    std::cout<<"seed,side,for,against\n";
    for(int i=0;i<count;++i)for(int side:{0,1}) {
        soccer::Game g(soccer::Config{},seed+i,0);
        Candidate flyers[2];
        std::array<Plan,2> trg{};
        bool pursuing=side,valid=false;
        int next=0;
        while(!g.over) {
            auto f=to_frame(g.observe(2*side));
            bool reset=f.bx==6000&&!f.bvx&&!f.bvy&&!f.p[0].vx&&!f.p[0].vy&&f.p[1].x==2000;
            if(reset){pursuing=f.p[0].x==4500;next=g.t;valid=false;}
            if(f.my!=f.opp)pursuing=false;
            double enemy=std::min(std::hypot(f.bx-f.p[2].x,f.by-f.p[2].y),std::hypot(f.bx-f.p[3].x,f.by-f.p[3].y));
            for(int j=0;j<2;++j)if(!f.p[j].cd&&std::hypot(f.bx-f.p[j].x,f.by-f.p[j].y)<=500&&enemy>550)pursuing=false;
            if(pursuing&&g.t>=next) {
                auto path=rollout_ball(g,side);
                valid=!path.empty();
                if(valid)trg=foresee::targets(f,path,variant);
                next=g.t+((variant&8)?2:5);
            }
            soccer::Action a[4];
            for(int j=0;j<4;++j)a[j]=(j/2==side)?flyers[j%2].act(g.observe(j),2,pursuing&&valid?&trg[j%2]:nullptr):astra_action(g,j);
            g.step(a);
        }
        std::cout<<seed+i<<','<<(side?'B':'A')<<','<<g.score[side]<<','<<g.score[1-side]<<std::endl;
    }
}
