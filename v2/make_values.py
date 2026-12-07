"""Disjoint development trajectories for training and choosing a kick value model."""
import concurrent.futures as cf
import os
from pathlib import Path
import subprocess

ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/"runs"/"values"
OUT.mkdir(exist_ok=True)
exe=ROOT/"v2"/("value_samples.exe" if os.name=="nt" else "value_samples")
def job(item):
    group,seed=item
    out=OUT/f"{group}-{seed}.f32"
    temp=out.with_suffix(".work")
    subprocess.run([exe,str(seed),"3","16","3",temp],check=True)
    temp.replace(out)
    print(group,seed,out.stat().st_size//(87*4),flush=True)
if __name__=="__main__":
    jobs=[("train",10000+3*i) for i in range(30)] + [("val",16200+3*i) for i in range(5)]
    with cf.ThreadPoolExecutor(max_workers=12) as pool:
        list(pool.map(job,jobs))
