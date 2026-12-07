#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#include "lab.cpp"
#include "defense_perimeter.hpp"
int main(int argc,char**argv) {
    if(argc<3)return 2;
    int first=std::atoi(argv[1]),count=std::atoi(argv[2]);long compared=0;
    for(int seed=first;seed<first+count;++seed)for(int side:{0,1}){
        soccer::Game g(soccer::Config{},seed,0);std::array<Candidate,2> team{};
        std::array<DefensePerimeter,2> compact{};
        while(!g.over) {
            std::array<soccer::Action,4>a;
            for(int i=0;i<4;++i) {
                if(i/2!=side){a[i]=astra_action(g,i);continue;}
                auto f=to_frame(g.observe(i));auto plan1=plan(f),plan2=plan1;
                auto& c=team[i%2];c.defense.adjust(f,plan1);
                if(f.my>=f.opp)compact[i%2].adjust(f,plan2,f.my==f.opp,f.my==f.opp && f.left<=8);
                if(plan1.tx!=plan2.tx || plan1.ty!=plan2.ty || plan1.kx!=plan2.kx || plan1.ky!=plan2.ky || plan1.msg!=plan2.msg) {
                    std::cerr<<"mismatch "<<seed<<" side "<<side<<" at "<<f.t<<" player "<<i<<": "<<plan1.tx<<" "<<plan1.ty<<" "<<plan1.kx<<" "<<plan1.ky<<" / "<<plan2.tx<<" "<<plan2.ty<<" "<<plan2.kx<<" "<<plan2.ky<<"\n";return 1;
                }
                ++compared;
                if(!f.t)c.circuit.reset();
                std::array<float,MotorCircuit::WIDTH> phi{};
                c.circuit.step(motor_sensors(f,plan1),phi);auto m=motor_readout(phi,false);
                a[i]={m[0],m[1],plan1.kx,plan1.ky,plan1.msg};
            }
            g.step(a.data());
        }
    }
    std::cout<<"identical plans "<<compared<<std::endl;
}
