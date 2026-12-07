// Local sparring executable. The opposing policy is present only in this lab.
#include "controller.hpp"
#define TRAINING
#include "../meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

inline soccer::Action astra_action(const soccer::Game& game,int seat) {
    std::int64_t obs[30], action[5]{};
    pitch::game_raw(game,seat,obs);
    obs[4]=game.msg[seat^1];
    pitch::act(obs,action);
    return {action[0],action[1],action[2],action[3],action[4]};
}

#ifndef ASTRA_LAB_LIBRARY
int main(int argc,char** argv) {
    if(argc<4 || argc>5) {
        std::cerr<<"lab FIRST_SEED COUNT MASK [STEPS]\n";
        return 2;
    }
    const auto first=std::stoull(argv[1]);
    const int count=std::stoi(argv[2]),mask=std::stoi(argv[3]);
    const int steps=argc>4 ? std::stoi(argv[4]):1200;
    if(count<1 || steps<1 || steps>1200) return 2;
    std::ofstream trace;
    if (const char* file=std::getenv("FLY_LAB_TRACE")) trace.open(file);
    std::cout<<"seed,side,for,against\n";
    for(int i=0;i<count;++i) for(int side:{0,1}) {
        soccer::Game game(soccer::Config{},first+i,0);
        std::array<Candidate,2> candidates{};
        while(!game.over && game.t<steps) {
            std::array<soccer::Action,4> actions{};
            for(int j=0;j<4;++j)
                actions[j]=(j/2==side) ? candidates[j%2].act(game.observe(j),mask):astra_action(game,j);
            if(trace) {
                trace<<first+i<<','<<side<<','<<game.t<<','<<game.score[0]<<','<<game.score[1]<<','<<game.bx<<','<<game.by<<','<<game.bvx<<','<<game.bvy;
                for(int j=0;j<4;++j) trace<<','<<game.px[j]<<','<<game.py[j]<<','<<game.pvx[j]<<','<<game.pvy[j]<<','<<game.cd[j];
                for(const auto& a:actions) trace<<','<<a.ax<<','<<a.ay<<','<<a.kx<<','<<a.ky;
                trace<<'\n';
            }
            game.step(actions.data());
        }
        std::cout<<first+i<<','<<(side?'B':'A')<<','<<game.score[side]<<','<<game.score[1-side]<<std::endl;
    }
}
#endif
