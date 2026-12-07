#define V2_COMPONENT_MASK 0
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
#include "release.hpp"
#include <numeric>
#include <random>
int main(int argc,char**argv){
    if(argc!=4)return 2;
    std::ifstream input(argv[1],std::ios::binary);
    std::ofstream output(argv[2],std::ios::binary);
    int stride=std::stoi(argv[3]),sample=0;
    std::array<float,51> row;
    std::mt19937 rng(89943);
    while(input.read(reinterpret_cast<char*>(row.data()),sizeof row)){
        if(sample++%stride!=0)continue;
        const auto* x=row.data()+3;
        Frame f{};
        f.bx=std::round(12000-6000*(x[0]+1));f.by=std::round(4000+4000*x[1]);
        f.bvx=std::round(-800*x[2]);f.bvy=std::round(800*x[3]);
        f.idx=x[8]>0?0:1;f.my=std::max(0,int(std::round(4*x[9])));f.opp=std::max(0,-int(std::round(4*x[9])));
        f.left=x[10]>=.999?600:int(std::round(180*x[10]));f.t=1200-f.left;
        f.p[0]={f.bx-std::round(500*x[4]),f.by+std::round(500*x[5]),std::round(-360*x[6]),std::round(360*x[7]),0};
        for(int j=1;j<4;++j){
            const auto* data=x+13+11*(j-1);
            f.p[j]={f.bx-std::round(7000*data[0]),f.by+std::round(5000*data[1]),std::round(-360*data[2]),std::round(360*data[3]),int(std::round(5*data[4]))};
        }
        std::int64_t raw[30]{};
        raw[0]=f.t;raw[1]=f.left;raw[2]=f.my;raw[3]=f.opp;
        raw[5]=int(f.bx);raw[6]=int(f.by);raw[7]=int(f.bvx);raw[8]=int(f.bvy);raw[29]=f.idx;
        for(int j=0;j<4;++j){auto& b=f.p[j];auto* r=raw+9+5*j;r[0]=int(b.x);r[1]=int(b.y);r[2]=int(b.vx);r[3]=int(b.vy);r[4]=b.cd;}
        pitch::State s;s.load(raw);s.setup();pitch::Shortlist all;
        pitch::best_kick(s,&all);
        pitch::match_left=f.left;pitch::match_margin=f.my-f.opp;
        auto selected=pitch::searched_kick(s);
        std::vector<int> order(all.n);std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int a,int b){return all.items[a].value>all.items[b].value;});
        std::shuffle(order.begin()+9,order.end(),rng);order.resize(31);
        auto chosen=std::min_element(all.items,all.items+all.n,[&](auto a,auto b){return (a.kick-selected).norm()<(b.kick-selected).norm();})-all.items;
        order.push_back(int(chosen));
        shots::Situation state(f);field::Path path;
        for(int j:order){
            auto& item=all.items[j];
            shots::Shot actual{int(std::lround(item.kick.x)),int(std::lround(item.kick.y*s.flip))};
            auto feat=release::features(state,actual,path);
            auto d=(item.kick-selected).norm();
            std::array<float,2> label{float(item.value),float(std::exp(-d*d/(2*85.*85.)))};
            output.write(reinterpret_cast<char*>(feat.data()),sizeof feat);
            output.write(reinterpret_cast<char*>(label.data()),sizeof label);
        }
    }
    return !output;
}
