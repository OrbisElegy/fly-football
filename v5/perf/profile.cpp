#include <cstdio>
#include <ctime>
#include <cstdint>
static long long now_ns(){
    timespec ts{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&ts);
    return static_cast<long long>(ts.tv_sec)*1000000000+ts.tv_nsec;
}
static long long phases[5];
struct Scope{
    int id;long long start;
    explicit Scope(int i):id(i),start(now_ns()){}
    ~Scope(){phases[id]+=now_ns()-start;}
};
#define main candidate_main
#include ENTRY
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../../v4/league_verify.cpp"
int main(int argc,char** argv){
    if(argc!=3)return 2;
    auto replay=read_replay(argv[1]);int us=std::stoi(argv[2]);
    MatchPlayer players[2]{};
    std::printf("tick,slot,ax,ay,kx,ky,msg,total,plan,inverse,brain,board,kick\n");
    for(int t=0;t<1200;t++)for(int slot=0;slot<2;slot++){
        auto f=to_frame(replay[t].g.observe(us*2+slot));
        for(auto& d:phases)d=0;
        auto begin=now_ns();auto a=players[slot].act(f);auto elapsed=now_ns()-begin;
        std::printf("%d,%d,%d,%d,%d,%d,%d,%lld",t,slot,int(a.ax),int(a.ay),int(a.kx),int(a.ky),int(a.msg),elapsed);
        for(auto d:phases)std::printf(",%lld",d);
        std::puts("");
    }
}
