"""Alternate both entries on the same local Linux referee fixtures, recording raw CPU samples."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import subprocess

root=Path(__file__).resolve().parents[2]
out=root/"runs/v5/perf"
p=argparse.ArgumentParser()
p.add_argument("source",type=Path)
p.add_argument("label")
p.add_argument("--count",type=int,default=3)
a=p.parse_args()
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
old=next((root/"kit/build").glob("open650_650b0c8048"))
new=out/(a.label+"-official")
subprocess.run(["g++","-std=c++17","-O2","-static","-s","-I"+str(root/"kit"),a.source,"-o",new],check=True)
league=json.loads((root/"runs/v4/open-heldout.json").read_text())
def one(job):
    name,seed,side=job
    rivals=[next((root/"kit/build").glob("*_"+h[:10])) for h in league["opponent_sha256"][name]]
    rows={}
    for tag,binary in ([("v4",old),("new",new)] if (seed+side)%2 else [("new",new),("v4",old)]):
        pairs=([binary]*2+rivals if not side else rivals+[binary]*2)
        command=[root/"kit/build/arena_soccer","--seed",str(seed),"--first-kick","0","--steps","1200",
                 "--step-ms","10","--first-ms","1000"]
        for i,b in enumerate(pairs):command+=["--bot",b,"--name",str(i)]
        g=json.loads(subprocess.check_output(command))
        ps=g["seats"][side]["players"]
        rows[tag]={"digest":g["digest"],"gf":g["score"][side],"ga":g["score"][1-side],
                   "p99_ms":[pl["p99_step_ms"] for pl in ps],"peak_ms":[pl["max_step_ms"] for pl in ps],
                   "faults":[pl["faults"] for pl in ps],"first_ms":[pl["first_cpu_ms"] for pl in ps]}
    return dict(rival=name,seed=seed,seat=side,**rows)
jobs=[(name,seed,seat) for name in ("astra","ctl-astra","opus","ep8-team2")
      for seed in range(734026,734026+a.count) for seat in (0,1)]
with ThreadPoolExecutor(2) as pool:rows=list(pool.map(one,jobs))
(out/(a.label+"-official.json")).write_text(json.dumps(dict(sha256=sha(a.source),games=rows),indent=1))
print("games",len(rows),"same_digest",sum(r['v4']['digest']==r['new']['digest'] for r in rows))
for key in ("v4","new"):
    all_p99=sorted(v for r in rows for v in r[key]["p99_ms"])
    print(key,"median player-match p99",all_p99[len(all_p99)//2],
          "peak",max(v for r in rows for v in r[key]["peak_ms"]),
          "faults",sum(len(v) for r in rows for v in r[key]["faults"]))
