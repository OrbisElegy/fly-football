// Offline counterfactual benchmark. The reference policy never enters a submission.
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"

int main(int argc,char** argv) {
    if(argc!=4) return 2;
    auto seed=std::stoull(argv[1]);
    int count=std::stoi(argv[2]), variant=std::stoi(argv[3]);
    std::cout<<"seed,side,for,against\n";
    for(int i=0;i<count;++i) for(int side:{0,1}) {
        soccer::Game game(soccer::Config{},seed+i,0);
        std::array<Candidate,2> fly{};
        while(!game.over) {
            std::array<soccer::Action,4> a{};
            for(int j=0;j<4;++j) {
                if(j/2!=side) {a[j]=astra_action(game,j);continue;}
                a[j]=fly[j%2].act(game.observe(j),variant&127);
                if(variant&384) {
                    auto expert=astra_action(game,j);
                    if(variant&128){a[j].kx=expert.kx;a[j].ky=expert.ky;}
                    if(variant&256){a[j].ax=expert.ax;a[j].ay=expert.ay;}
                }
            }
            game.step(a.data());
        }
        std::cout<<seed+i<<','<<(side?'B':'A')<<','<<game.score[side]<<','<<game.score[1-side]<<std::endl;
    }
}
