import argparse
import collections
import json
from pathlib import Path
import subprocess
root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument("source",type=Path);p.add_argument("output",type=Path)
p.add_argument("--league",action="store_true");a=p.parse_args()
folder=root/"runs/v4";exe=folder/("opening-check-"+a.source.stem)
subprocess.run(["g++","-std=c++17","-O2","-I"+str(root/"kit"),
                '-DENTRY="'+str(a.source.resolve())+'"',str(root/"v4/start_verify.cpp"),"-o",str(exe)],check=True)
cases=[("PRTS",p,int(p.stem[-1])) for p in sorted(folder.glob("b_065*eeef*.txt"))]
if a.league:
    for row in json.loads((folder/"league-scout/index.json").read_bytes()):
        cases.append((row["name"],folder/"league-scout"/(row["id"]+".txt"),row["seat"]))
rows=[]
for name,path,side in cases:
    raw=subprocess.run([exe,path,str(side)],check=True,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True)
    for line in raw.stdout.splitlines():
        t,power,touch,pin,goal=map(int,line.split())
        rows.append(dict(rival=name,trace=path.stem,side=side,tick=t,power=power,touch=touch,pin=pin,goal=goal))
a.output.write_text(json.dumps(rows),encoding="utf8")
for key in sorted({(r["rival"],r["power"]>590) for r in rows}):
    subset=[r for r in rows if (r["rival"],r["power"]>590)==key]
    print(*key,len(subset),"touches",sum(r["touch"]>=0 for r in subset),
          "conceded",sum(r["goal"]==1-r["side"] for r in subset),"pin_frames",sum(r["pin"] for r in subset))
