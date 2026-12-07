// Learn future positions from public finalist match trajectories. Only this
// offline simulator references the reference player's source.
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "movement_waypoint.hpp"
#include <random>
namespace {
struct Row { fly_move::WaypointFeatures x;float y[8]; };
struct Step { std::array<double,4> x{}, y{}; int total=0; };
struct Observation {
    fly_move::WaypointFeatures x;
    double px,py,vx,vy,mirror;
    int tick,seat,side;
};
void episode(int seed,int stride,std::ofstream& out) {
    soccer::Game game(soccer::Config{},seed,0);
    std::array<Candidate,2> players{};
    int side=seed%2;
    // One quarter mirror finalist self-play; the others see independently
    // generated tactical alternatives and the FlyWire program.
    bool selfplay=seed%4==0;
    std::vector<Step> tape(1201);std::vector<Observation> observed;
    std::mt19937 rng(seed+14111);
    int strategy=0,next=0;
    while(!game.over) {
        const int t=int(game.t);
        if(t>=next) {next=t+8+int(rng()%22);strategy=seed%5<2?0:int(rng()%fly_move::options);}
        auto& st=tape[t];st.total=int(game.score[0]+game.score[1]);
        for(int j=0;j<4;++j) {st.x[j]=game.px[j];st.y[j]=game.py[j];}
        std::array<soccer::Action,4> act{};
        for(int j=0;j<4;++j) {
            if(selfplay || j/2==side) act[j]=astra_action(game,j);
            else {
                auto f=to_frame(game.observe(j));auto p=plan(f);
                if(strategy) {const fly_move::Race r(f);fly_move::apply(f,r,p,strategy);}
                auto& runner=players[j%2];if(t==0)runner.circuit.reset();
                std::array<float,MotorCircuit::WIDTH> channels{};
                runner.circuit.step(motor_sensors(f,p),channels);
                auto a=motor_readout(channels,false);
                act[j]={a[0],a[1],p.kx,p.ky,p.msg};
            }
        }
        if(t%stride==seed%stride && t+12<1200) {
            for(int j=0;j<4;++j) {
                if(!selfplay && j/2!=side)continue;
                auto f=to_frame(game.observe(j));int owner=0,kx=0,ky=0;
                for(int k:{j^1,j}) if(act[k].kx||act[k].ky) {
                    owner=k==j?1:-1;
                    kx=int(act[k].kx);ky=int(act[k].ky);
                }
                // Forecaster can run before a team-mate sends his next choice.
                // Drop half the declared teammate releases at training time.
                if(owner==-1 && rng()%2==0) {owner=kx=ky=0;}
                fly_move::Race r(f);fly_move::WaypointObservation ob(f,r,kx,ky,owner);
                observed.push_back({ob.x,f.p[0].x,f.p[0].y,f.p[0].vx,f.p[0].vy,ob.mirror,t,j,j/2});
            }
        }
        game.step(act.data());
    }
    for(const auto& o:observed) {
        if(tape[o.tick+12].total!=tape[o.tick].total)continue;
        Row r{};r.x=o.x;
        int n=0;
        for(int dt:{2,4,7,12}) {
            const auto& st=tape[o.tick+dt];double x=o.side?12000.-st.x[o.seat]:st.x[o.seat];
            const double dy=st.y[o.seat]-o.py-o.vy*field::geo.coast[dt];
            const double dx=x-o.px-o.vx*field::geo.coast[dt];
            r.y[n++]=float(std::clamp(dx/field::geo.radius[dt],-1.4,1.4));
            r.y[n++]=float(std::clamp(dy/field::geo.radius[dt]*o.mirror,-1.4,1.4));
        }
        out.write(reinterpret_cast<const char*>(&r),sizeof(r));
    }
}
}
int main(int argc,char** argv){
    if(argc!=5)return 2;
    int start=std::stoi(argv[1]),count=std::stoi(argv[2]),stride=std::stoi(argv[3]);
    std::ofstream out(argv[4],std::ios::binary);
    for(int i=0;i<count;++i)episode(start+i,stride,out);
    return out.flush()?0:1;
}
