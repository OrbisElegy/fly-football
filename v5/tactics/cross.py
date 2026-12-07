from pathlib import Path
import hashlib,json,subprocess
from concurrent.futures import ThreadPoolExecutor
here=Path(__file__).resolve().parent;root=here.parents[1];out=root/"runs/v5/tactics/cross"
out.mkdir(parents=True,exist_ok=True)
base=root/"runs/v5/trials/cea3e8a9755e"
src=(base/"player.cpp").read_text(encoding="utf8");assert hashlib.sha256(src.encode()).hexdigest().startswith("cea3e8a9755e")
head=(here/"cross_test.hpp").read_text()
knobs="static int front_x=4300,spread=750,rear_x=4,rear_y=0,style=0;static bool enabled=false;"
src=src.replace("struct MatchPlayer {",head+"\n"+knobs+"\nstruct MatchPlayer { CrossKeeper keep_cross{}; bool active_flank=false;")
src=src.replace("radio.finish(f,p,","Plan option=p;active_flank=keep_cross.route(f,option,front_x,spread,rear_x,rear_y)&&enabled;if(active_flank)p=option;\n        radio.finish(f,p,")
(out/"entry.cpp").write_bytes(src.encode())
exe=out/"harness.exe"; runner=(here/"flank_full.cpp").read_text().replace("use_flank=enabled","::enabled=enabled").replace("use_flank=false","::enabled=false")
runner=runner.replace("if(argc<2)return 2;","if(argc<2)return 2;\n    if(argc>2){std::ifstream spec(argv[2]);spec>>front_x>>spread>>rear_x>>rear_y;}")
runner=runner.replace("for(int f:{0,1,2})for(bool enabled:{false,true}){","for(int f:{0,1,2})for(bool enabled:{false,true}) {if(argc==2){if(f||!enabled)continue;\nfor(int x:{2600,3900,5200,6300})for(int y:{-500,500,1500,2800})for(int gain:{2,4,6})for(int seen:{0,1}){front_x=x;spread=y;rear_x=gain;rear_y=seen;auto v=branch(r,us,t,end,warm,true,f);std::cout<<x<<' '<<y<<' '<<gain<<' '<<seen<<' '<<v.winner<<' '<<v.clean<<' '<<v.touch<<' '<<us<<'\\n';}continue;}")
(out/"harness.cpp").write_text(runner)
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(out),"-I"+str(root/"v4"),out/"harness.cpp","-o",exe],check=True)
source=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
groups={"dev":[],"hold":[],"v4":[],"other":[]}
for p in sorted(base.glob("b_*.txt")):
    bot,h,seed,us=p.stem.split("-"); g="other" if bot!="b_71433a36699b" else ("dev" if us=="1" else "hold")
    groups[g].append(f"{bot} {p.relative_to(root).as_posix()} {seed} {us}")
for r in source:
    if r["name"] in ("豆包不是区","212"):groups["v4"].append(f"{r['bot_id']} {r['path']} {r['seed']} {r['seat']}")
for n,lines in groups.items():(out/(n+".list")).write_text("\n".join(lines))
def run(args,file):
    with (out/file).open("w") as f:subprocess.run([exe,*args],cwd=root,stderr=subprocess.DEVNULL,stdout=f,check=True)
run([out/"dev.list"],"grid.txt")
from collections import defaultdict
scores=defaultdict(lambda:[0,0,0,0])
for l in (out/"grid.txt").read_text().splitlines():
    x,y,g,s,w,clean,touch,us=map(int,l.split());r=scores[x,y,g,s];r[0]+=w==us;r[1]+=w==1-us;r[2]+=clean;r[3]+=touch>=0
rank=sorted(scores.items(),key=lambda z:(z[1][0]-z[1][1]+.25*z[1][2],z[1][3]),reverse=True)
print("best",rank[:7],flush=True)
(out/"best.cfg").write_text(" ".join(map(str,rank[0][0])))
with ThreadPoolExecutor(2) as pool:list(pool.map(lambda n:run([out/(n+".list"),out/"best.cfg"],n+".txt"),groups))
