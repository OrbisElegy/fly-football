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
ap.add_argument("--seed",type=int,default=4360)
ap.add_argument("--seeds",type=int,default=4)
ap.add_argument("--workers",type=int,default=4)
ap.add_argument("--options",type=int,nargs="+",default=list(range(11)))
a=ap.parse_args()
def measure(option):
    cmd=[here/"movement_grid.exe",str(a.seed),str(a.seeds),"16"]
    res=subprocess.check_output(cmd,env=dict(os.environ,MOVEMENT_OPTION=str(option)))
    rows=list(csv.DictReader(io.StringIO(res.decode())))
    diff=[int(r["for"])-int(r["against"]) for r in rows]
    wdl=[sum(d>0 for d in diff),sum(d==0 for d in diff),sum(d<0 for d in diff)]
    gf=sum(int(r["for"]) for r in rows);ga=sum(int(r["against"]) for r in rows)
    print(option,wdl,gf,ga,flush=True)
    return dict(option=option,wdl=wdl,gf=gf,ga=ga,rows=rows)
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    records=list(pool.map(measure,a.options))
(here/f"movement_sweep_{a.seed}.json").write_text(json.dumps(records,indent=2),encoding="utf8")
