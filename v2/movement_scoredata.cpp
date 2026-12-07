// Label direct and banked shots from natural high possession with the real
// opponent in the official simulator. Opponent code is used only offline.
#define ASTRA_LAB_LIBRARY
#include "lab.cpp"
struct ScoreRow {carriage_scoring::Features x;float result;};
bool legal(const soccer::Game& g,int j) {
    double dx=g.bx-g.px[j],dy=g.by-g.py[j];
    return !g.cd[j] && dx*dx+dy*dy<=250000;
}
bool finishes(soccer::Game g,int side,int shooter,int kx,int ky,const std::array<soccer::Action,4>& original,int horizon) {
    auto a=original;const auto score=g.score[side];a[shooter].kx=kx;a[shooter].ky=ky;
    a[shooter^1].kx=a[shooter^1].ky=0;
    g.step(a.data());
    for(int t=1;t<=horizon+3;++t) {
        if(g.score[side]>score)return true;
        if(g.over||g.bx==6000&&g.bvx==0&&g.bvy==0)return false;
        for(int j=0;j<4;++j) {
            if(j/2==side) {
                a[j].kx=a[j].ky=0;
                if(t>2) {
                    const auto f=to_frame(g.observe(j));const auto& b=f.p[0];
                    double dx=f.bx+2*f.bvx-b.x-4*b.vx,dy=f.by+2*f.bvy-b.y-4*b.vy;
                    double scale=40./std::max(150.,std::hypot(dx,dy));
                    a[j].ax=std::lround(dx*scale);a[j].ay=std::lround(dy*scale);
                }
            } else {
                a[j]=astra_action(g,j);
                if((a[j].kx||a[j].ky) && legal(g,j))return false;
            }
        }
        g.step(a.data());
    }
    return false;
}
void collect(const soccer::Game& g,int j,const std::array<soccer::Action,4>& a,std::ofstream& out) {
    auto f=to_frame(g.observe(j));
    if(f.bx<6200)return;
    auto aim=[&](double y,int v) {
        double dx=12075.-f.bx,dy=y-f.by,d=std::max(1.,std::hypot(dx,dy));
        int kx=std::lround(v*dx/d),ky=std::lround(v*dy/d);
        field::Path path;
        if(field::trajectory(f,kx,ky,path)!=1)return;
        ScoreRow r{carriage_scoring::features(f,path,kx,ky),float(finishes(g,j/2,j,kx,ky,a,int(path.size())))};
        out.write(reinterpret_cast<const char*>(&r),sizeof(r));
    };
    for(int y=3070;y<=4950;y+=190) {
        aim(y,800);
        aim(150.-(y-150.)/.8,800);
        aim(7850.+(7850.-y)/.8,800);
    }
}
int main(int argc,char** argv){
    if(argc!=4)return 2;
    int first=std::stoi(argv[1]),n=std::stoi(argv[2]);
    std::ofstream out(argv[3],std::ios::binary);
    for(int s=first;s<first+n;++s) {
        int side=s%2; soccer::Game g(soccer::Config{},s,0);
        std::array<Candidate,2> us{};int since=-100;
        while(!g.over) {
            std::array<soccer::Action,4>a{};
            for(int j=0;j<4;++j)a[j]=j/2==side?us[j%2].act(g.observe(j),s%7?65616:65600):astra_action(g,j);
            if(g.t-since>=4) for(int j=side*2;j<side*2+2;++j)if(legal(g,j)) {
                collect(g,j,a,out);since=int(g.t);break;
            }
            g.step(a.data());
        }
    }
    return out.flush()?0:1;
}
