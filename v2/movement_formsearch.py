"""Cross-episode search of joint positioning from paired full-game outcomes."""
import argparse
import concurrent.futures as cf
import csv
import io
import json
import os
from pathlib import Path
import subprocess
import numpy as np

here=Path(__file__).resolve().parent
ap=argparse.ArgumentParser()
ap.add_argument("--seed",type=int,default=3940)
ap.add_argument("--mask",type=int,default=82)
ap.add_argument("--population",type=int,default=42)
ap.add_argument("--workers",type=int,default=7)
ap.add_argument("--exe",default="movement_form.exe")
a=ap.parse_args()
rng=np.random.default_rng(441081)
grid=[[370,600,950,1700,2600,3600],[450,900,1700,3100,4500],[300,650,1500,2700,4200],
      [1,3,6,9],[-2,0,1.5,3,6],[-3,0,2,6],[.5,.85,1,1.4],[0,3,7,20],[0,.5,1]]
pop=[[float(rng.choice(g)) for g in grid] for _ in range(a.population)]
def game(arg):
    opt,seed,count=arg
    result=subprocess.check_output([str(here/a.exe),str(seed),str(count),str(a.mask)],
        env=dict(os.environ,FLY_MOVE_HORIZON="142",FLY_MOVE_FORMATION=",".join(map(str,opt))))
    rows=list(csv.DictReader(io.StringIO(result.decode())))
    gf=sum(int(r["for"]) for r in rows);ga=sum(int(r["against"]) for r in rows)
    delta=[int(r["for"])-int(r["against"]) for r in rows]
    w=sum(d>0 for d in delta);d=sum(d==0 for d in delta)
    return dict(opt=opt,seed=seed,rows=rows,gf=gf,ga=ga,w=w,d=d,n=len(rows),
                value=(gf-ga+2.5*w+.7*d)/len(rows))
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    history=[]
    for ep,(count,size) in enumerate([(1,a.population),(2,10),(5,4)]):
        if ep:
            pop=[r["opt"] for r in sorted(curr,key=lambda r:-r["value"])[:size]]
        seeds=a.seed+[0,20,90][ep]
        curr=list(pool.map(game,[(m,seeds,count) for m in pop]))
        history.append(curr)
        print("generation",ep,sorted([(round(r["value"],2),r["opt"],r["w"],r["d"],r["gf"],r["ga"]) for r in curr],reverse=True)[:4],flush=True)
        (here/f"movement_form_{a.seed}_{a.mask}.json").write_text(json.dumps(history,indent=2),encoding="utf8")
