"""Development-only paired-seed search. Requires the instrumented defense_lab."""
import concurrent.futures
import csv
import io
import json
import os
import random
import subprocess
from pathlib import Path

root=Path(__file__).resolve().parent
rng=random.Random(709)
names=['DEPTH','SLOPE','CHALLENGE','PRESS','ADV','AXIS','HOLD']
options=[[350,600,1000,1500,2000,2500],[0,.1,.28,.45,.66],[-5,-1,2,5,12,25],[.05,.45,.9,1.5,2.5],[0,.1,.4,.9],[-.3,0,.5,1.,1.6],[0,2,3]]
configs=[[900,.18,1.,.55,.45,1.,1]]
configs += [[rng.choice(v) for v in options] for _ in range(31)]

def play(arg):
    i,seed,n=arg
    cfg=configs[i]
    env={**os.environ,**{'D_'+k:str(v) for k,v in zip(names,cfg)}}
    p=subprocess.check_output([str(root/'defense_lab.exe'),str(seed),str(n),'2'],env=env)
    diff=[]; gf=ga=0
    for g in csv.DictReader(io.StringIO(p.decode())):
        a,b=int(g['for']),int(g['against']); gf+=a; ga+=b; diff.append(a-b)
    return {'i':i,'config':cfg,'goals':[gf,ga],'wins':sum(d>0 for d in diff),'draws':sum(d==0 for d in diff),'diff':sum(diff)/len(diff)}

if __name__=='__main__':
    ids=list(range(len(configs)));record=[]
    for seed,n,keep in [(4240,1,9),(4520,3,3),(5040,6,1)]:
        with concurrent.futures.ThreadPoolExecutor(6) as ex:
            out=list(ex.map(play,[(i,seed,n) for i in ids]))
        out.sort(key=lambda r:(r['diff'] + 1.6*r['wins']/(2*n)+.8*r['draws']/(2*n)),reverse=True)
        record.append(out); print(seed,out[:3],flush=True)
        (root/'defense-search.json').write_text(json.dumps(record,indent=2))
        ids=[r['i'] for r in out[:keep]]
        if 0 not in ids and keep>1: ids.append(0)
