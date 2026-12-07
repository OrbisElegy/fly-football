"""Evaluate the post-concession possession transfer in complete paired games."""
import argparse,concurrent.futures as cf,csv,io,json,os,subprocess
from pathlib import Path
here=Path(__file__).resolve().parent
ap=argparse.ArgumentParser()
ap.add_argument("--seed",type=int,required=True);ap.add_argument("--count",type=int,default=8)
ap.add_argument("--window",nargs="+",type=int,default=[8,12,16,24,30,35])
ap.add_argument("--early",nargs="+",type=int,default=[0,450]);ap.add_argument("--workers",type=int,default=8)
ap.add_argument("--mask",type=int,default=65538);ap.add_argument("--exe",default="movement_hold.exe")
ap.add_argument("--tag",default="natural")
a=ap.parse_args()
def run(task):
    w,e,first,n=task
    env=dict(os.environ,FLY_CARRIAGE_CONFIG=f"2000,900,1700,8300,0,1,16384,{w},{e}")
    data=subprocess.check_output([here/a.exe,str(first),str(n),str(a.mask)],env=env)
    return w,e,list(csv.DictReader(io.StringIO(data.decode())))
jobs=[(w,e,start,min(2,a.seed+a.count-start)) for w in a.window for e in a.early for start in range(a.seed,a.seed+a.count,2)]
groups={}
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    for w,e,rows in pool.map(run,jobs):
        group=groups.setdefault((w,e),[]);group.extend(rows)
        if len(group)==2*a.count:
            by_side=[]
            for s in "AB":
                r=[x for x in group if x['side']==s];d=[int(x['for'])-int(x['against']) for x in r]
                by_side.append([sum(i>0 for i in d),sum(i==0 for i in d),sum(i<0 for i in d)])
            print(w,e,by_side,flush=True)
report=[dict(window=w,early=e,rows=rows) for (w,e),rows in groups.items()]
(here/f"movement_hold_{a.tag}_{a.seed}.json").write_text(json.dumps(report,indent=2),encoding="utf8")
