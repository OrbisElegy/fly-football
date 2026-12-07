"""Fit side-board position and speed on paired, disjoint development fixtures."""
import concurrent.futures
import itertools
import json
import os
from pathlib import Path
import random
import subprocess

here=Path(__file__).parent/"perimeter_work"
bot=here/"r1s.exe"
rng=random.Random(6141)
base=(317,317,195,90,12,2500,60)
span=[(260,405),(275,410),(145,275),(48,155),(6,35),(2350,2650),(9,103)]
def make(seed,shrink):
    return tuple(round(max(lo,min(hi,p+rng.uniform(-1,1)*(hi-lo)*shrink))) for p,(lo,hi) in zip(seed,span))

def assess(pool,first,count,workers=7):
    def one(args):
        params,seed,side=args
        env=os.environ.copy();env["PERIMETER_SHAPE"]=",".join(map(str,params))
        row=subprocess.check_output([str(bot),str(seed),str(side),"832","1200"],env=env)
        _,_,_,gf,ga,_,_=map(int,row.decode().strip().split(","))
        return params,seed,side,gf,ga
    values={p:[] for p in pool}
    jobs=itertools.product(pool,range(first,first+count),range(2))
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        for p,s,side,gf,ga in ex.map(one,jobs):values[p].append([s,side,gf,ga])
    def metric(p):
        diffs=[gf-ga for _,_,gf,ga in values[p]]
        return sum((1 if d>0 else 0 if d==0 else -1)+.12*max(-3,min(3,d)) for d in diffs)
    ranked=sorted(pool,key=metric,reverse=True)
    report=[dict(params=p,value=metric(p),games=values[p]) for p in ranked]
    (here/f"shape-{first}.json").write_text(json.dumps(report),encoding="utf-8")
    for row in report[:4]:
        d=[z[2]-z[3] for z in row["games"]]
        print(row["params"],sum(x>0 for x in d),d.count(0),sum(x<0 for x in d),flush=True)
    return ranked

pop=[base]+[make(base,.50) for _ in range(25)]
a=assess(pop,15002,4)[:5]
b=assess(a+[make(rng.choice(a),.22) for _ in range(20)],15042,6)[:5]
c=assess(b+[make(rng.choice(b),.10) for _ in range(12)],15088,8)[:5]
assess(c,15301,32)
