#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "recovery.hpp"
int main(int argc,char**v) {
    if(argc!=4)return 2;
    int seed=std::stoi(v[1]),n=std::stoi(v[2]),mask=std::stoi(v[3]);
    bool tied_projection=std::getenv("FLY_TEST_TIE_PROJECTION")!=nullptr;
    int recover=std::getenv("FLY_TEST_RECOVER")?std::atoi(std::getenv("FLY_TEST_RECOVER")):0;
    std::ofstream profile;
    if(const char* filename=std::getenv("FLY_POST_PROFILE"))profile.open(filename);
    std::cout<<"seed,side,for,against,first,ever_behind,equalized,led,first_equalizer\n";
    for(int s=seed;s<seed+n;++s)for(int side:{0,1}) {
        soccer::Game g(soccer::Config{},s,0);std::array<Candidate,2> team{};
        int first=0,equal=0,led=0,behind=0,at=-1,previous=0,ko=-100;
        double sy=1.;
        while(!g.over) {
            std::array<soccer::Action,4> a{};
            if(recover) {
                auto f=to_frame(g.observe(side*2));
                if(f.bx==6000 && !f.bvx && !f.bvy && !f.p[0].vx && !f.p[1].vx &&
                   !f.p[0].vy && !f.p[1].vy)ko=std::hypot(f.p[2].x-f.bx,f.p[2].y-f.by)<=500.?f.t:-100;
                if(f.t==ko+1)sy=recovery::sign(f);
            }
            for(int j=0;j<4;++j) {
                if(j/2==side) {
                    auto observation=g.observe(j);
                    if(tied_projection && observation.my_score+1==observation.opp_score)
                        observation.my_score=observation.opp_score;
                    auto f=to_frame(observation);int age=f.t-ko;Plan target{};
                    bool probe=recover && age>=1 && age<=43;
                    if(probe){target=plan(f);recovery::steer(f,target,recover,age-1,sy);}
                    a[j]=team[j%2].act(observation,mask,probe?&target:nullptr);
                }else a[j]=astra_action(g,j);
            }
            if(profile && side==1 && g.score[0]==g.score[1]+1 && g.bx<800) {
                auto f=to_frame(g.observe(2));
                if(g.t%20==0 || std::abs(a[2].kx)+std::abs(a[2].ky)+std::abs(a[3].kx)+std::abs(a[3].ky)>400 || g.t>1189) {
                    profile<<s<<','<<g.t<<','<<f.bx<<','<<f.by<<','<<f.bvx<<','<<f.bvy;
                    for(const auto& b:f.p)profile<<','<<b.x<<','<<b.y<<','<<b.vx<<','<<b.vy<<','<<b.cd;
                    for(int j:{2,3})profile<<','<<a[j].kx<<','<<a[j].ky;
                    profile<<'\n';
                }
            }
            g.step(a.data());
            int diff=int(g.score[side]-g.score[1-side]);
            if(!first && diff)first=diff;
            if(diff<0)behind=1;
            if(previous<0 && diff==0){equal=1;if(at<0)at=int(g.t);}
            if(diff>0)led=1;
            previous=diff;
        }
        std::cout<<s<<','<<(side?'B':'A')<<','<<g.score[side]<<','<<g.score[1-side]<<','<<first<<','<<behind<<','<<equal<<','<<led<<','<<at<<'\n';
    }
}
