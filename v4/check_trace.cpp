// Verify that a site's recorded legal actions reproduce the kit's state transitions.
#include "soccer.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
int main(int argc,char** argv){
    for(int file=1;file<argc;++file){
        std::ifstream in(argv[file]);std::string line;int seed=0,total=0,errors=0;
        soccer::Game g;
        while(std::getline(in,line)){
            std::istringstream s(line);std::string key;s>>key;
            if(key=="SEED")s>>seed;
            else if(key=="FIRST_KICK"){int side;s>>side;g=soccer::Game(soccer::Config(),seed,side);}
            else if(key=="S"){
                int t,sa,sb,bx,by,vx,vy;s>>t>>sa>>sb>>bx>>by>>vx>>vy;
                bool match=t==g.t && sa==g.score[0] && sb==g.score[1] && bx==g.bx && by==g.by && vx==g.bvx && vy==g.bvy;
                for(int i=0;i<4;++i){
                    int x,y,ux,uy,cd;s>>x>>y>>ux>>uy>>cd;
                    match=match && x==g.px[i] && y==g.py[i] && ux==g.pvx[i] && uy==g.pvy[i] && cd==g.cd[i];
                }
                ++total;errors+=!match;
            }else if(line.find('|')!=std::string::npos){
                soccer::Action actions[4]{};char bar;
                for(auto& a:actions)s>>bar>>a.ax>>a.ay>>a.kx>>a.ky>>a.msg;
                g.step(actions);
            }
        }
        std::cout<<argv[file]<<" states="<<total<<" differences="<<errors<<"\n";
        if(errors)return 1;
    }
}
