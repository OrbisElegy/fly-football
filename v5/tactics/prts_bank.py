from pathlib import Path
import json,subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

here=Path(__file__).resolve().parent
root=here.parents[1]
out=root/"runs/v5/tactics/prts-bank"
out.mkdir(exist_ok=True,parents=True)
src=(root/"player-v4.cpp").read_text(encoding="utf8")
header=(here/"delayed_test.hpp").read_text()
header=header.replace("age>=2 && age<=5","age==1 && f.p[2].vx<=-33. && f.p[2].vy*f.bvy<0. && std::abs(f.p[2].vy)<=11.")
src=src.replace("struct MatchPlayer {",header+"\nstatic int x0=0,y0=0,x1=0,y1=0;static bool use_flank=false;struct MatchPlayer { DelayedFastPress custom{};bool active_flank=false;")
src=src.replace("radio.finish(f,p,slow?","Plan trial=p;active_flank=custom.route(f,trial,x0,y0,x1,y1,0)&&use_flank;if(active_flank)p=trial;radio.finish(f,p,slow?")
(out/"entry.cpp").write_bytes(src.encode())
runner=(here/"flank_full.cpp").read_text().replace("if(argc<2)return 2;",'if(argc<2)return 2;if(argc>2){std::ifstream c(argv[2]);c>>x0>>y0>>x1>>y1;}')
runner=runner.replace("first.bvx>=-45 && first.bvx<=65 && std::abs(first.bvy)>=115 && std::abs(first.bvy)<=235","first.bvx>=140 && first.bvx<=355 && std::abs(first.bvy)>635 && first.p[2].vx<=-33. && first.p[2].vy*first.bvy<0. && std::abs(first.p[2].vy)<=11.")
runner=runner.replace("for(int f:{0,1,2})for(bool enabled:{false,true}){","""for(int f:{0,1,2})for(bool enabled:{false,true}){
                    if(argc==2){
                      if(f||!enabled)continue;
                      for(int x:{3800,4700,5800})for(int y:{-2700,-1500,-550,500,1550})for(int rx:{1000,2300})for(int ry:{-1800,0,1800}){
                        x0=x;y0=y;x1=rx;y1=ry;auto v=branch(r,us,t,end,warm,true,f);
                        std::cout<<x<<' '<<y<<' '<<rx<<' '<<ry<<' '<<v.winner<<' '<<v.clean<<' '<<v.touch<<' '<<us<<'\\n';
                      }
                      continue;
                    }""")
runner=runner.replace("double ax=dir*a[player].ax+", "if(dx==0. && dy==0. && ref.pvx[player]==g.pvx[player] && ref.pvy[player]==g.pvy[player])continue;\n                double ax=dir*a[player].ax+")
(out/"runner.cpp").write_text(runner)
exe=out/"runner.exe"
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(out),"-I"+str(root/"v4"),out/"runner.cpp","-o",exe],check=True)
rows=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
groups={k:[] for k in ("dev","hold","other")}
for r in rows:
    tag=("dev" if r['seed']==917655891 else "hold") if r['name']=="PRTS" else "other"
    groups[tag].append(f"{r['bot_id']} {r['path']} {r['seed']} {r['seat']}")
for name,ls in groups.items():(out/(name+".list")).write_text("\n".join(ls))
def run(group,cfg,output):
    with (out/output).open("w") as dest:subprocess.run([exe,out/(group+".list"),*cfg],cwd=root,stdout=dest,stderr=subprocess.DEVNULL,check=True)
run("dev",[],"grid.txt")
scores=defaultdict(lambda:[0,0,0,0])
for l in (out/"grid.txt").read_text().splitlines():
    x,y,rx,ry,w,clean,touch,us=map(int,l.split());a=scores[x,y,rx,ry]
    a[0]+=w==us;a[1]+=w==1-us;a[2]+=clean;a[3]+=touch>=0
rank=sorted(scores.items(),key=lambda q:(q[1][0]-q[1][1],q[1][2],q[1][3]),reverse=True)
print(rank[:4],flush=True)
cfg=out/"best.cfg";cfg.write_text(" ".join(map(str,rank[0][0])))
with ThreadPoolExecutor(2) as pool:list(pool.map(lambda n:run(n,[cfg],n+".txt"),groups))
