"""Compare recorded decisions against the immediate-bank defense on the same seed."""
import json
from pathlib import Path
import statistics
import sys

root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/"v5/tactics"))
from episodes import match
out=root/"runs/v5/perf/opponent-review"
index=json.loads((out/"index.json").read_text())
records=[]
for tag in ("ranked","cea3e8a9755e","6742cda867a3"):
    for us in (0,1):
        p=next(root/r["path"] for r in index if r["seed"]==1580016763 and r["seat"]==us) if tag=="ranked" else next((root/"runs/v5/trials"/tag).glob(f"b_4c559e88ca13*1580016763-{us}.txt"))
        states,episodes=match(p,us)
        for e in episodes:
            t=e["t"];g=states[t];ks=e["kicks"];end=e.get("goal",1200)
            own=e["owner"]
            kicks=[[k[0]-t,*k[1:]] for k in ks]
            first=ks[0] if ks else None
            bank=bool(not own and first and not first[1] and first[0]==t and first[3]>0 and abs(first[4])>=700)
            rec=dict(tag=tag,seat=us,t=t,y=g[1],owner=own,winner=e["winner"],goal_age=end-t,bank=bank,kicks=kicks)
            if bank:
                sign=1 if first[4]>0 else -1
                second=next((k for k in ks[1:] if not k[1]),None)
                third=next((k for k in ks[2:] if not k[1]),None)
                rec["k2"]=None if not second else [second[0]-t,second[3],sign*second[4],second[5],sign*(second[6]-g[1])]
                rec["k3"]=None if not third else [third[0]-t,third[3],sign*third[4],third[5],sign*(third[6]-g[1])]
                rec["first_touch"]=next((k[0]-t for k in ks if k[1]),None)
                distances=[]
                for j in range(t,min(end+1,1200)):
                    bx,by,_,_,players=states[j]
                    distances.append(min((((px-bx)**2+(py-by)**2)**.5,j-t,slot) for slot,(px,py,_,_,cd) in enumerate(players[us*2:us*2+2]) if cd==0) if any(pp[4]==0 for pp in players[us*2:us*2+2]) else (1e5,j-t,0))
                rec["earliest_reachable"]=next((d[1] for d in distances if d[0]<=500.),None)
                rec["min_distance"]=round(min(distances)[0])
            records.append(rec)
def describe(g):
    for k in ("k2","k3"):
        a=[x[k] for x in g if x[k]]
        print(k,"delta projection medians",*[round(statistics.median(c)) for c in zip(*a)],"return sign + / -",sum(x[2]>0 for x in a),sum(x[2]<0 for x in a))
for tag in ("ranked","cea3e8a9755e","6742cda867a3"):
    es=[e for e in records if e["tag"]==tag]
    for which in ("own","bank","other"):
        g=[e for e in es if ("own" if e["owner"] else "bank" if e["bank"] else "other")==which]
        print(tag,which,len(g),"GF",sum(e["winner"] is True for e in g),"GA",sum(e["winner"] is False for e in g))
        if which=="bank":
            describe(g)
            print("reachable, kicked",sum(r["earliest_reachable"]!=None for r in g),sum(r["first_touch"]!=None for r in g))
            for e in [x for x in g if x["seat"]==1][:2]:print(e["t"],e["y"],e["k2"],e["k3"],e["min_distance"],e["goal_age"])
base=[e for e in records if e["tag"]=="ranked" and e["bank"]]
new=[e for e in records if e["tag"]=="6742cda867a3" and e["bank"]]
for a in base:
    for b in new:
        if a["seat"]==b["seat"] and a["y"]==b["y"]:
            print("same restart",a["seat"],a["t"],b["t"],a["y"],"1",a["kicks"][0][3:5],b["kicks"][0][3:5],"2",a["k2"],b["k2"],"3",a["k3"],b["k3"])
(out/"private-comparison.json").write_text(json.dumps(records,ensure_ascii=False),encoding="utf8")
