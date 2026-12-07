// Offline counterfactual kick trials against the unmodified public finalist.
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "shots.hpp"
#include <random>
namespace {
struct Sample {
    std::array<float,shots::width> x;
    float goal,territory,possession;
};
float state_possession(const soccer::Game& g,int side) {
    Frame f=to_frame(g.observe(side*2));
    field::Path path;
    field::trajectory(f,int(f.bvx),int(f.bvy),path);
    auto reach=field::reach_table(f);
    int eta[4];
    for(int j=0;j<4;++j) eta[j]=field::arrival(path,reach[j],f.p[j].cd);
    return float(std::tanh((std::min(eta[2],eta[3])-std::min(eta[0],eta[1]))*.25));
}
void run_episode(int seed,int side,std::ofstream& out,int forks,int stride) {
    soccer::Game game(soccer::Config{},seed,0);
    std::array<Candidate,2> players{};
    std::mt19937 rng(seed*7351u+unsigned(side));
    int contacts=int(rng()%stride);
    while(!game.over) {
        std::array<soccer::Action,4> actions{};
        for(int j=0;j<4;++j)
            actions[j]=j/2==side?players[j%2].act(game.observe(j),0):astra_action(game,j);
        for(int slot=0;slot<2;++slot) {
            const int seat=2*side+slot;
            auto o=game.observe(seat);
            if(o.pl[0].cd||std::hypot(double(o.pl[0].x-o.bx),double(o.pl[0].y-o.by))>500) continue;
            if(++contacts%stride) continue;
            const Frame f=to_frame(o);
            const shots::Situation situation(f);
            const auto menu=shots::menu(f);
            const auto base=actions[seat];
            field::Path path;
            for(int trial=0;trial<forks;++trial) {
                shots::Shot k;
                if(trial==0) k={int(base.kx),int(base.ky)};
                else if(trial%4==1) {
                    const double a=std::atan2(double(base.ky),double(base.kx))+
                        std::uniform_real_distribution<double>(-.3,.3)(rng);
                    k=shots::aimed(std::cos(a),std::sin(a),int(std::hypot(double(base.kx),double(base.ky))));
                } else k=menu[rng()%menu.size()];
                auto env=game;
                auto branch_players=players;
                auto tick=actions;
                tick[seat].kx=k.x;tick[seat].ky=k.y;
                const int start=int(env.t);
                int gf=0,ga=0;
                do {
                    env.step(tick.data());
                    gf=int(env.score[side]-game.score[side]);
                    ga=int(env.score[1-side]-game.score[1-side]);
                    if(gf||ga||env.over||env.t-start>=36) break;
                    for(int j=0;j<4;++j) tick[j]=j/2==side?
                        branch_players[j%2].act(env.observe(j),0):astra_action(env,j);
                } while(true);
                auto end=env.observe(seat);
                float territory=float(end.bx/6000.-1);
                float possession=(gf||ga)?0.f:state_possession(env,side);
                Sample sample{situation.encode(k,path),float(gf-ga),territory,possession};
                out.write(reinterpret_cast<const char*>(&sample),sizeof(sample));
            }
        }
        game.step(actions.data());
    }
}
}
int main(int argc,char** argv) {
    if(argc!=6) return 2;
    std::ofstream out(argv[5],std::ios::binary);
    if(!out)return 1;
    // Alternate which side kicks first across the seed sequence.
    const int first=std::stoi(argv[1]),count=std::stoi(argv[2]),forks=std::stoi(argv[3]),stride=std::stoi(argv[4]);
    for(int i=0;i<count;++i) run_episode(first+i,(first+i)%2,out,forks,stride);
    return out.flush()?0:1;
}
