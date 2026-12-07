// Branch a sampled match state into joint target plans. The real opponent is
// only linked into this offline data generator.
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "movement.hpp"
#include <algorithm>
#include <array>
#include <fstream>
#include <random>
#include <vector>

namespace {
using Vec=std::array<float,fly_move::inputs>;
struct Runner {
    MotorCircuit net;
    soccer::Action act(const soccer::Obs& o,int strategy) {
        const auto f=to_frame(o);
        auto p=plan(f);
        if(strategy) {
            const fly_move::Race r(f);
            fly_move::apply(f,r,p,strategy);
        }
        if(!o.t) net.reset();
        std::array<float,MotorCircuit::WIDTH> channels{};
        net.step(motor_sensors(f,p),channels);
        const auto a=motor_readout(channels,false);
        return {a[0],a[1],p.kx,p.ky,p.msg};
    }
};
void step(soccer::Game& g,std::array<Runner,2>& agents,int side,int action) {
    std::array<soccer::Action,4> actions{};
    for(int j=0;j<4;++j)
        actions[j]= j/2==side ? agents[j%2].act(g.observe(j),action) : astra_action(g,j);
    g.step(actions.data());
}
Vec obs(const soccer::Game& g,int side) {
    auto f=to_frame(g.observe(2*side));
    fly_move::Race r(f);
    return fly_move::features(f,r);
}
template<typename T> void store(std::ofstream& out,const T& v) {
    out.write(reinterpret_cast<const char*>(&v),sizeof(v));
}
struct Leaf { Vec x; float goal; float fraction; };
struct Test { Vec x; std::array<Leaf,fly_move::options> leaves; };
struct Sequence { Vec x; float next; };

void sample(int seed,int side,int sample_each,int horizon,std::ofstream& forks,std::ofstream& tape) {
    soccer::Game game(soccer::Config{},seed,0);
    std::array<Runner,2> players;
    std::mt19937 rng(seed*39u+side);
    int tick=int(rng()%sample_each),choice=0,replace=0;
    std::vector<Sequence> seq(1200);
    std::vector<int> scored(1200);
    while(!game.over) {
        int now=int(game.t),before=int(game.score[side]-game.score[1-side]);
        seq[now].x=obs(game,side);
        if(now==tick) {
            Test batch;
            batch.x=seq[now].x;
            for(int c=0;c<fly_move::options;++c) {
                soccer::Game trial=game;
                auto runners=players;
                int end=std::min(1200,now+horizon);
                while(trial.t<end && int(trial.score[side]-trial.score[1-side])==before)
                    step(trial,runners,side,trial.t-now<12?c:0);
                auto& leaf=batch.leaves[c];
                leaf.x=obs(trial,side);
                leaf.goal=float(trial.score[side]-trial.score[1-side]-before);
                leaf.fraction=float(trial.t-now)/horizon;
            }
            store(forks,batch);
            tick+=sample_each+int(rng()%std::max(1,sample_each/3))-sample_each/6;
        }
        if(now>=replace) {
            choice=rng()%3==0?0:int(rng()%fly_move::options);
            replace=now+10+int(rng()%32);
        }
        step(game,players,side,choice);
        scored[now]=int(game.score[side]-game.score[1-side])-before;
    }
    float future=0;
    for(int i=1199;i>=0;--i) {
        future=scored[i]?float(scored[i]):future*.987f;
        seq[i].next=future;
    }
    for(int i=0;i<1200;i+=2) store(tape,seq[i]);
}
}
int main(int argc,char** argv) {
    if(argc!=6)return 2;
    const int first=std::stoi(argv[1]),n=std::stoi(argv[2]),interval=std::stoi(argv[3]),length=std::stoi(argv[4]);
    const std::string name=argv[5];
    std::ofstream forks(name+".fork",std::ios::binary),tape(name+".tape",std::ios::binary);
    for(int i=0;i<n;++i)sample(first+i,(first+i)%2,interval,length,forks,tape);
    return forks.flush()&&tape.flush()?0:1;
}
