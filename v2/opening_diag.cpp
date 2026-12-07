// opening_diag: runs find_best_shot for each kickoff frame and shows what was found.
// Compile: g++ -Ikit -std=c++17 -O2 v2/opening_diag.cpp -o v2/opening_diag.exe
#define V2_COMPONENT_MASK 1
#include "controller.hpp"
#define TRAINING
#include "../meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp"
#include <cstdio>

inline soccer::Action astra_action(const soccer::Game& game,int seat) {
    std::int64_t obs[30], action[5]{};
    pitch::game_raw(game,seat,obs);
    obs[4]=game.msg[seat^1];
    pitch::act(obs,action);
    return {action[0],action[1],action[2],action[3],action[4]};
}

int main(){
    printf("seed,t,our_ko,bx,by,p2x,p2y,p3x,p3y,kind,kx,ky,margin\n");
    for(int i=0;i<100;++i){
        int seed=1000+i;
        for(int side:{0,1}){
            soccer::Game game(soccer::Config{},seed,0);
            std::array<Candidate,2> candidates{};
            int steps=0;
            while(!game.over && steps<120){
                // only inspect t=0 and kickoff frames
                auto obs0=game.observe(2*side);
                auto f=to_frame(obs0);
                bool is_ko = opening_impl::is_our_kickoff(f);
                if(is_ko && f.idx==0){
                    auto s=opening_impl::find_certain_goal(f);
                    printf("%d,%d,%d,%.0f,%.0f,%.0f,%.0f,%.0f,%.0f,%d,%d,%d,%.1f\n",
                        seed,int(game.t),(side==0)?1:0,
                        f.bx,f.by,f.p[2].x,f.p[2].y,f.p[3].x,f.p[3].y,
                        s.found?1:0,s.kx,s.ky,s.margin);
                }
                std::array<soccer::Action,4> actions{};
                for(int j=0;j<4;++j)
                    actions[j]=(j/2==side)?candidates[j%2].act(game.observe(j),1):astra_action(game,j);
                game.step(actions.data());
                ++steps;
            }
        }
    }
}

