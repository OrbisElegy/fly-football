#define main embedded_main
#include "entry.cpp"
#undef main
#define LEAGUE_ENTRY_LOADED
#include "league_verify.cpp"
#include <map>
struct Dir {std::string name;int x,y;};
bool legal(const soccer::Game& g,int id){
    return !g.cd[id] && std::hypot(double(g.bx-g.px[id]),double(g.by-g.py[id]))<=500.;
}
soccer::Action pursuit(const soccer::Game& g,int id){
    auto f=to_frame(g.observe(id));
    field::Path path;field::trajectory(f,f.bvx,f.bvy,path);auto reach=field::reach_table(f);
    int dt=std::clamp(field::arrival(path,reach[0],f.p[0].cd),1,int(path.size())-1);
    const auto& b=f.p[0];
    double dx=path[dt].x-b.x-field::geo.coast[dt]*b.vx,dy=path[dt].y-b.y-field::geo.coast[dt]*b.vy;
    double norm=std::max(1.,std::hypot(dx,dy)/40.);
    return {int(std::lround(dx/norm)),int(std::lround(dy/norm)),0,0,0};
}
int deadline(const soccer::Game& g,int us){
    auto f=to_frame(g.observe(2*us));field::Path path;field::trajectory(f,f.bvx,f.bvy,path);
    for(int t=0;t<int(path.size());++t)for(int j:{2,3}){
        const auto& b=f.p[j];if(t<b.cd)continue;
        double x=path[t].x-b.x-field::geo.coast[t]*b.vx,y=path[t].y-b.y-field::geo.coast[t]*b.vy;
        if(std::hypot(x,y)<=500+field::geo.radius[t]*(40./39.3)+8*t)return t;
    }
    return 50;
}
void test(int id,int seat,int start,int sec,int sign,const std::vector<Snapshot>& replay,MatchPlayer* warm,const std::vector<Dir>& ds){
    const int home=2*seat,away=2*(1-seat);
    for(mode=0;mode<6;++mode){
        MatchPlayer pre[]={warm[0],warm[1]};auto g=replay[start].g;
        int early=-1;for(int i=0;i<sec;++i){
            auto a=replay[start+i].action;
            for(int j:{0,1}){a[home+j]=pre[j].act(to_frame(g.observe(home+j)));
                if(legal(g,home+j) && (a[home+j].kx || a[home+j].ky))early=i;}
            if(early>=0)break;
            g.step(a.data());
        }
        for(const auto& dir:ds){
            auto state=g;MatchPlayer team[]={pre[0],pre[1]};
            int first=-1,strict=0,ours=0,theirs=0,unreleased=0,limit=50;
            if(early>=0){first=early;ours=1;strict=1;}
            else if(!legal(state,away+1)){unreleased=1;}
            else for(int j=0;j<20;++j){
                auto a=j?std::array<soccer::Action,4>{}:replay[start+sec].action;
                if(!j){a[away+1].kx=-dir.x;a[away+1].ky=sign*dir.y;}
                else for(int h:{0,1})a[away+h]=pursuit(state,away+h);
                for(int h:{0,1}){
                    a[home+h]=team[h].act(to_frame(state.observe(home+h)));
                    ours|=legal(state,home+h) && (a[home+h].kx || a[home+h].ky);
                    if(j)theirs|=legal(state,away+h);
                }
                if(ours || theirs){first=sec+j;strict=ours && !theirs && j<=limit;break;}
                int goal=state.step(a.data());if(goal>=0)break;
                if(!j)limit=deadline(state,seat);
            }
            std::cout<<id<<' '<<mode<<' '<<dir.name<<' '<<strict<<' '<<ours<<' '<<theirs<<' '<<first<<' '<<unreleased<<'\n';
        }
    }
}
int main(int argc,char** argv){
    std::ifstream in(argv[1]);
    std::string l,prev;std::vector<Snapshot> replay;MatchPlayer warm[2]{};int step=0;
    while(std::getline(in,l)){
        std::istringstream stream(l);int id,us,start,second,sign;std::string path;
        stream>>id>>path>>us>>start>>second>>sign;Dir k;std::vector<Dir> dirs;
        while(stream>>k.name>>k.x>>k.y)dirs.push_back(k);
        if(path!=prev){replay=read_replay(path.c_str());prev=path;warm[0]=MatchPlayer{};warm[1]=MatchPlayer{};step=0;}
        for(;step<start;++step){mode=0;for(int i:{0,1})warm[i].act(to_frame(replay[step].g.observe(us*2+i)));}
        test(id,us,start,second,sign,replay,warm,dirs);
    }
}
