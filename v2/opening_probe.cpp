// opening_probe: scan all kick vectors from kickoff and report those that
// score (predict_ball returns +1) while staying clear of the forward.
// Compile: g++ -Ikit -std=c++17 -O2 v2/opening_probe.cpp -o v2/opening_probe.exe
#include "soccer.hpp"
#include <cmath>
#include <cstdio>
#include <vector>

using i64 = soccer::i64;
static const soccer::Config CFG{};

static inline double max_disp(int k) {
    double x=0,v=0;
    for(int t=1;t<=k;++t){v+=40.0;x+=v;v*=0.9;}
    return x;
}

int main(){
    // kickoff geometry for seed 1000, side A (from trace)
    const double bx=6000,by=3970;
    // their forward (nearer), keeper (farther)
    const double fwx=7500,fwy=4386;
    const double gkx=10000,gky=4242;
    // our players
    const double s0x=5500,s0y=3970; // striker
    const double s1x=2000,s1y=4242; // keeper

    int found=0;
    // scan all integer kick vectors at KICK_MAX=800
    for(int kx=-800;kx<=800;kx+=4){
        int kymax=(int)std::sqrt(800.0*800.0-double(kx)*double(kx));
        for(int ky=-kymax;ky<=kymax;ky+=4){
            if(kx*kx+ky*ky>800*800) continue;
            if(kx*kx+ky*ky<10000) continue; // skip tiny kicks
            std::vector<soccer::BallPt> path;
            int goal=soccer::predict_ball(CFG,i64(bx),i64(by),kx,ky,80,path);
            if(goal!=1) continue;
            int gs=int(path.size());
            if(gs<1) continue;
            double cy=double(path[size_t(gs-1)].y);
            if(cy<3120||cy>4880) continue; // post safety

            // check each step for opponent blockability
            bool blocked=false;
            for(int k=1;k<=gs&&k<=80;++k){
                double bpx=double(path[size_t(k-1)].x);
                double bpy=double(path[size_t(k-1)].y);
                double rk=max_disp(k);
                double df=std::hypot(bpx-fwx,bpy-fwy);
                double dk=std::hypot(bpx-gkx,bpy-gky);
                if(df<=rk+530.0||dk<=rk+530.0){blocked=true;break;}
            }
            if(blocked) continue;
            // check our own bodies don't block
            bool selfblock=false;
            for(int k=1;k<=gs&&k<=80;++k){
                double bpx=double(path[size_t(k-1)].x);
                double bpy=double(path[size_t(k-1)].y);
                double rk=max_disp(k);
                double d0=std::hypot(bpx-s0x,bpy-s0y);
                double d1=std::hypot(bpx-s1x,bpy-s1y);
                if(d0<=rk+530.0||d1<=rk+530.0){selfblock=true;break;}
            }
            if(selfblock) continue;

            printf("GOAL kx=%d ky=%d steps=%d cy=%.0f\n",kx,ky,gs,cy);
            ++found;
        }
    }
    if(!found) printf("NO UNBLOCKABLE SHOTS FOUND\n");
    printf("total=%d\n",found);
}
