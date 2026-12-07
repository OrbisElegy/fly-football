#include "../src/field.inc"
#include <iostream>
#include <sstream>
#define LEAGUE_ENTRY_LOADED
#include "../v4/league_verify.cpp"
#include "opening_direct.hpp"
int main(int argc,char** argv){
    const auto rr=read_replay(argv[1]);
    const int us=std::stoi(argv[2]); OpeningChoice op;
    int start=0,owner=0;
    for(int t=0;t<1200;++t){
        auto& r=rr[t];
        if(r.kickoff>=0){start=t;owner=r.kickoff;}
        for(int q=0;q<2;++q){
            int id=2*us+q;auto o=r.g.observe(id);
            Frame f{o.idx,t,1200-t,0,0,0,double(o.bx),double(o.by),double(o.bvx),double(o.bvy)};
            for(int i=0;i<4;++i)f.p[i]={double(o.pl[i].x),double(o.pl[i].y),double(o.pl[i].vx),double(o.pl[i].vy),o.pl[i].cd};
            Plan p{0,0,int(r.action[id].kx),int(r.action[id].ky),0};
            if(!op.route(f,p))continue;
            auto game=r.g;int finish=-1,our=-1;
            for(int j=t;j<std::min(1200,t+15);++j){
                auto a=rr[j].action;if(j==t){a[id].kx=p.kx;a[id].ky=p.ky;}
                else for(auto& a1:a){a1.kx=a1.ky=0;}
                int w=game.step(a.data());if(w>=0){finish=j;our=w;break;}
            }
            std::cout<<t<<' '<<q<<' '<<start<<' '<<owner<<' '<<int(f.bx)<<' '<<p.kx<<' '<<p.ky<<' '<<finish<<' '<<our<<'\n';
        }
    }
}
