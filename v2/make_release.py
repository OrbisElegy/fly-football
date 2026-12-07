from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import subprocess
v=Path(__file__).resolve().parent
out=v.parent/"runs/release"
out.mkdir(exist_ok=True)
def run(src):
    number=int(src.stem.split("_")[1])
    group="val" if number in (7100,7200) else "train"
    dst=out/f"{group}-{number}.bin"
    subprocess.run([v/"release_data.exe",src,dst,"6"],check=True)
    print(number,dst.stat().st_size//(32*110*4),flush=True)
with ThreadPoolExecutor(12) as pool:list(pool.map(run,sorted(v.glob("defense_[0-9][0-9][0-9][0-9].bin"))))
