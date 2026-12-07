"""Collect counterfactual goals from identical kickoff formations."""
import concurrent.futures
from pathlib import Path
import subprocess
import argparse

ap=argparse.ArgumentParser()
ap.add_argument("seed",type=int)
ap.add_argument("count",type=int)
ap.add_argument("--workers",type=int,default=10)
ap.add_argument("--steps",type=int,default=48)
args=ap.parse_args()
v2=Path(__file__).resolve().parent
dst=v2.parent/"runs"/"setpiece"
dst.mkdir(exist_ok=True)
def collect(first):
    n=min(4,args.seed+args.count-first)
    path=dst/f"s{first}-{n}-{args.steps}.bin"
    if path.exists() and path.stat().st_size==n*(5+2*84)*4:return
    tmp=path.with_suffix(".tmp")
    subprocess.run([v2/"setpiece_data.exe",str(first),str(n),str(args.steps),tmp],check=True)
    if tmp.stat().st_size!=n*(5+2*84)*4:raise ValueError(tmp)
    tmp.replace(path)
with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
    list(ex.map(collect,range(args.seed,args.seed+args.count,4)))
print("Completed",args.seed,args.count,flush=True)
