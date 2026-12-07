import json
from pathlib import Path
import subprocess
from collections import Counter
from review import ROOT,DEST,episodes,save
import argparse

p=argparse.ArgumentParser()
p.add_argument("source",type=Path)
p.add_argument("folder",type=Path)
a=p.parse_args()
exe=DEST/"actual-routes"
subprocess.run(["g++","-O2","-std=c++17","-I",str(ROOT/"v4"),"-I",str(ROOT/"kit"),
                '-DENTRY="'+str(a.source.resolve())+'"',str(ROOT/"v5/scout/actual_routes.cpp"),"-o",exe],check=True)
data=[]
for path in sorted(a.folder.glob("b_*.txt")):
    g=json.loads(path.with_suffix(".json").read_text(encoding="utf8"));seat=int(g["swap_seats"])
    d=episodes(dict(id=g["test_game_id"],name=g["opponent_name"],seat=seat,path=path.resolve().relative_to(ROOT).as_posix()))
    s=subprocess.run([exe,path, str(seat)],check=True,text=True,capture_output=True)
    report={int(t):int(v) for t,v,w in (l.split() for l in s.stdout.splitlines()) if v==w}
    e=[dict(start=r["start"],age=r["age"],winner=r["winner"],planned=report[r["start"]],
            kicks=r["kicks"][:6]) for r in d["episodes"] if r["owner"]==seat]
    data.append(dict(match=d["id"],name=d["name"],seat=seat,seed=g["seed"],longest_pin=d["longest_pin"],score=g["result"]["score"],own=e,
                     different=int(s.stderr.split("different=")[-1])))
save(DEST/"actual-routes.json",data)
for n in dict.fromkeys(d["name"] for d in data):
    sub=[(e,d["seat"]) for d in data if d["name"]==n for e in d["own"]]
    print(n,[(k,Counter("scored" if e["winner"]==s else ("conceded" if e["winner"]!=None else "ended")for e,s in sub if e["planned"]==k))for k in (0,1)])
