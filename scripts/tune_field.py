"""Select tactics on development games before generating the imitation dataset."""
import concurrent.futures as cf
import csv
import io
import json
import os
import random
import subprocess
from experiment import ROOT,RUN,SUFFIX,build

KEYS=("FLY_DEPTH","FLY_OFFSET","FLY_BIAS","FLY_POSSESSION","FLY_REACH")


def score(job):
    index, params, opponent, seed, count = job
    env=dict(os.environ, FLY_SAMPLES=os.devnull)
    env.update({k:str(v) for k,v in zip(KEYS,params)})
    out=subprocess.check_output([RUN/("field-search"+SUFFIX),"teacher",opponent,str(seed),str(count)],env=env)
    margins=[int(r["for"])-int(r["against"]) for r in csv.DictReader(io.StringIO(out.decode()))]
    # Match points plus a bounded goal-difference tiebreaker.
    points=sum((1 if d>0 else .5 if d==0 else 0) + max(-8,min(8,d))*.025 for d in margins)
    return index,opponent,points/len(margins)


def main():
    RUN.mkdir(exist_ok=True)
    build("field-search",ROOT/"tools/scrimmage.cpp","-DCOLLECT_MOTORS","-include",str(ROOT/"tools/tune_field.hpp"))
    rng=random.Random(7911)
    grid=[(.41,-500,1,7600,485)]
    grid += [(round(rng.uniform(.15,.77),3),rng.randrange(-1100,900,100),round(rng.uniform(-2,6),2),
              rng.randrange(2500,14000,500),rng.randrange(400,530,10)) for _ in range(27)]
    active=list(range(len(grid)))
    record=[]
    for seed,count,keep in [(2100,2,7),(3200,7,1)]:
        jobs=[(i,grid[i],opp,seed,count) for i in active for opp in ("baseline","midfield","sparring")]
        scores={i:{} for i in active}
        with cf.ThreadPoolExecutor(max_workers=min(10,os.cpu_count() or 1)) as pool:
            for i,opp,pts in pool.map(score,jobs): scores[i][opp]=pts
        def aggregate(i):
            s=scores[i]
            return .2*s["baseline"]+.3*s["midfield"]+.5*s["sparring"]
        ordered=sorted(active,key=aggregate,reverse=True)
        record.append([dict(params=grid[i], scores=scores[i], value=aggregate(i)) for i in ordered])
        print(seed,record[-1][:2],flush=True)
        active=ordered[:keep]
        if keep>1 and 0 not in active: active.append(0)
    (RUN/"tactical-search.json").write_text(json.dumps(record,indent=2)+"\n",encoding="utf-8")


if __name__=="__main__":
    main()
