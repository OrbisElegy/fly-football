"""Screen staging locations with analytic reach discs before the earliest rival touch."""
from pathlib import Path
import sys,json,math
import numpy as np
from itertools import product
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/"v5/tactics"))
from episodes import match
out=root/"runs/v5/perf/branch-search"
cases=json.loads((out/"cases.json").read_text())
train=[r for r in cases if r["seed"]==1580016763]
cache={}
def states(r):
    k=r["path"],r["seat"]
    if k not in cache:cache[k]=match(root/k[0],k[1])[0]
    return cache[k]
def player(s,index,side):
    x,y,vx,vy,_=s[4][index]
    return np.array([x if side==0 else 12000-x,y]),np.array([vx*(1-2*side),vy])
H=19
coast=np.cumsum([0]+[.9**t for t in range(H-1)])
acc=np.cumsum(40*coast)
def ball(r,k):
    s=states(r)[r["start"]+r["second"]];x=s[0] if not r["seat"] else 12000-s[0];y=s[1]
    vx,vy=k[0],k[1]*r["sign"];a=[]
    for i in range(H):
        a.append((x,y));x+=vx;y+=vy
        if y<150:y=150;vy=int(abs(vy)*.8)
        if y>7850:y=7850;vy=-int(abs(vy)*.8)
        if x<150 or x>11850:break
        vx=int(vx*.97);vy=int(vy*.97)
    return np.array(a)
def deadline(r,tr):
    us=r["seat"];s=states(r)[r["start"]+r["second"]]
    x=np.arange(len(tr))
    first=len(tr)
    for idx in (0,1):
        p,v=player(s,2*(1-us)+idx,us)
        can=(np.linalg.norm(tr-p-coast[x,None]*v,axis=1)<=500+acc[x]+8*x)
        valid=np.flatnonzero(can & (x>=(1 if idx==0 else 6)))
        if len(valid):first=min(first,valid[0])
    return first

def arrivals(configs,slot,r,paths):
    t=r["start"];n=r["second"];us=r["seat"];sign=r["sign"];st=states(r)
    p,v=player(st[t+1],2*us+slot,us)
    p=np.broadcast_to(p,(len(configs),2)).copy();v=np.broadcast_to(v,p.shape).copy()
    cfg=np.array(configs);z=np.zeros(len(cfg))
    for j in range(1,n+1):
        b,vel=player(st[t+j],2*(1-us),us)
        wait=cfg[:,0]>j
        target=np.column_stack([np.where(cfg[:,1],b[0]+cfg[:,4]*vel[0]+cfg[:,2],cfg[:,2]),
                                np.where(cfg[:,1],b[1]+cfg[:,4]*vel[1],st[t][1])+sign*cfg[:,3]])
        target=np.where(wait[:,None],np.broadcast_to(player(st[t+j],2*us+slot,us)[0],p.shape),target)
        delta=(target-p)*.22-v
        delta=delta/np.maximum(1,np.linalg.norm(delta,axis=1)/40)[:,None]
        p=p+v+delta;v=(v+delta)*.9
    mats=[]
    for tr,dl in paths:
        ts=np.arange(1,dl)
        # The second pass is observed one frame after the ball leaves the passer.
        if len(ts):
            gap=np.linalg.norm(tr[ts,None,:]-p[None,:,:]-coast[ts,None,None]*v[None,:,:],axis=2)-(470+acc[ts])[:,None]
            mats.append(np.min(gap,axis=0))
        else:mats.append(np.full(len(cfg),1e4))
    return np.array(mats)
normal=[(delay,0,x,y,0) for delay in (1,6,10) for x in (1500,2500,3500,4500,5500,6500,7500) for y in (-1800,-900,0,900,1800)]
mark=[(delay,1,x,y,lead) for delay in (1,6) for x in (-800,-300,100,500) for y in (-700,0,700) for lead in (0,4,8)]
configs=normal+mark
xs=[[],[]]
for r in train:
    branches=list(r["branches"].items())
    paths=[]
    for name,k in branches:
        if name not in ("actual","train_flat","train_same","train_opposite"):continue
        tr=ball(r,k)
        paths.append((tr,deadline(r,tr)))
    for i in (0,1):xs[i].append(arrivals(configs,i,r,paths))
a,b=[np.asarray(v)<0 for v in xs]
scores=[]
for i,fc in enumerate(configs):
    success=a[:,:,i,None] | b
    robust=np.all(success,axis=1).mean(axis=0)
    count=success.mean(axis=(0,1))
    worst=success.mean(axis=0).min(axis=0)
    for j in range(len(configs)):scores.append((2*robust[j]+worst[j]+count[j],robust[j],worst[j],count[j],i,j))
scores.sort(reverse=True)
chosen=[]
for row in scores:
    i,j=row[-2:];fc,rc=configs[i],configs[j]
    if any(abs(fc[2]-f[2])+abs(rc[2]-b[2])+abs(fc[3]-f[3])+abs(rc[3]-b[3])<900 and fc[1]==f[1] and rc[1]==b[1] for f,b in chosen):continue
    chosen.append([fc,rc])
    if len(chosen)==4:break
print("training upper-screen top",scores[0],"positions",chosen)
(out/"selected.json").write_text(json.dumps(chosen))
