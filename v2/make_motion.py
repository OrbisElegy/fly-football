import concurrent.futures as cf
from pathlib import Path
import os,subprocess
ROOT=Path(__file__).resolve().parents[1]
out=ROOT/"runs"/"rival-motion"
out.mkdir(exist_ok=True)
def job(spec):
    group,seed=spec
    exe=ROOT/"v2"/("motion_samples.exe" if os.name=="nt" else "motion_samples")
    path=out/f"{group}-{seed}.f32"
    subprocess.run([exe,str(seed),"6",path],check=True)
    return path
if __name__=="__main__":
    jobs=[("train",11200+i*6) for i in range(34)]+[("val",16700+i*6) for i in range(4)]
    with cf.ThreadPoolExecutor(max_workers=10) as pool: list(pool.map(job,jobs))
