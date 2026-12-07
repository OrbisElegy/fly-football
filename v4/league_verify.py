"""Counterfactual replay of real restarts with fixed recorded opposing actions."""
from collections import Counter,defaultdict
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import subprocess
from league_scout import fixtures

ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/"runs/v4/league-scout"
index=fixtures()
binary=OUT/"verify"
subprocess.run(["g++","-O2","-std=c++17","-I",str(ROOT/"kit"),str(ROOT/"v4/league_verify.cpp"),"-o",str(binary)],check=True)
def evaluate(row):
    a=subprocess.run([str(binary),str(row.get("path",OUT/(row["id"]+".txt"))),str(row["seat"])],check=True,capture_output=True,text=True)
    return [dict(**row,start=t,used=hit,first=at,clean=clean,nominal=b,actual=c)
            for t,hit,at,clean,b,c in (map(int,l.split()) for l in a.stdout.splitlines())]
with ThreadPoolExecutor(2) as pool:rows=[r for batch in pool.map(evaluate,index) for r in batch]
(OUT/"counterfactual.json").write_text(json.dumps(rows),encoding="utf8")
counts=defaultdict(Counter)
for r in rows:
    us=r["seat"]
    if not r["used"]:
        assert r["nominal"]==r["actual"],r
        continue
    for key in (r["name"],(r["name"],int(hashlib.sha1(r["pair"].encode()).hexdigest(),16)%2)):
        c=counts[key];c["active"]+=1;c["first_contact"]+=r["first"]>=0;c["uncontested"]+=r["clean"]
        c["base_conceded"]+=r["nominal"]==1-us;c["new_conceded"]+=r["actual"]==1-us
        c["prevented"]+=r["nominal"]==1-us and r["actual"]!=1-us
        c["newly_conceded"]+=r["nominal"]!=1-us and r["actual"]==1-us
for name,c in sorted(counts.items(),key=lambda a:str(a[0])):print(name,dict(c))
