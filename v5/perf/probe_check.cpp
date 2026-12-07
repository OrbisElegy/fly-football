#define main submission_main
#include ENTRY
#undef main
#include <random>
#include <iostream>
int main(){
    std::mt19937 random(1247003);
    auto sample=[&](int lo,int hi){return int(lo+random()%(1+hi-lo));};
    MotorCircuit circuit{};
    int checked=0,different=0;
    for(int step=0;step<1000;++step){
        if(step%100==0)circuit.reset();
        Frame f{};
        f.p[0]={double(sample(300,11700)),double(sample(300,7700)),
                double(sample(-400,400)),double(sample(-400,400)),sample(0,5)};
        attacking_expert_ns::ProbeBatch batch(circuit);
        std::array<attacking_expert_ns::V,24> targets{};
        for(auto& q:targets)q={f.p[0].x+sample(-6500,6500),f.p[0].y+sample(-4500,4500)};
        for(int start=0;start<24;start+=4){
            int moves[4][2]{};
            batch.predict(f,targets,start,24,moves);
            for(int lane=0;lane<4;++lane){
                const auto& q=targets[start+lane];
                MotorCircuit candidate=circuit;
                std::array<float,MotorCircuit::WIDTH> out{};
                candidate.step(motor_sensors(f,Plan{q.x,q.y,0,0,0}),out);
                auto a=motor_readout(out,false);
                different+=a[0]!=moves[lane][0]||a[1]!=moves[lane][1];
                ++checked;
            }
        }
        const auto& q=targets[sample(0,23)];
        std::array<float,MotorCircuit::WIDTH> out{};
        circuit.step(motor_sensors(f,Plan{q.x,q.y,0,0,0}),out);
    }
    std::cout<<checked<<" inverse probes, "<<different<<" differences\n";
    return different!=0;
}
