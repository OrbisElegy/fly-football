#define ASTRA_LAB_LIBRARY
#define V2_COMPONENT_MASK 2
#include "lab.cpp"

int main(int argc,char** argv) {
    const int mode=argc>1?std::atoi(argv[1]):2;
    const int seeds=argc>2?std::atoi(argv[2]):3;
    for(int k=0;k<seeds;++k){
        const int first=std::getenv("D_SEED")?std::atoi(std::getenv("D_SEED")):4200;
        soccer::Game g(soccer::Config{},first+k,0);
        g.score[0]=1;
        if (argc>3) {
            g.bx=7500;g.by=7850;g.bvx=g.bvy=0;g.px[0]=7182;g.px[1]=7818;
            g.py[0]=g.py[1]=7647;
        }
        std::array<Candidate,2> c{};
        for(int t=0;t<1200;++t) {
            soccer::Action a[4];
            for(int p=0;p<4;++p) a[p]=p<2?c[p].act(g.observe(p),mode):astra_action(g,p);
            const int start=std::getenv("D_TRACE_START")?std::atoi(std::getenv("D_TRACE_START")):0;
            if(k==0 && (t>=start && t<start+105 || t%90==89)) std::cerr<<t<<" b="<<g.bx<<","<<g.by<<" p="<<g.px[0]<<","<<g.py[0]<<" & "<<g.px[1]<<","<<g.py[1]<<" opp="<<g.px[2]<<","<<g.py[2]<<" & "<<g.px[3]<<","<<g.py[3]<<" kick="<<a[0].kx<<","<<a[0].ky<<"/"<<a[1].kx<<","<<a[1].ky<<" stall="<<g.t-g.last_kick_t<<" s="<<g.score[0]<<":"<<g.score[1]<<"\n";
            g.step(a);
        }
        std::cout<<k<<" score "<<g.score[0]<<":"<<g.score[1]<<"\n";
    }
}
