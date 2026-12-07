"""Inspect the measured geometry and player actions during long sideline holds."""
import json
import math
import sys
from collections import Counter
from pathlib import Path
from statistics import median

def metrics(path,seat):
    frames={};actions={};kicks=Counter()
    for line in path.read_text(encoding="utf8").splitlines():
        a=line.split()
        if a[0]=="S":
            t,sa,sb,x,y,vx,vy,*players=map(int,a[1:])
            pl=[players[j:j+5] for j in range(0,20,5)]
            ep=pl[2*(1-seat):2*(1-seat)+2]
            near=max(math.hypot(p[0]-x,p[1]-y) for p in ep)
            frames[t]=(x,y,vx,vy,pl,near<=650 and min(y,8000-y)<=390 and math.hypot(vx,vy)<=150)
        elif a[0].isdigit():actions[int(a[0])]=[list(map(int,z.split())) for z in line.split("|")[1:]]
        elif a[0]=="EV" and a[2]=="kick":kicks[int(a[1]),int(a[3])]+=1
    best=[];run=[]
    for t,f in frames.items():
        run=run+[t] if f[-1] else []
        if len(run)>len(best):best=run
    d={}
    def put(k,v):d.setdefault(k,[]).append(v)
    def q(l):
        s=sorted(l)
        return [round(v,2) for v in (s[0],s[len(s)//10],median(s),s[int(len(s)*.90)],s[-1])]
    for t in best:
        if t>=1200:continue
        x,y,vx,vy,pl,_=frames[t];side=1 if y<4000 else -1
        put("ball_x",x);put("ball_wall_depth",min(y,8000-y));put("ball_speed",math.hypot(vx,vy))
        for team,first in (("own",2*seat),("enemy",2*(1-seat))):
            elig=0;contact=0;normal=[]
            for j in [first,first+1]:
                tag=team+str(j%2)+"_";px,py,pvx,pvy,cd=pl[j];dx=x-px;dy=y-py;distance=math.hypot(dx,dy)
                put(tag+"x",px);put(tag+"y",py);put(tag+"distance",distance);put(tag+"nx",dx/distance);put(tag+"ny_toward_inside",side*dy/distance)
                put(tag+"acc_x",actions[t][j][0]*([1,-1][j//2]));put(tag+"acc_in",actions[t][j][1]*side)
                normal.append([dx/distance,side*dy/distance])
                e=int(distance<=500 and cd==0);put(tag+"eligible",e);elig+=e;contact+=distance<=450
                put(tag+"actual_kicks",kicks[t,j])
            put(team+"_all_contact",int(contact==2));put(team+"_available",elig);put(team+"_net_nx",sum(p[0] for p in normal));put(team+"_net_ny",sum(p[1] for p in normal))
    return dict(path=str(path),seat=seat,first=best[0],last=best[-1],frames=len(best),quantiles={k:q(a) for k,a in d.items()},counts={k:dict(Counter(a)) for k,a in d.items() if any(n in k for n in ("actual_kicks","available","eligible","all_contact"))})

if __name__=="__main__":
    dest=Path("runs/v5/scout")
    f0=next(Path("runs/v5/trials/cea3e8a9755e").glob("b_4629e826dce4-*-952947511-0.txt"))
    targets=[(f0,0)]+[(next(dest.rglob(i+".txt")),s) for i,s in (("m_c73444285be1f8bc",0),("m_8f4d91a6ba9efd0c",0),("m_ea3cdc048691f87a",0),("m_e073d9cb70ff4a71",1))]
    result=[metrics(f,s) for f,s in targets]
    (dest/"pin-metrics.json").write_text(json.dumps(result,indent=2),encoding="utf8")
    for z in result:
        print(z["path"],z["first"],z["last"],z["quantiles"]["ball_x"],z["quantiles"]["ball_wall_depth"])
