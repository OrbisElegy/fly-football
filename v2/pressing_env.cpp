#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#define DEFENSE_SETTINGS {900,.18,0,.55,.45,1,4,10,0,1}
#include "lab.cpp"
#include "pressing.hpp"
#include <random>
#include <omp.h>
namespace {
struct Episode {
    std::mt19937 rng;
    soccer::Game g;
    std::array<Candidate,2> players{};
    int settled=0;
    explicit Episode(int seed):rng(seed){reset();}
    void reset(){g=soccer::Game(soccer::Config{},rng(),0);players={};settled=0;}
    void observe(float* out) {
        for(int j=0;j<2;++j){auto f=to_frame(g.observe(2+j));auto x=pressing::Scene(f).features();
            std::copy(x.begin(),x.end(),out+j*pressing::width);}
    }
    double potential()const{
        double ours=1e6,rival=1e6;
        for(int j=0;j<4;++j){double dx=g.px[j]+2*g.pvx[j]-g.bx-2*g.bvx,dy=g.py[j]+2*g.pvy[j]-g.by-2*g.bvy;
            auto& d=j<2?rival:ours;d=std::min(d,std::hypot(dx,dy));}
        return .17*std::tanh((rival-ours)/1150.)+.10*(1-g.bx/6000.);
    }
    void step(const int* options,float& reward,int& done,int& reason) {
        double initial=potential();reward=0;done=0;reason=0;
        for(int k=0;k<pressing::stride;++k){
            soccer::Action a[4];
            double d=1e6,e=1e6;
            for(int j=0;j<4;++j){double dd=std::hypot(g.bx-g.px[j],g.by-g.py[j]);
                if(j<2){a[j]=astra_action(g,j);e=std::min(e,dd);continue;}
                d=std::min(d,dd);
                auto o=g.observe(j);auto f=to_frame(o);
                Plan p=plan(f);pressing::Scene(f).position(p,options[j-2]);
                a[j]=players[j-2].act(o,2,&p);
            }
            settled=d<505&&e>535&&std::hypot(g.bvx,g.bvy)<35?settled+1:0;
            auto old=g.kicks[2]+g.kicks[3];
            g.step(a);
            if(g.kicks[2]+g.kicks[3]>old)reward+=.07f;
            if(g.score[0]||g.score[1]||settled>=12||g.t>=180){
                reason=g.score[0]?1:g.score[1]?2:settled>=12?3:4;
                reward+=reason==1?-1.f:reason==2?1.4f:reason==3?1.2f:.05f;
                done=1;break;
            }
        }
        reward+=float((done?0.:.99*potential())-initial);
        if(done)reset();
    }
};
std::vector<Episode> envs;
}
extern "C" {
void press_init(int batch,int threads,int seed){omp_set_num_threads(threads);envs.clear();envs.reserve(batch);
    for(int g=0;g<batch;++g) envs.emplace_back(seed+g*419);}
void press_observe(float* x){
    #pragma omp parallel for schedule(static)
    for(int i=0;i<int(envs.size());++i) envs[i].observe(x+i*2*pressing::width);}
void press_step(const int* a,float* r,int* d,int* reason,float* x){
    #pragma omp parallel for schedule(dynamic,2)
    for(int i=0;i<int(envs.size());++i){envs[i].step(a+2*i,r[i],d[i],reason[i]);envs[i].observe(x+i*2*pressing::width);}}
}
