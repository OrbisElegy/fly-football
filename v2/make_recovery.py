import argparse
import concurrent.futures
from pathlib import Path
import subprocess
import numpy as np

root=Path(__file__).resolve().parents[1]
ap=argparse.ArgumentParser()
ap.add_argument("first",type=int)
ap.add_argument("count",type=int)
ap.add_argument("--workers",type=int,default=12)
a=ap.parse_args()
d=root/"runs"/"recovery"
d.mkdir(exist_ok=True)
def run(first):
    n=min(3,a.first+a.count-first)
    out=d/f"r{first}-{n}.bin"
    if not out.exists() or out.stat().st_size!=n*266*4:
        tmp=out.with_suffix(".tmp")
        subprocess.run([root/"v2/recovery_data.exe",str(first),str(n),tmp],check=True)
        if tmp.stat().st_size!=n*266*4:raise ValueError(tmp)
        tmp.replace(out)
    return np.fromfile(out,"<f4").reshape(n,266)
with concurrent.futures.ThreadPoolExecutor(max_workers=a.workers) as ex:
    rows=np.concatenate(list(ex.map(run,range(a.first,a.first+a.count,3))))
y=rows[:,6:].reshape(-1,65,4)
pts=y[:,:,0]+.6*y[:,:,1]
print("seeds",len(y),"unmodified, best fixed, hindsight best",
      pts[:,0].mean(),pts.mean(0).max(),pts.max(1).mean(),
      "fraction with a safe hold",y[:,:,1].max(1).mean(),
      "fraction with a scoring line",(y[:,:,0].max(1)>0).mean(),flush=True)
