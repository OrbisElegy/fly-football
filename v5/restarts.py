"""Summarize actual first-release choices and the next goal on each possession."""
from collections import Counter, defaultdict
import json
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]


def episodes(row):
    side=row["seat"]
    result=[]
    for line in (ROOT/row["path"]).read_text(encoding="utf8").splitlines():
        if not line.startswith("EV "):continue
        _,tick,event,*a=line.split()
        t=int(tick)
        if event=="kickoff":
            result.append(dict(t=t,us=int(a[0])==side,score=[0,0],k=[],end=1200,goal=0))
        if event=="kick":
            pos,x,y=map(int,a[:3])
            result[-1]["k"].append((t,pos//2==side,pos%2,x*(1-2*side),y))
        if event=="goal":
            r=result[-1];r["end"]=t;r["goal"]=1 if int(a[0])==side else -1
    return result


def style(r):
    if not r["k"]:return "no kick"
    _,ours,_,x,y=r["k"][0]
    if x>550:return "forward"
    if abs(y)>600:return "bank"
    if x<-100 and abs(y)<380:return "back"
    return "other"


if __name__=="__main__":
    folder=ROOT/"runs/v5/scout"
    groups=defaultdict(Counter)
    per=defaultdict(list)
    for row in json.loads((folder/"index.json").read_text(encoding="utf8")):
        if not (ROOT/row["path"]).exists():continue
        for e in episodes(row):
            groups[row["name"]][e["us"],e["goal"]]+=1
            if e["us"]:per[row["name"]].append((row["seed"],row["seat"],e["t"],e["end"]-e["t"],e["goal"],style(e),e["k"][:1]))
    for name,c in groups.items():
        print(name,"own/enemy next W,D,L",[[c[own,res] for res in (1,0,-1)] for own in (True,False)],
              "own types",dict(Counter((r[5],r[4]) for r in per[name])))
        print("own conceded examples",[(s,side,t,dt,k) for s,side,t,dt,g,_,k in per[name] if g<0][:4])
