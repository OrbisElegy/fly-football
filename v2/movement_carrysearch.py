"""Screen carriage decisions on matched official 1,200-step games, then retest."""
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
ap.add_argument("--seed",type=int,default=8510);ap.add_argument("--mask",type=int,default=65616)
ap.add_argument("--population",type=int,default=50);ap.add_argument("--workers",type=int,default=8)
ap.add_argument("--exe",default="movement_carry2.exe")
ap.add_argument("--late",action="store_true")
ap.add_argument("--combination",action="store_true")
ap.add_argument("--deficit",action="store_true")
ap.add_argument("--last-possession",action="store_true")
a=ap.parse_args();rng=np.random.default_rng(186904)
grid=[[1150,2000,3300],[700,1050,1400],[1400,2000,2750],[6700,7500,8300,9100],[-180,-70,0,95],
      [.65,.85,1.,1.15],[6,6,14,14,22,30,38,46,54,62]]
opts=[[float(rng.choice(g)) for g in grid] for _ in range(a.population)]
for opt in opts:opt[-1]=int(opt[-1])
if a.late:
    for opt in opts:
        opt[-1]=int(rng.choice([30,62,94,126,158,190,222,254]))
        opt.extend([int(rng.choice([26,34,42,52,65,78])),int(rng.choice([63,100,170,260]))])
if a.combination:
    for opt in opts:
        opt[6]|=int(rng.choice([256,512,768]))
        if rng.uniform()<.35:opt[6]&=~2
if a.deficit:
    for opt in opts:
        opt[6]|=8192+int(rng.choice([0,1024,2048,4096,6144,5120,7168]))
        opt[6]&=~(16+8)
if a.last_possession:
    for opt in opts:
        opt[6]|=16+8192
        if len(opt)<9:opt.extend([45,70])
        opt[8]=int(rng.choice([32,44,51,61,75,90,110]))
def evaluate(arg):
    params,seed,n=arg
    env=dict(os.environ,FLY_MOVE_HORIZON="142",FLY_CARRIAGE_CONFIG=",".join(map(str,params)),
             FLY_MOVE_FORMATION="600,4500,1500,6,-2,2,0.5,0,1")
    result=subprocess.check_output([str(here/a.exe),str(seed),str(n),str(a.mask)],env=env)
    rows=list(csv.DictReader(io.StringIO(result.decode())))
    diff=[int(r["for"])-int(r["against"]) for r in rows]
    w=sum(d>0 for d in diff);d=sum(x==0 for x in diff);n=len(rows)
    # Official game outcomes first, use capped goal difference to break ties.
    val=(5*w+1.4*d+sum(np.clip(i,-3,3) for i in diff)/2)/n
    if a.deficit:
        b_rows=[r for r in rows if r['side']=='B']
        second=[int(r['for'])-int(r['against']) for r in b_rows]
        tied_after=sum(int(r.get("equalized",0)) for r in b_rows)
        led=sum(int(r.get("led",0)) for r in b_rows)
        val+=2*(6*sum(i>0 for i in second)+2.5*sum(i==0 for i in second)
                    +1.3*tied_after+.65*led+sum(second)*.14
                    +sum(int(r['for']) for r in b_rows)*.18)/len(second)
    return dict(params=params,seed=seed,w=w,d=d,gf=sum(int(r['for']) for r in rows),
                ga=sum(int(r['against']) for r in rows),val=val,rows=rows)
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    history=[]
    for it,(top,offset,n) in enumerate([(len(opts),0,1),(13,22,3),(5,64,8)]):
        if it:opts=[r["params"] for r in sorted(candidates,key=lambda c:-c["val"])[:top]]
        candidates=list(pool.map(evaluate,[(m,a.seed+offset,n) for m in opts]))
        history.append(candidates)
        print(it,[(r["params"],r["w"],r["d"],r["gf"],r["ga"]) for r in sorted(candidates,key=lambda c:-c["val"])[:3]],flush=True)
        (here/f"movement_carry_{a.seed}_{a.mask}.json").write_text(json.dumps(history,indent=2),encoding="utf8")
