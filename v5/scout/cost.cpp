#define main fly_entry
#include "conservative.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"
#include <chrono>
int main(int argc,char** argv){
    std::vector<double> spent,live,delivery;
    int uses=0;long sum=0;
    for(int arg=1;arg+1<argc;arg+=2){
        auto r=read_replay(argv[arg]);int us=std::stoi(argv[arg+1]);ConservativeLayoff route[2]{};
        for(int t=0;t<1200;++t)for(int i=0;i<2;++i){
            auto f=to_frame(r[t].g.observe(2*us+i));Plan p{};
            auto before=std::chrono::steady_clock::now();
            bool touched=route[i].apply(f,p);
            double us_time=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-before).count();
            spent.push_back(us_time);
            if(touched){++uses;live.push_back(us_time);}
            if(touched && i==1 && (p.kx||p.ky))delivery.push_back(us_time);
            sum+=p.kx+p.ky+long(p.tx+p.ty);
        }
    }
    auto stat=[](std::vector<double>& v){
        std::sort(v.begin(),v.end());
        if(v.empty())return;
        for(double q:{.5,.95,.99,1.})std::cout<<v[int(q*(v.size()-1))]<<' ';
        std::cout<<'\n';
    };
    std::cout<<spent.size()<<' '<<uses<<' '<<delivery.size()<<' '<<sum<<'\n';stat(spent);stat(live);stat(delivery);
}
