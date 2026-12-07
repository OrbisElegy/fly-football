// Use the actual packaged candidate, including its FlyWire motor, in held positions.
#define main arena_player_main
#include ENTRY
#undef main
#define main search_main
#include "post_search.cpp"
#undef main
int main(int argc,char** argv){
    std::ifstream input(argv[1]);int side;
    int total=0,clears=0,own_goals=0,safe=0;
    while(input>>side){
        Case c;c.team=side;auto& g=c.game;
        input>>g.t>>g.score[0]>>g.score[1]>>g.bx>>g.by>>g.bvx>>g.bvy;g.last_kick_t=g.t;
        for(int j=0;j<4;++j)input>>g.px[j]>>g.py[j]>>g.pvx[j]>>g.pvy[j]>>g.cd[j];
        for(auto& pair:c.opponent)for(auto& a:pair)input>>a.ax>>a.ay>>a.kx>>a.ky;
        const int us=1-side;MatchPlayer player[2]{};
        int take=-100;++total;
        for(int t=0;t<104;++t){
            soccer::Action act[4]{};
            for(int j=0;j<2;++j){
                act[2*side+j]=c.opponent[t][j];
                int p=2*us+j;
                act[p]=player[j].act(to_frame(g.observe(p)));
                if((act[p].kx||act[p].ky) && g.cd[p]==0 &&
                    std::hypot(g.px[p]-g.bx,g.py[p]-g.by)<=500)take=t;
            }
            int goal=g.step(act);
            if(goal==side){++own_goals;break;}
            if(goal==us || (t-take<12 && (us?12000-g.bx:g.bx)>1400)){
                ++clears;++safe;break;
            }
            if(t==103 && (std::min(g.by,8000-g.by)<2180 || (us?12000-g.bx:g.bx)>800))++safe;
        }
    }
    std::cout<<"scenes "<<total<<" clears "<<clears<<" safe "<<safe<<" conceded "<<own_goals<<"\n";
    return 0;
}
