import json
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

root=Path(__file__).resolve().parents[1]
out=root/"runs/v5/openings"
out.mkdir(parents=True,exist_ok=True)
s=(root/"player-v4.cpp").read_text(encoding="utf8")
h=(root/"v5/opening_memory.hpp").read_text(encoding="utf8")
s=s.replace("struct MatchPlayer {",h+"\nstatic bool opening_enable=false;\nstruct MatchPlayer {\n    OpeningMemory open;bool opening_override=false;")
s=s.replace("        radio.finish(f,p,","        Plan copy=p;opening_override=open.adjust(f,copy) && opening_enable;if(opening_override)p=copy;\n        radio.finish(f,p,")
(out/"entry.hpp").write_text(s,encoding="utf8")
exe=out/"check"
subprocess.run(["g++","-O2","-std=c++17","-I",str(root/"kit"),"-I",str(out),root/"v5/opening_cases.cpp","-o",exe],check=True)
matches=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
def run(row):
    p=subprocess.check_output([exe,root/row["path"],str(row["seat"])],text=True,stderr=subprocess.DEVNULL)
    return [dict(match=row["id"],opponent=row["name"],us=row["seat"],seed=row["seed"],start=t,mode=m,actual=g,override=c,goal=r)
            for t,m,g,c,r in (map(int,l.split()) for l in p.splitlines())]
with ThreadPoolExecutor(3) as pool:
    result=[r for game in pool.map(run,matches) for r in game]
(out/"results.json").write_text(json.dumps(result,ensure_ascii=False),encoding="utf8")
base={(r["match"],r["start"]):r for r in result if r["mode"]==0}
for m in (1,2):
    records=[(r["opponent"],base[r["match"],r["start"]]["goal"],r["goal"],r["us"]) for r in result if r["mode"]==m and r["override"]>=0]
    print(m,"changed windows",len(records),"before/after",[[sum((a,b)[i]==u for _,a,b,u in records),sum((a,b)[i]==1-u for _,a,b,u in records)]for i in (0,1)])
