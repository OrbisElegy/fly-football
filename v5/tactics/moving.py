from pathlib import Path
import hashlib,json,subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

here=Path(__file__).resolve().parent
root=here.parents[1]
out=root/"runs/v5/tactics/prts"
out.mkdir(parents=True,exist_ok=True)
raw=(root/"player-v4.cpp").read_bytes()
assert hashlib.sha256(raw).hexdigest().startswith("650b0c804877")
src=raw.decode().replace("struct MatchPlayer {",(here/"moving_test.hpp").read_text()+"\nstatic bool testing=false;static int lead=0,offset=0,hold=0,who=0;struct MatchPlayer { MovingRail mr{};bool using_moving=false;")
src=src.replace("radio.finish(f,p,slow?","Plan option=p;using_moving=mr.route(f,option,lead,offset,hold,who)&&testing;if(using_moving)p=option;radio.finish(f,p,slow?")
(out/"entry.cpp").write_bytes(src.encode())
exe=out/"verify.exe"
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(out),"-I"+str(root/"kit"),"-I"+str(root/"v4"),here/"moving.cpp","-o",exe],check=True)
rows=[r for r in json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8")) if r["name"]=="PRTS"]
for tag,rs in (("dev",[r for r in rows if r["seed"]==917655891]),("hold",[r for r in rows if r["seed"]!=917655891])):
    (out/(tag+".list")).write_text("\n".join(f"{r['path']} {r['seat']} {r['seed']}" for r in rs))
def run(tag,extra,name):
    with (out/name).open("w") as dst:subprocess.run([exe,out/(tag+".list"),*extra],cwd=root,stdout=dst,stderr=subprocess.DEVNULL,check=True)
run("dev",[],"grid.txt")
scores=defaultdict(lambda:[0,0,0,0,0])
for line in (out/"grid.txt").read_text().splitlines():
    seed,us,t,*k=map(int,line.split());l,o,h,w,f,on,winner,touch,ex,frames,active=k;s=scores[l,o,h,w]
    s[0]+=ex>=0;s[1]+=winner==us;s[2]+=winner==1-us;s[3]+=frames;s[4]+=touch>=0
rank=sorted(scores.items(),key=lambda q:(q[1][0],q[1][1]-q[1][2],-q[1][3]),reverse=True)
print("top",rank[:5],flush=True)
(out/"best.cfg").write_text(" ".join(map(str,rank[0][0])))
with ThreadPoolExecutor(2) as pool:list(pool.map(lambda tag:run(tag,[out/"best.cfg"],tag+".txt"),("dev","hold")))
