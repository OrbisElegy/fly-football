"""Development-only paired fixture runner, with fresh opponent processes."""
import argparse
import concurrent.futures
import itertools
from pathlib import Path
import subprocess

ap=argparse.ArgumentParser()
ap.add_argument("first",type=int)
ap.add_argument("count",type=int)
ap.add_argument("modes",nargs="+",type=int)
ap.add_argument("--rivals",nargs="+",type=int,default=[0,1,2])
ap.add_argument("--workers",type=int,default=6)
ap.add_argument("--steps",type=int,default=1200)
ap.add_argument("--binary-suffix",default="")
args=ap.parse_args()
root=Path(__file__).parent/"perimeter_work"
jobs=list(itertools.product(args.rivals,args.modes,range(args.first,args.first+args.count),[0,1]))
def one(task):
    r,m,s,side=task
    data=subprocess.check_output([str(root/f"r{r}{args.binary_suffix}.exe"),str(s),str(side),str(m),str(args.steps)])
    return [r]+[int(x) for x in data.decode().strip().split(",")]
with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as pool:
    rows=list(pool.map(one,jobs))
with (root/f"s{args.first}-{args.count}-{'_'.join(map(str,args.modes))}.csv").open("w") as out:
    print("rival,seed,side,mode,gf,ga,touches,turnovers",file=out)
    for row in rows:print(*row,sep=",",file=out)
for (r,m) in itertools.product(args.rivals,args.modes):
    a=[x for x in rows if x[0]==r and x[3]==m]
    d=[x[4]-x[5] for x in a]
    print(r,m,[sum(v>0 for v in d),d.count(0),sum(v<0 for v in d)],sum(d),[sum(x[c] for x in a) for c in (4,5)])
