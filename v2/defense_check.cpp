#define V2_COMPONENT_MASK 0
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "defense_predict.hpp"
int main(int argc,char** argv){
    int num=argc>1?std::atoi(argv[1]):8;
    int n=0, hit=0, goals=0, ghit=0;double d1=0,d5=0,direct=0;
    for(int seed=7700;seed<7700+num;++seed){
        soccer::Game g(soccer::Config{},seed,seed%2);Candidate c[2];
        while(!g.over){
            soccer::Action a[4];
            for(int j=0;j<2;++j)a[j]=c[j].act(g.observe(j),0);
            for(int e=2;e<4;++e){
                a[e]=astra_action(g,e);
                if(g.cd[e]||std::hypot(g.px[e]-g.bx,g.py[e]-g.by)>500)continue;
                Frame f=to_frame(g.observe(0));auto pred=predict_opponent_kick(f,e);
                const auto err=[&](auto k){return std::hypot(k.kx+a[e].kx,k.ky-a[e].ky);};
                double mi=2000;for (auto p:pred)mi=std::min(mi,err(p));d5+=mi;
                double d=err(pred[0]);d1+=d;hit+=d<100;++n;
                double norm=std::max(1.,std::hypot(f.bx,4000.-f.by));
                direct+=std::hypot(-800*f.bx/norm+a[e].kx,800*(4000-f.by)/norm-a[e].ky);
                std::vector<soccer::BallPt> flight;int goal=soccer::predict_ball(g.cfg,g.bx,g.by,-a[e].kx,a[e].ky,36,flight);
                if(goal<0){++goals;ghit+=d<100;}
            }
            g.step(a);
        }
    }
    std::cout<<n<<" top1 "<<d1/n<<" top5 "<<d5/n<<" hit100 "<<double(hit)/n<<" direct "<<direct/n<<" goalbound "<<goals<<" goalhit100 "<<double(ghit)/goals<<"\n";
}
