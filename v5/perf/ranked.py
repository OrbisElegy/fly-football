"""Replay actual V4 ranked histories with both entrypoints and compare CPU and outputs."""
from concurrent.futures import ThreadPoolExecutor
import csv
import io
import json
from pathlib import Path
import statistics
import subprocess
import sys

root=Path(__file__).resolve().parents[2]
out=root/"runs/v5/perf"
scout=root/"runs/v5/scout"
tags=["v4",sys.argv[1] if len(sys.argv)>1 else "perf"]
index=json.loads((scout/"index.json").read_text())
focus="m_443721726e2ed878"
def run(job):
    row,rep=job
    name=row["id"]
    results={}
    for tag in tags if rep%2==0 else reversed(tags):
        output=subprocess.check_output([out/(tag+"-profile"),scout/"replays"/(name+".txt"),str(row["seat"])],
                                       text=True,stderr=subprocess.DEVNULL)
        results[tag]=list(csv.DictReader(io.StringIO(output)))
    ea,eb=[results[tag] for tag in tags]
    mismatches=sum(any(a[k]!=b[k] for k in ("ax","ay","kx","ky","msg")) for a,b in zip(ea,eb))
    times=[[int(r["total"])/1e6 for r in results[tag] if r["tick"]!="0"] for tag in tags]
    selected={tag:[{k:int(r[k])/1e6 for k in ("total","plan","inverse","brain")} for r in results[tag]
                   if name==focus and r["tick"]=="1047"] for tag in tags}
    return dict(id=name,repeat=rep,seat=row["seat"],compared=len(ea),different=mismatches,focus=selected),times
unique={}
for row in index:
    if (scout/"replays"/(row["id"]+".txt")).exists():unique[row["id"]]=row
unique.setdefault(focus,dict(id=focus,seat=0))
jobs=[(row,0) for row in unique.values()]+[(unique[focus],rep) for rep in range(1,5)]
history=[];timings=[[],[]]
with ThreadPoolExecutor(2) as pool:
    for summary,times in pool.map(run,jobs):
        history.append(summary)
        if summary["repeat"]==0:
            for acc,vals in zip(timings,times):acc.extend(vals)
rates={}
for i,ts in enumerate(timings):
    ts.sort();rates[tags[i]]=[ts[min(len(ts)-1,int(len(ts)*q))] for q in (.5,.95,.99,.999,1)]
target={tag:[[statistics.median(x["focus"][tag][s][k] for x in history if x["id"]==focus)
              for k in ("total","plan","inverse","brain")] for s in (0,1)] for tag in tags}
result=dict(matches=len(unique),actions=sum(x["compared"] for x in history if not x["repeat"]),
            different=sum(x["different"] for x in history),rates=rates,target=target,history=history)
(out/(tags[1]+"-ranked.json")).write_text(json.dumps(result,indent=1))
print({k:v for k,v in result.items() if k!="history"})
