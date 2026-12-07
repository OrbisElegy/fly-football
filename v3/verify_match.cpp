// Offline only. Rebuild official observations step by step from a saved replay
// and check both submitted players' five outputs against the referee.
#define main submission_entry
#include "audit_player.inc"
#undef main
#include <fstream>
int main(int argc,char** argv) {
    if(argc!=3)return 2;
    std::ifstream in(argv[1]);std::string line;
    std::uint64_t seed=0;int first=0,side=std::stoi(argv[2]),steps=0,bad=0,disagree=0;
    std::array<int,5> use{};int switches=0,prev=-1;
    std::vector<std::array<int,2>> changes;
    std::array<MatchPlayer,2> bots{};
    soccer::Game g;
    while(std::getline(in,line)){
        if(line.rfind("SEED ",0)==0){seed=std::stoull(line.substr(5));continue;}
        if(line.rfind("FIRST_KICK ",0)==0){first=std::stoi(line.substr(11));g=soccer::Game(soccer::Config{},seed,first);continue;}
        if(line.empty()||line.front()<'0'||line.front()>'9')continue;
        std::replace(line.begin(),line.end(),'|',' ');
        std::istringstream row(line);int t;row>>t;if(t!=g.t)return 3;
        std::array<soccer::Action,4> actions{};
        for(auto& a:actions)if(!(row>>a.ax>>a.ay>>a.kx>>a.ky>>a.msg))return 4;
        for(int p=0;p<2;++p){
            int seat=2*side+p;auto a=bots[p].act(to_frame(g.observe(seat)));
            const auto& ref=actions[seat];
            bad+=a.ax!=ref.ax||a.ay!=ref.ay||a.kx!=ref.kx||a.ky!=ref.ky||a.msg!=ref.msg;
        }
        disagree+=bots[0].route_observed!=bots[1].route_observed;
        int now=bots[0].route_observed;
        if(now!=prev)changes.push_back({t,now});
        if(prev>=0&&prev<4&&now!=prev)++switches;
        prev=now;++use[now];g.step(actions.data());++steps;
    }
    std::cout<<"{\"actions\":"<<steps*2<<",\"different\":"<<bad<<",\"seat_disagreements\":"<<disagree
             <<",\"score\":["<<g.score[side]<<","<<g.score[1-side]<<"],\"switches\":"<<switches<<",\"ticks\":[";
    for(int j=0;j<5;++j)std::cout<<(j?",":"")<<use[j];
    std::cout<<"],\"changes\":[";
    for(size_t i=0;i<changes.size();++i)
        std::cout<<(i?",":"")<<"["<<changes[i][0]<<","<<changes[i][1]<<"]";
    std::cout<<"]}\n";
    return steps!=1200||bad?5:0;
}
