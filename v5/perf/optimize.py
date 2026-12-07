"""Apply arithmetic-preserving runtime changes to a packed V4-compatible entry."""
from pathlib import Path
import argparse


def replace_once(source,before,after):
    if source.count(before)!=1:
        raise ValueError(before[:100])
    return source.replace(before,after)


def optimize(source):
    source=source.replace('#include "soccer.hpp"','#if defined(__GNUC__) && !defined(__clang__)\n#pragma GCC optimize ("O3","no-math-errno")\n#endif\n#include "soccer.hpp"',1)
    source=replace_once(source,'            motor.reset();attack={};classic={};wing={};pressure={};',
                        '            (void)attacking_expert_ns::tab();\n            motor.reset();attack={};classic={};wing={};pressure={};')
    source=replace_once(source,'        auto p=plan(f);\n        bool planned=false;',
                        '        Plan p{};\n        if(f.t<FLY_SCOUT_TICKS || carrying)p=plan(f);\n        bool planned=false;')
    source=replace_once(source,'    double kick_value(Kick k, int shooter, Offer& off) {','''    int first_kick_time(const Route& path,int player,int cooldown) const {
        const auto& T=tab();
        const auto& distance=player<2?T.R_fly:T.R_opp;
        for(int t=cooldown;t<=path.end;++t){
            V delta=path.state[t].pos()-reach_center[player][t];
            double r=distance[t]+500.;
            if(delta.sq()<=r*r)return t;
        }
        return HORIZON+12;
    }
    double kick_value(Kick k, int shooter, Offer& off) {''')
    beg=source.index('        Intercept it0 = intercept_route(path, shooter, 6);')
    end=source.index('        int them_t = std::min(e0, e1);',beg)
    source=source[:beg]+'''        int mate_id=shooter^1;
        int t0=first_kick_time(path,shooter,6);
        int t1=first_kick_time(path,mate_id,std::max(1,p[mate_id].cd));
        int us_who=t0<t1?shooter:mate_id;
        Intercept us{};
        us.t=std::min(t0,t1);
        if(us.t<=path.end){
            us.point=path.state[us.t].pos();
            if(t0==t1 && gap(shooter,t0,us.point)<gap(mate_id,t1,us.point))us_who=shooter;
        }else{
            auto a=intercept_route(path,shooter,6);
            auto b1=intercept_route(path,mate_id,std::max(1,p[mate_id].cd));
            us_who=a.gap<b1.gap?shooter:mate_id;
            us=us_who==shooter?a:b1;
        }
        int e0=first_kick_time(path,2,std::max(1,p[2].cd));
        int e1=first_kick_time(path,3,std::max(1,p[3].cd));
'''+source[end:]
    # Rate the same already-constructed route instead of rebuilding the entire path.
    a=source.index('        if (path.goal != 1) return -1e9;',source.index('    double rate_finish('))
    source=source[:a]+'''        return rate_finish_path(path,shooter,strict_unstoppable);
    }
    double rate_finish_path(const Route& path,int shooter,bool strict_unstoppable) {
'''+source[a:]
    source=replace_once(source,'off.shot = rate_finish(shooter, k, run);','off.shot = rate_finish_path(path,shooter,false);')
    probe=(Path(__file__).resolve().parent/'probe.inc').read_text(encoding='utf8')
    source=replace_once(source,'struct FlyMotorInverse {',probe+'\nstruct FlyMotorInverse {')
    a=source.index('        auto test = [&](double tx, double ty) {',source.index('struct FlyMotorInverse {'))
    b=source.index('        if (mag < 1.0)',a)
    source=source[:a]+'''        const ProbeBatch batch(shadow);
        std::array<V,24> targets{};
        int used=0;
        auto test=[&](double tx,double ty){targets[used++]={tx,ty};};
        auto evaluate=[&](){
            for(int start=0;start<used;start+=4){
                int moves[4][2];
                batch.predict(f,targets,start,used,moves);
                for(int j=0;j<4 && start+j<used;++j){
                    double dx=moves[j][0]-acc_des.x,dy=moves[j][1]-acc_des.y;
                    double err=dx*dx+dy*dy;
                    if(err<best_err){
                        best_err=err;
                        best_tx=targets[start+j].x;
                        best_ty=targets[start+j].y;
                    }
                }
            }
            used=0;
        };
'''+source[b:]
    source=replace_once(source,'        if (best_err > 2.0) {','        evaluate();\n        if (best_err > 2.0) {')
    source=replace_once(source,'        out.tx = best_tx;','        evaluate();\n        out.tx = best_tx;')
    return source


if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('source',type=Path)
    p.add_argument('output',type=Path)
    a=p.parse_args()
    a.output.write_bytes(optimize(a.source.read_text(encoding='utf8')).encode())
