from concurrent.futures import ThreadPoolExecutor
from collections import defaultdict
from pathlib import Path
import subprocess,json
root=Path(__file__).resolve().parents[1]
folder=root/"runs/v5/flank"
folder.mkdir(parents=True,exist_ok=True)
exe=folder/"search"
subprocess.run(["g++","-std=c++17","-O2","-I",root/"kit",root/"v5/flank_search.cpp","-o",exe],check=True)
rows=[x for x in json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8")) if x["name"] in ("豆包不是区","212")]
def one(row):
    txt=subprocess.check_output([exe,root/row["path"],str(row["seat"])],stderr=subprocess.DEVNULL,text=True)
    return [(row["seed"],*map(int,l.split())) for l in txt.splitlines()]
with ThreadPoolExecutor(2) as pool:
    data=sum(pool.map(one,rows),[])
(folder/"windows.json").write_text(json.dumps(data))
for seed in sorted(set(x[0] for x in data)):
    metrics=defaultdict(list)
    for s,t,sw,x,y,touch,clean,near in data:
        if s==seed:metrics[sw,x,y].append((touch,clean,near))
    rank=sorted(((sum(y[1] for y in cases),sum(y[0]>=0 for y in cases),-sum(min(1200,y[2]) for y in cases),key,len(cases)) for key,cases in metrics.items()),reverse=True)
    print(seed,rank[:5],flush=True)
