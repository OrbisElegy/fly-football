"""Run independent local development episodes against the actual Astra policy."""
import argparse
import concurrent.futures as cf
import os
from pathlib import Path
import subprocess

here=Path(__file__).resolve().parent
ap=argparse.ArgumentParser()
ap.add_argument("--directory",type=Path,required=True)
ap.add_argument("--workers",type=int,default=12)
ap.add_argument("--train",type=int,default=100)
ap.add_argument("--validation",type=int,default=16)
ap.add_argument("--offset",type=int,default=0)
a=ap.parse_args()
a.directory.mkdir(parents=True,exist_ok=True)
exe=here/("movement_sample.exe" if os.name=="nt" else "movement_sample")
def run(job):
    group,seed=job
    out=a.directory/f"{group}-{seed}"
    subprocess.run([str(exe),str(seed),"1","46","30",str(out)],check=True)
    return seed
jobs=[("train",6000+a.offset+i) for i in range(a.train)]+[("val",14600+a.offset+i) for i in range(a.validation)]
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    for i,seed in enumerate(pool.map(run,jobs)):
        if i%8==0: print(i+1,seed,flush=True)
