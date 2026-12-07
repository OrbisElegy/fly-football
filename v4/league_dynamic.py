"""Warm the real V3 on observed history and branch each opponent restart."""
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess
from league_scout import fixtures

ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/"runs/v4/league-scout"
src=(ROOT/"player-v3.cpp").read_text(encoding="utf8")
loc=src.rindex("struct MatchPlayer {")
original,controller=src[:loc],src[loc:]
controller=controller.replace("struct MatchPlayer {","struct MatchPlayer {\n    LeagueCounter league{};",1)
controller=controller.replace("std::array<float,MotorCircuit::WIDTH> z{};","if(league_enabled)league.route(f,p);\n        std::array<float,MotorCircuit::WIDTH> z{};",1)
assert "if(league_enabled)league.route(f,p);" in controller
(OUT/"dynamic-entry.cpp").write_text(original+'\n#include "league_counter.hpp"\nstatic bool league_enabled=false;\n'+controller,encoding="utf8")
exe=OUT/"verify-dynamic"
subprocess.run(["g++","-O2","-std=c++17","-I",str(OUT),"-I",str(ROOT/"v4"),"-I",str(ROOT/"kit"),
                str(ROOT/"v4/league_dynamic.cpp"),"-o",str(exe)],check=True)
rows=fixtures()
def evaluate(r):
    p=subprocess.run([str(exe),str(r.get("path",OUT/(r["id"]+".txt"))),str(r["seat"])],check=True,text=True,capture_output=True)
    return [dict(**r,start=s,recorded=o,v3=a,v3_first=af,v3_clean=ac,variant=b,variant_first=bf,variant_clean=bc)
            for s,o,a,af,ac,b,bf,bc in (map(int,l.split()) for l in p.stdout.splitlines())]
with ThreadPoolExecutor(2) as pool:
    rows=[r for game in pool.map(evaluate,rows) for r in game]
(OUT/"dynamic.json").write_text(json.dumps(rows),encoding="utf8")
for name in sorted({r["name"] for r in rows}):
    group=[r for r in rows if r["name"]==name]
    print(name,"restarts",len(group),"v3_matches_live",sum(r["recorded"]==r["v3"] for r in group))
    print("conceded",[(key,sum(r[key]==1-r["seat"] for r in group)) for key in ("recorded","v3","variant")])
    print("clean_touches",[(key,sum(r[key] for r in group)) for key in ("v3_clean","variant_clean")])
