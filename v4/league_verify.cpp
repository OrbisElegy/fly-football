#ifndef LEAGUE_ENTRY_LOADED
#define main fly_original_main
#include "../player-v3.cpp"
#undef main
#include "league_counter.hpp"
#endif
#include <fstream>

struct Snapshot {
    soccer::Game g;
    std::array<soccer::Action,4> action{};
    int kickoff=-1, goal=-1;
};

static std::vector<Snapshot> read_replay(const char* path){
    std::ifstream input(path);
    std::vector<Snapshot> replay(1201);
    std::string line;
    while(std::getline(input,line)){
        std::istringstream s(line);
        std::string token;s>>token;
        if(token=="S"){
            int t;s>>t;auto& g=replay[t].g;g.t=g.last_kick_t=t;
            s>>g.score[0]>>g.score[1]>>g.bx>>g.by>>g.bvx>>g.bvy;
            for(int i=0;i<4;++i)s>>g.px[i]>>g.py[i]>>g.pvx[i]>>g.pvy[i]>>g.cd[i];
        }else if(token=="EV"){
            int t,side;std::string kind;s>>t>>kind>>side;
            if(kind=="kickoff")replay[t].kickoff=side;
            if(kind=="goal")replay[t].goal=side;
        }else if(!token.empty() && std::isdigit(token[0])){
            char divider;for(auto& a:replay[std::stoi(token)].action)s>>divider>>a.ax>>a.ay>>a.kx>>a.ky>>a.msg;
        }
    }
    for(int t=1;t<=1200;++t)for(int j=0;j<4;++j)replay[t].g.msg[j]=replay[t-1].action[j].msg;
    return replay;
}
#ifndef LEAGUE_ENTRY_LOADED
int main(int argc,char** argv){
    if(argc<3)return 2;
    int us=std::stoi(argv[2]);auto replay=read_replay(argv[1]);
    for(int start=0;start<1200;++start){
        if(replay[start].kickoff!=1-us)continue;
        auto g=replay[start].g;
        const int player=2*us;
        LeagueCounter counter;
        MotorCircuit motor{};motor.reset();
        int nominal=-1,actual=-1,first=-1,used=0,clean=0;
        int end=start;for(;end<std::min(1200,start+43);++end){
            if(replay[end].goal>=0){nominal=replay[end].goal;++end;break;}
        }
        for(int t=start;t<end;++t){
            auto act=replay[t].action;
            auto f=to_frame(g.observe(player));
            Plan plan{f.p[0].x,f.p[0].y,int(act[player].kx),int(act[player].ky),int(act[player].msg)};
            if(counter.route(f,plan)){
                ++used;
                std::array<float,MotorCircuit::WIDTH> z{};
                motor.step(motor_sensors(f,plan),z);auto move=motor_readout(z,false);
                act[player]={move[0],move[1],plan.kx,plan.ky,plan.msg};
                if((plan.kx||plan.ky) && !f.p[0].cd && std::hypot(f.bx-f.p[0].x,f.by-f.p[0].y)<=500. && first<0){
                    first=t-start;clean=1;
                    for(int j=2;j<4;++j)if(!f.p[j].cd && std::hypot(f.bx-f.p[j].x,f.by-f.p[j].y)<=500.)clean=0;
                }
            }
            int goal=g.step(act.data());
            if(goal>=0){actual=goal;break;}
        }
        std::cout<<start<<' '<<used<<' '<<first<<' '<<clean<<' '<<nominal<<' '<<actual<<'\n';
    }
}
#endif
