"""Compare profiled candidates with ranked actions and with each other."""
import csv
import gzip
import json
import sys
from pathlib import Path
from itertools import combinations

root=Path(__file__).resolve().parents[2]
perf=root/"runs/v5/perf"
dirs=[perf/("release-"+name) for name in sys.argv[1:]]
rows=[r for r in json.loads((perf/"perf-ranked.json").read_text())["history"] if not r["repeat"]]
fields=("ax","ay","kx","ky","msg")
data={p.name:dict(v4_ranked=0,candidate_ranked=0,actions=0,other={}) for p in dirs}
for r in rows:
    name=r["id"];side=r["seat"]
    archived=[]
    for line in (root/"runs/v5/scout/replays"/(name+".txt")).read_text(encoding="utf8").splitlines():
        if line.split(maxsplit=1)[0].isdigit():
            acts=[tuple(map(int,s.split())) for s in line.split("|")[1:]]
            archived.extend(acts[side*2:side*2+2])
    candidates={}
    for p in dirs:
        for tag in ("v4","release"):
            with gzip.open(p/(name+"-0-"+tag+".csv.gz"),"rt") as fd:
                moves=[tuple(int(rr[k]) for k in fields) for rr in csv.DictReader(fd)]
            assert len(moves)==len(archived)==2400
            k="v4_ranked" if tag=="v4" else "candidate_ranked"
            data[p.name][k]+=sum(a!=b for a,b in zip(moves,archived))
            if tag=="release":candidates[p.name]=moves
        data[p.name]["actions"]+=len(archived)
    for x,y in combinations(candidates,2):
        n=sum(a!=b for a,b in zip(candidates[x],candidates[y]))
        for a,b in ((x,y),(y,x)):
            d=data[a]["other"];d[b]=d.get(b,0)+n
for p in dirs:
    (p/"official-action-difference.json").write_text(json.dumps(data[p.name],indent=1))
print(json.dumps(data))
