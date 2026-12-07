import json
import math
from collections import Counter
from pathlib import Path
from review import DEST,ROOT,read,save

def triggers(path,seat):
    quiet,edge0,end,anchor=0,0,-1,0
    spans=[]
    for line in path.read_text(encoding="utf8").splitlines():
        if not line.startswith("S "):continue
        t,a,b,x,y,vx,vy,*p=map(int,line.split()[1:])
        if t==1200:continue
        if not t or [a,b][seat]>=[a,b][1-seat]:
            quiet,edge0,end,anchor=0,0,-1,0
            continue
        depth=min(y,8000-y);edge=1 if y<4000 else -1
        foe=10*(1-seat);dx=p[foe]-x;pdx=p[foe+5]-x
        trapped=(depth<=235 and 1400<x<10600 and dx*pdx<0 and abs(dx)<480 and abs(pdx)<480 and
                 abs(p[foe+1]-y)<285 and abs(p[foe+6]-y)<285 and math.hypot(vx,vy)<118)
        if not trapped or edge!=edge0 or abs(x-anchor)>210:quiet=0;anchor=x
        if trapped:
            quiet+=1
            if quiet>=20:end=t+58
        edge0=edge
        if depth>1050:quiet=0;end=-1
        if t>end:continue
        if spans and spans[-1][1]==t-1:spans[-1][1]=t
        else:spans.append([t,t])
    return spans

if __name__=="__main__":
    rows={}
    for path in [DEST/"index.json",*DEST.glob("snapshots/*/new-episodes.json")]:
        for z in read(path):
            rows[z["id"]]=z
    result=[]
    for z in rows.values():
        s=triggers(ROOT/z["path"],z["seat"])
        result.append(dict(id=z["id"],name=z["name"],seat=z["seat"],spans=s))
    save(DEST/"pin-trigger-audit.json",result)
    print(len(result),Counter(z["name"] for z in result if z["spans"]))
