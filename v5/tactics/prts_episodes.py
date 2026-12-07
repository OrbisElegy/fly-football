import json
from collections import Counter,defaultdict
from pathlib import Path
from math import hypot
from episodes import match

root=Path(__file__).resolve().parents[2];out=root/"runs/v5/tactics/prts"
out.mkdir(exist_ok=True,parents=True)
rows=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
detail=[];totals=defaultdict(Counter);audit=defaultdict(Counter)
for m in rows:
    us=m["seat"];states,es=match(root/m["path"],us)
    conf=0;until=-1;side=1;segments=0;prev=False;frames=0
    for j,(x,y,vx,vy,pl) in states.items():
        if j>=1200:break
        sign=1 if y<4000 else -1;d=min(y,8000-y);a,b=pl[2*(1-us):2*(1-us)+2]
        if us:x=12000-x;vx=-vx;a=[12000-a[0],*a[1:]];b=[12000-b[0],*b[1:]]
        moving=d<=250 and 1250<x<10600 and (a[0]-x)*(b[0]-x)<0 and max(abs(a[0]-x),abs(b[0]-x))<610 and max(abs(a[1]-y),abs(b[1]-y))<490 and -190<vx<-38 and abs(vy)<115
        conf=conf+1 if moving and sign==side else max(0,conf-2)
        if conf>=5:until=j+8;side=sign
        on=j<=until and d<=450 and x>=1150
        if not on and not moving:side=sign
        segments+=on and not prev;frames+=on;prev=on
    if frames:audit[m['name']].update(matches=1,segments=segments,frames=frames)
    if m["name"]!="PRTS":continue
    for e in es:
        if not e["kicks"]:continue
        raw=e["kicks"][0];kx,ky=raw[3:5]
        kind=("own" if e["owner"] else "fast_bank" if abs(ky)>700 else "slow_diagonal" if 180<abs(ky)<370 and kx>150 else "direct" if kx<-700 else "other")
        result="gf" if e["winner"] is True else "ga" if e["winner"] is False else "end"
        totals[kind][result]+=1
        detail.append(dict(match=m["id"],seed=m["seed"],seat=us,t=e["t"],age=e.get("goal",1200)-e["t"],kind=kind,outcome=result,kicks=len(e["kicks"])))
result=dict(possessions=detail,by_type=totals,moving_trigger_all_opponents=audit)
(out/"episodes.json").write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding="utf8")
print("types",dict(totals));print("trigger",dict(audit))
