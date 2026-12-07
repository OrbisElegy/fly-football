import argparse, concurrent.futures as cf,os,subprocess
from pathlib import Path
here=Path(__file__).resolve().parent
ap=argparse.ArgumentParser();ap.add_argument("--out",type=Path,required=True);ap.add_argument("--offset",type=int,default=0)
ap.add_argument("--jobs",type=int,default=14);ap.add_argument("--train",type=int,default=60);ap.add_argument("--val",type=int,default=6)
a=ap.parse_args();a.out.mkdir(parents=True,exist_ok=True)
def run(job):
    group,seed=job
    p=a.out/f"{group}-{seed}.demo"
    subprocess.run([here/("movement_demo.exe" if os.name=="nt" else "movement_demo"),str(seed),"4","4",p],check=True)
    return seed
jobs=[("train",7200+a.offset+i*4) for i in range(a.train)]+[("val",15200+a.offset+i*4) for i in range(a.val)]
with cf.ThreadPoolExecutor(max_workers=a.jobs) as pool:
    for i,seed in enumerate(pool.map(run,jobs)):
        if i%8==0:print(i+1,seed,flush=True)
