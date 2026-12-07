"""Freeze seed-isolated immediate-pass observations and branching probes."""
from pathlib import Path
from collections import defaultdict
import json
import math
import sys
from statistics import median

root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/"v5/tactics"))
from episodes import match
out=root/"runs/v5/perf/branch-search"
out.mkdir(exist_ok=True)
old=root/"runs/v5/perf/opponent-review"
rows=json.loads((old/"index.json").read_text())
files=[("v4",r["seed"],r["seat"],root/r["path"]) for r in rows]
for h in ("cea3e8a9755e","6742cda867a3"):
    for seat in (0,1):
        files.append((h[:4],1580016763,seat,next((root/"runs/v5/trials"/h).glob(f"b_4c559e88ca13*1580016763-{seat}.txt"))))
cases=[]
for ver,seed,seat,p in files:
    states,episodes=match(p,seat)
    for ep in episodes:
        ks=ep["kicks"];t=ep["t"]
        if ep["owner"] or len(ks)<2 or ks[0][0]!=t or ks[0][3]<0 or abs(ks[0][4])<700:continue
        x,y,_,_,pl=states[t]
        sign=1 if ks[0][4]>0 else -1
        signature=(seed,seat,y,pl[2*seat][1],pl[2*seat+1][1],sign)
        assert (ks[1][1],ks[1][2])==(False,1)
        vx,vy=ks[1][3],sign*ks[1][4]
        cases.append(dict(id=len(cases),version=ver,seed=seed,seat=seat,sign=sign,path=p.relative_to(root).as_posix(),start=t,
                          second=ks[1][0]-t,own=[vx,vy],signature=signature))
train=[r for r in cases if r["seed"]==1580016763]
def family(k):
    x,y=k
    return "flat" if abs(y)<300 else "same" if y>0 else "opposite"
centers={}
for f in ("flat","same","opposite"):
    a=[r["own"] for r in train if family(r["own"])==f]
    cx,cy=median(z[0] for z in a),median(z[1] for z in a)
    centers[f]=min(a,key=lambda z:(z[0]-cx)**2+(z[1]-cy)**2)
for r in cases:
    a={"actual":r["own"]}
    for q in train:
        if r["signature"]==q["signature"]:a["paired_"+q["version"]]=q["own"]
    a.update({"train_"+k:v for k,v in centers.items()})
    for deg in (-38,-20,22,38):
        a["unseen_"+str(deg)]=[round(-800*math.cos(math.radians(deg))),round(800*math.sin(math.radians(deg)))]
    r["branches"]=a
for split,rows in (("train",train),("hold",[r for r in cases if r["seed"]!=1580016763])):
    (out/(split+".list")).write_text("\n".join(f"{r['id']} {r['path']} {r['seat']} {r['start']} {r['second']} {r['sign']} "+ " ".join(f"{k} {v[0]} {v[1]}" for k,v in r["branches"].items()) for r in rows))
(out/"cases.json").write_text(json.dumps(cases,indent=1))
print(len(train),len(cases)-len(train),centers)
