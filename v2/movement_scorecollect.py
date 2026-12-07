import argparse
import concurrent.futures as cf
import os
from pathlib import Path
import subprocess
here=Path(__file__).resolve().parent
ap=argparse.ArgumentParser()
ap.add_argument("--seed",type=int,default=10100);ap.add_argument("--train",type=int,default=42)
ap.add_argument("--val",type=int,default=6);ap.add_argument("--workers",type=int,default=8)
a=ap.parse_args();dest=here/"movement_score_data";dest.mkdir(exist_ok=True)
configs=["2000,1050,2000,8000,-70,.85,6","2000,700,1700,8250,10,1,2","1450,650,1400,9400,-100,1.1,38"]
def run(arg):
    group,seed=arg
    env=dict(os.environ,FLY_MOVE_HORIZON="142",FLY_MOVE_FORMATION="600,4500,1500,6,-2,2,0.5,0,1",
             FLY_CARRIAGE_CONFIG=configs[(seed//3)%len(configs)])
    out=dest/f"{group}-{seed}.bin"
    subprocess.run([str(here/("movement_scoredata.exe" if os.name=="nt" else "movement_scoredata")),str(seed),"3",str(out)],env=env,check=True)
    return out.stat().st_size
jobs=[("train",a.seed+i*3) for i in range(a.train)]+[("val",a.seed+2000+i*3) for i in range(a.val)]
with cf.ThreadPoolExecutor(max_workers=a.workers) as pool:
    for i,v in enumerate(pool.map(run,jobs)):
        if i%8==0:print(i,v,flush=True)
