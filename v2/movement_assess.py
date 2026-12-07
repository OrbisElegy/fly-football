"""Compare complete paired games using the same local opponent and seeds."""
import argparse
import concurrent.futures as cf
import csv
import io
import json
import os
from pathlib import Path
import subprocess

here=Path(__file__).resolve().parent
ap=argparse.ArgumentParser()
ap.add_argument("--seed",type=int,required=True)
ap.add_argument("--seeds",type=int,default=8)
ap.add_argument("--workers",type=int,default=6)
ap.add_argument("--mask",type=int,nargs="+",default=[0,16])
ap.add_argument("--horizon",type=int,nargs="+",default=[0,1,2,3])
ap.add_argument("--exe",default="movement_pair.exe")
ap.add_argument("--name",default="waypoints")
a=ap.parse_args()

def measure(arg):
    mask,h=arg
    res=subprocess.check_output([here/a.exe,str(a.seed),str(a.seeds),str(mask)],
                                env=dict(os.environ,FLY_MOVE_HORIZON=str(h)))
    rows=list(csv.DictReader(io.StringIO(res.decode())))
    diffs=[int(r['for'])-int(r['against']) for r in rows]
    gf=sum(int(r['for']) for r in rows);ga=sum(int(r['against']) for r in rows)
    wdl=[sum(d>0 for d in diffs),sum(d==0 for d in diffs),sum(d<0 for d in diffs)]
    print(mask,h,wdl,gf,ga,flush=True)
    return dict(mask=mask,horizon=h,wdl=wdl,gf=gf,ga=ga,rows=rows)

options=[(m,h) for m in a.mask for h in (a.horizon if m&16 else [-1])]
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    rows=list(pool.map(measure,options))
(here/f'movement_{a.name}_{a.seed}.json').write_text(json.dumps(rows,indent=2),encoding='utf8')
