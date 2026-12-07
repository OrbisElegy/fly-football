from pathlib import Path
import os,json,subprocess
from concurrent.futures import ThreadPoolExecutor

here=Path(__file__).resolve().parent;root=here.parents[1];out=root/"runs/v5/tactics/delayed"
out.mkdir(exist_ok=True,parents=True)
src=(root/"player-v4.cpp").read_text(encoding="utf8")
header=(here/"delayed_test.hpp").read_text()
knobs="static int front_x=6000,spread=0,rear_x=2800,rear_y=400,style=1;static bool enabled=false;"
src=src.replace("struct MatchPlayer {",header+"\n"+knobs+"\nstruct MatchPlayer { DelayedFastPress bank{};")
src=src.replace("radio.finish(f,p,slow?", "Plan test=p;bool changed=this->bank.route(f,test,front_x,spread,rear_x,rear_y,style);if(enabled && changed)p=test;\n        radio.finish(f,p,slow?")
(out/"entry.cpp").write_bytes(src.encode())
runner=(here/"verify.cpp").read_text().replace("ShortPassPress route","DelayedFastPress route")
runner=runner.replace('#include "../../v4/league_verify.cpp"','#include "league_verify.cpp"')
runner=runner.replace("t+12","t+6").replace("f.bvx>=350 && f.bvx<=420 && std::abs(f.bvy)<185 && std::abs(f.bx-6000)<1000","f.bvx>=140 && f.bvx<=355 && std::abs(f.bvy)>635 && std::abs(f.bx-6000)<500")
runner=runner.replace("{4800,6000,7300}","{4700,5700,6700}").replace("{-900,0,900}","{-1900,-650,650,1900}").replace("{1450,2450,3450}","{1000,2400,3700}").replace("{-400,250,950}","{-1600,0,1600}")
(out/"harness.cpp").write_text(runner)
exe=out/"harness.exe"
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(root/"v4"),out/"harness.cpp","-o",exe],check=True)
rows=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
groups={"train":[],"hold":[],"phase":[],"other":[]}
for r in rows:
    if not (root/r["path"]).exists():continue
    which={"MegumiSFC":"train" if r["seed"]==1633980456 and not r["seat"] else "hold","Phase":"phase"}.get(r["name"],"other")
    groups[which].append(f"{r['bot_id']} {r['path']} {r['seed']} {r['seat']}")
for n,lines in groups.items():(out/(n+".list")).write_text("\n".join(lines))
def run(files,dst):
    with (out/dst).open("w") as stream:subprocess.run([exe,*files],stdout=stream,stderr=subprocess.DEVNULL,cwd=root,check=True)
run([out/"train.list"],"grid.txt")
scores=[list(map(int,l.split())) for l in (out/"grid.txt").read_text().splitlines()]
scores.sort(key=lambda r:1.8*r[6]+r[5]+.6*r[7]-1.7*r[8],reverse=True)
print(scores[:6],flush=True)
for mode in ("on","off"):(out/(mode+".cfg")).write_text(" ".join(map(str,[int(mode=="on"),*scores[0][:5]])))
def check(j):
    n,m=j;run([out/(n+".list"),out/(m+".cfg")],f"{n}-{m}.txt")
with ThreadPoolExecutor(2) as pool:list(pool.map(check,[(n,m) for n in groups for m in ("on","off")]))
