from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import hashlib
import json
import os
import subprocess
import sys

here=Path(__file__).resolve().parent
root=here.parents[1]
out=root/"runs/v5/tactics"
out.mkdir(parents=True,exist_ok=True)
compiler=str(root/".tools/w64devkit/bin/g++.exe") if os.name=="nt" else "g++"
exe=out/("verify.exe" if os.name=="nt" else "verify")
src=(root/"player-v4.cpp").read_bytes()
assert hashlib.sha256(src).hexdigest().startswith("650b0c804877")
body=src.decode()
knobs="static int front_x=6000, spread=0, rear_x=2450, rear_y=250, style=1;static bool enabled=false;"
body=body.replace("struct MatchPlayer {",(here/"short_pass.hpp").read_text()+"\n"+knobs+"\nstruct MatchPlayer { ShortPassPress short_pass{};")
body=body.replace("radio.finish(f,p,slow?", "Plan test=p;bool short_used=short_pass.route(f,test,front_x,spread,rear_x,rear_y,style);if(enabled && short_used)p=test;\n        radio.finish(f,p,slow?")
(out/"entry.cpp").write_bytes(body.encode())
subprocess.run([compiler,"-O2","-std=c++17","-I"+str(out),"-I"+str(root/"kit"),str(here/"verify.cpp"),"-o",str(exe)],check=True)
index=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
groups={"train":[],"other":[],"hold":[]}
for r in index:
    if not (root/r["path"]).exists():continue
    if r["bot_id"]=="b_4629e826dce4":group="train" if r["seed"]==351680287 and not r["seat"] else "hold"
    else:group="other"
    groups[group].append(f"{r['bot_id']} {r['path']} {r['seed']} {r['seat']}")
for n,data in groups.items():(out/(n+".list")).write_text("\n".join(data)+"\n")
def run(args,dest):
    with (out/dest).open("w") as stream:subprocess.run([exe,*args],stdout=stream,stderr=subprocess.DEVNULL,cwd=root,check=True)
run([out/"train.list"],"grid.txt")
rows=[list(map(int,s.split())) for s in (out/"grid.txt").read_text().splitlines()]
rows.sort(key=lambda r:(2*r[6]+r[5]+r[7]-2*r[8],-r[8]),reverse=True)
print("best",rows[:4],flush=True)
for mode in ("off","on"):
    (out/(mode+".cfg")).write_text(" ".join(map(str,[int(mode=="on"),*rows[0][:5]])))
def verify(job):
    split,mod=job
    run([out/(split+".list"),out/(mod+".cfg")],f"{split}-{mod}.txt")
with ThreadPoolExecutor(2) as pool:list(pool.map(verify,[(s,m) for s in groups for m in ("off","on")]))
