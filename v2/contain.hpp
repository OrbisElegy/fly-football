#pragma once
#include "defense_predict.hpp"

struct Contain {
    bool defending=false;
    void adjust(const Frame& f,Plan& p,int mode) {
        const Body& front=f.p[f.idx];
        const bool restart=f.bx==6000&&f.bvx==0&&f.bvy==0&&f.p[f.idx^1].x==2000&&
                           front.vx==0&&front.vy==0&&f.p[2].vx==0&&f.p[2].vy==0;
        if(restart) defending=front.x==4500;
        if(!defending||f.my!=f.opp) return;
        auto distance=[&](int j){return std::hypot(f.p[j].x-f.bx,f.p[j].y-f.by);};
        const double enemy=std::min(distance(2),distance(3));
        const bool safe=std::min(distance(0),distance(1))<=500&&enemy>620;
        if(safe){defending=false;return;}
        const auto& me=f.p[0];
        auto reach=field::reach_table(f);
        field::Path path;
        int goal=field::trajectory(f,int(f.bvx),int(f.bvy),path);
        int eta[4];
        for(int i=0;i<4;++i) eta[i]=field::arrival(path,reach[i],f.p[i].cd);
        int nearest=eta[0]<eta[1]||(eta[0]==eta[1]&&(distance(0)<distance(1)||
                        (distance(0)==distance(1)&&f.idx==0)))?0:1;
        int their=eta[2]<eta[3]||(eta[2]==eta[3]&&distance(2)<=distance(3))?2:3;
        auto target=[&](double x,double y,int t) {
            int h=std::clamp(t,1,field::horizon);
            p.tx=x-(field::geo.coast[h]-4)*me.vx;
            p.ty=y-(field::geo.coast[h]-4)*me.vy;
        };
        bool predicted=false;
        if(eta[their]==0 && (mode&4)) {
            auto guesses=predict_opponent_kick(f,their);
            auto k=guesses.front();
            if(std::hypot(k.kx,k.ky)>55) {
                goal=field::trajectory(f,int(std::round(k.kx)),int(std::round(k.ky)),path);
                for(int i=0;i<4;++i)eta[i]=field::arrival(path,reach[i],i==their?6:f.p[i].cd);
                nearest=eta[0]<eta[1]||(eta[0]==eta[1]&&distance(0)<=distance(1))?0:1;
                their=eta[2]<=eta[3]?2:3;
                predicted=true;
            }
        }
        const int run=std::clamp(eta[0],1,int(path.size())-1);
        const bool loose=enemy>1150 && (!predicted||f.bvx!=0||f.bvy!=0);
        const int type=mode&3;
        if(!nearest&&(goal<0 || loose || eta[0]+(type==1?-2:1)<=eta[their])) {
            target(path[run].x,path[run].y,run);
            return;
        }
        const auto& origin=path[std::min(eta[their],int(path.size())-1)];
        const auto& attacker=f.p[their];
        const double projected=attacker.y+3*attacker.vy;
        if(type==1 && !nearest) {
            double d=std::max(1.,std::hypot(origin.x,origin.y-4000.));
            target(origin.x-630.*origin.x/d,origin.y-630.*(origin.y-4000.)/d,std::max(2,eta[their]));
        } else if(type==2 && f.idx==0) {
            const auto& receiver=f.p[5-their];
            target(.62*origin.x+.38*receiver.x-470,
                   .62*origin.y+.38*(receiver.y+2*receiver.vy),6);
        } else if(type==3 && !nearest) {
            target(std::clamp(.63*origin.x-290.,410.,5300.),
                   4000.+.6*(projected-4000.),5);
        } else {
            const double depth=std::clamp((mode&8)?.32*origin.x: .085*origin.x,310.,(mode&8)?2400.:690.);
            bool upper=f.p[0].y<f.p[1].y||(f.p[0].y==f.p[1].y&&f.idx==0);
            double base=4000.+(type==0?(upper?-535.:535.):0.);
            p.tx=depth;p.ty=base+(origin.y-base)*depth/std::max(600.,double(origin.x));
        }
    }
};
