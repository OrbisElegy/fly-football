#pragma once
// For an imminent opposing release, evaluate both defenders together. A shot
// is covered when either runner can contact a sampled ball position before it
// crosses the goal. The calculation uses the kit's integer ball trajectory.
struct ContestPlanner {
    static constexpr int moves=17, rays=13;
    struct Vec {double x,y;};
    static Vec option(int id) {
        if(!id)return {0,0};double a=(id-1)*6.283185307179586/16.;
        return {39.8*std::cos(a),39.8*std::sin(a)};
    }
    void adjust(const Frame& f,Plan& p){
        const auto& geo=field::geo;
        auto table=field::reach_table(f);
        field::Path free;int goal=field::trajectory(f,int(f.bvx),int(f.bvy),free);
        int eta[4];for(int i=0;i<4;++i)eta[i]=field::arrival(free,table[i],f.p[i].cd);
        int e=std::min(eta[2],eta[3]),our=std::min(eta[0],eta[1]);
        if(our==0){
            if(e==0 && !eta[0]){
                double dx=12050-f.bx,dy=std::clamp(f.by,3150.,4850.)-f.by;
                double scale=798./std::max(1.,std::hypot(dx,dy));
                p.kx=std::lround(dx*scale);p.ky=std::lround(dy*scale);
            }
            return;
        }
        if(goal<0 || e>9 || e>our || f.bx>7200)return;
        int from=std::min(e,int(free.size())-1);
        Frame at=f;at.bx=free[from].x;at.by=free[from].y;
        if(at.bx<350||at.bx>7550)return;
        std::array<double,rays> weights{};
        double danger[2][moves][rays]{};
        const int commit=std::clamp(e+2,2,5);
        for(int ray=0;ray<rays;++ray){
            bool bank=ray>=9;
            double y=bank?(ray%2?3300.:4700.):3020.+245.*ray;
            if(bank){double wall=ray>=11?7850.:150.;y=wall+(wall-y)/.8;}
            double dx=-45.-at.bx,dy=y-at.by,scale=799./std::hypot(dx,dy);
            field::Path flight;
            if(field::trajectory(at,int(std::lround(dx*scale)),int(std::lround(dy*scale)),flight)>=0)continue;
            weights[ray]=bank?.4:1.;
            for(int j=0;j<2;++j)for(int a=0;a<moves;++a){
                auto v=option(a);const auto& b=f.p[j^f.idx];double gap=1e8;
                for(int t=1;t<int(flight.size()) && e+t<=30;++t){
                    int k=e+t,c=std::min(commit,k),rem=k-c;
                    double steering=(geo.radius[k]-geo.radius[rem])/39.3;
                    double cx=std::clamp(b.x+b.vx*geo.coast[k]+steering*v.x,300.,11700.);
                    double cy=std::clamp(b.y+b.vy*geo.coast[k]+steering*v.y,300.,7700.);
                    double d=std::hypot(cx-flight[t].x,cy-flight[t].y)-.80*geo.radius[rem]-(b.cd<=k?475.:420.);
                    gap=std::min(gap,d);
                }
                danger[j][a][ray]=1./(1.+std::exp(-std::clamp(gap/135.,-25.,25.)));
            }
        }
        double best=1e20;int take[2]{};
        for(int a=0;a<moves;++a)for(int b=0;b<moves;++b){
            double worst=0,loss=0;
            for(int ray=0;ray<rays;++ray){
                double risk=weights[ray]*std::min(danger[0][a][ray],danger[1][b][ray]);
                worst=std::max(worst,risk);loss+=risk;
            }
            loss+=3*worst;
            for(int j=0;j<2;++j){
                const auto& runner=f.p[j^f.idx];auto v=option(j?b:a);
                double gx=std::clamp(at.bx*.22,380.,1600.);
                double gy=4000+(at.by-4000)*gx/std::max(600.,at.bx);
                double d=std::hypot(runner.x+runner.vx*4.+v.x*5-gx,runner.y+runner.vy*4.+v.y*5-gy);
                loss+=.000035*d;
            }
            if(loss<best){best=loss;take[0]=a;take[1]=b;}
        }
        auto v=option(take[f.idx]);const auto& me=f.p[0];
        p.tx=me.x+4*me.vx+26*v.x;p.ty=me.y+4*me.vy+26*v.y;
    }
};
