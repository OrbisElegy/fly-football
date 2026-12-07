// In-process development opponent. One process per match to reset rival history.
#define V2_COMPONENT_MASK 0
#include "../v2/controller.hpp"
#include "../v2/defense_perimeter.hpp"
#include "perimeter.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#if RIVAL==0
#define main control_a_main
#define pitch pitch_a
#include "../meow-ai-arena/soccer-train/control/gpt-6.2-astra/player.cpp"
#undef pitch
#undef main
#define main control_b_main
#define pitch pitch_b
#include "../meow-ai-arena/soccer-train/control/gpt-6.2-astra/player.cpp"
#undef pitch
#undef main
#define REFERENCE rival_a
#define PITCH pitch_a
#include "perimeter_reference.inc"
#undef REFERENCE
#undef PITCH
#define REFERENCE rival_b
#define PITCH pitch_b
#include "perimeter_reference.inc"
static void init_rival(){pitch_a::init();pitch_b::init();}
static soccer::Action opponent(const soccer::Obs& o){return o.idx?rival_b(o):rival_a(o);}
#elif RIVAL==1
#define main control_neon_main
#include "../meow-ai-arena/soccer-train/control/gemini-4-neon/player.cpp"
#undef main
static BotEngine engines[2];
static void init_rival(){for(auto& e:engines)e.init(soccer::Config{});}
static soccer::Action opponent(const soccer::Obs& o){
    CanonState s{};s.t=o.t;s.left=o.left;s.my_score=o.my_score;s.opp_score=o.opp_score;
    s.ball={o.bx,o.by,o.bvx,o.bvy};
    for(int j=0;j<4;++j){const auto& b=o.pl[j];s.pl[j<2?(j^o.idx):j]={b.x,b.y,b.vx,b.vy,b.cd};}
    soccer::Action a[2];engines[o.idx].solve(s,a);return a[o.idx];
}
#elif RIVAL==2
#define main trained_neon_main
#include "../meow-ai-arena/soccer-train/bots/gemini-4-neon/player.cpp"
#undef main
static void init_rival(){agent::init_tables();weights::init();agent::NET.init();agent::VAL.init();}
static soccer::Action opponent(const soccer::Obs& o){
    static soccer::Config c{};
    float feat[agent::OBS_DIM],logits[agent::N_LOGITS];
    agent::extract_features(c,o,feat);agent::forward_sym(feat,logits);
    auto a=agent::decode_greedy(c,o,logits);
    long long dx=o.bx-o.pl[0].x,dy=o.by-o.pl[0].y;
    if(!o.pl[0].cd&&dx*dx+dy*dy<=250000)
        agent::refine_kick(c,o,logits,a.ax,a.ay,a.kx,a.ky);
    else agent::verify_goalie_save(c,o,a.ax,a.ay);
    return a;
}
#elif RIVAL==3
#define TRAINING
#include "../meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp"
static void init_rival(){}
static soccer::Action opponent(const soccer::Obs& o){
    std::int64_t obs[30]{},a[5]{};
    obs[0]=o.t;obs[1]=o.left;obs[2]=o.my_score;obs[3]=o.opp_score;obs[4]=o.mate_msg;
    obs[5]=o.bx;obs[6]=o.by;obs[7]=o.bvx;obs[8]=o.bvy;obs[29]=o.idx;
    for(int j=0;j<4;j++){auto& b=o.pl[j];auto row=obs+9+5*j;row[0]=b.x;row[1]=b.y;row[2]=b.vx;row[3]=b.vy;row[4]=b.cd;}
    pitch::act(obs,a);return {a[0],a[1],a[2],a[3],a[4]};
}
#elif RIVAL==4
#define main trained_opus_main
#include "../meow-ai-arena/soccer-train/bots/claude-opus-5.5/player.cpp"
#undef main
static void init_rival(){
    if(USE_MIRROR || SAVE_MARGIN>=0 || !USE_SURE)std::abort();
    weights::init();
    for(int i=0;;++i){
        auto name="l"+std::to_string(i);
        auto w=name+".w",b=name+".b";
        bool found=false;
        for(const auto& t:weights::ALL)found=found||w==t.name;
        if(!found)break;
        NET.push_back({weights::find(w.c_str()),weights::find(b.c_str())});
    }
}
static soccer::Action opponent(const soccer::Obs& o){
    long long r[30]={o.t,o.left,o.my_score,o.opp_score,o.mate_msg,o.bx,o.by,o.bvx,o.bvy};
    for(int j=0;j<4;++j){auto& b=o.pl[j];auto row=r+9+5*j;
        row[0]=b.x;row[1]=b.y;row[2]=b.vx;row[3]=b.vy;row[4]=b.cd;}
    r[29]=o.idx;float f[ft::NF],z[ft::N_OUT];ft::features(r,f);forward(f,z);
    int mv=0,kk=0;for(int i=1;i<ft::N_MOVE;++i)if(z[i]>z[mv])mv=i;
    for(int i=1;i<ft::N_KICK;++i)if(z[ft::N_MOVE+i]>z[ft::N_MOVE+kk])kk=i;
    if(f[ft::CANKICK_IDX]<.5f)kk=0;
    const auto& tab=ft::tables();long long kx=tab.kk[kk][0],ky=tab.kk[kk][1],sx,sy;
    if(f[ft::CANKICK_IDX]>.5f&&ft::sure_goal(r,SURE_MARGIN,sx,sy)){kx=sx;ky=sy;}
    return {tab.mv[mv][0],tab.mv[mv][1],kx,ky,0};
}
#endif
int main(int argc,char** argv){
    if(argc<5)return 2;
    int seed=std::atoi(argv[1]),side=std::atoi(argv[2]),mode=std::atoi(argv[3]),steps=std::atoi(argv[4]);
    soccer::Game game(soccer::Config{},seed,0);
    init_rival();PerimeterExpert wing[2];DefensePerimeter classic[2];MotorCircuit motor[2];
    if(const char* values=std::getenv("PERIMETER_SHAPE")){
        auto& p=wing[0].shape;
        if(std::sscanf(values,"%lf,%lf,%lf,%lf,%lf,%lf,%lf",&p.head,&p.tail,&p.normal,&p.pace,&p.tap,&p.finish,&p.boost)!=7)return 3;
        wing[1].shape=p;
    }
    if(std::getenv("PERIMETER_PIN")){
        int pin=std::atoi(std::getenv("PERIMETER_PIN"));
        auto flip=[&](int x){return side?12000-x:x;};
        game.bx=flip(pin);game.by=150;
        for(int i=0;i<2;++i){int j=side*2+i;game.px[j]=flip(pin+(i?-317:317));game.py[j]=345;}
    }
    int touch=0,steal=0,last=0;
    for(int k=0;k<steps&&!game.over;++k){
        soccer::Action a[4];
        for(int j=0;j<4;++j){
            auto o=game.observe(j);
            if(j/2!=side){a[j]=opponent(o);continue;}
            auto f=to_frame(o);auto p=plan(f);
            if(mode==1){classic[j%2].adjust(f,p,true,f.left<=8);}
            if(mode>=2){wing[j%2].variant=mode;wing[j%2].adjust(f,p);}
            if(!f.t)motor[j%2].reset();
            std::array<float,MotorCircuit::WIDTH> z{};
            motor[j%2].step(motor_sensors(f,p),z);
            auto v=motor_readout(z,false);
            a[j]={v[0],v[1],p.kx,p.ky,p.msg};
        }
        int holder=-1;
        for(int j=0;j<4;++j){
            if(!game.cd[j]&&(a[j].kx||a[j].ky)&&std::hypot(game.bx-game.px[j],game.by-game.py[j])<=500){
                holder=j/2;if(holder!=side&&last==side)++steal;if(holder==side)++touch;last=holder;
            }
        }
        if(argc>5) {
           std::cout<<k<<','<<game.score[side]<<','<<game.score[1-side]<<','<<game.bx<<','<<game.by;
           for(int j=0;j<4;++j)std::cout<<','<<game.px[j]<<','<<game.py[j]<<','<<a[j].kx<<','<<a[j].ky;
           std::cout<<'\n';
        }
        game.step(a);
    }
    std::cout<<seed<<','<<side<<','<<mode<<','<<game.score[side]<<','<<game.score[1-side]<<','<<touch<<','<<steal<<'\n';
}
