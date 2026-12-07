from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import json,subprocess
from episodes import match

here=Path(__file__).resolve().parent;root=here.parents[1];out=root/"runs/v5/tactics/prts"
moving=(here/"moving_rail.hpp").read_text()
moving=moving.replace("double launch_x=0;","double launch_x=0;std::array<double,7> x_history{};")
moving=moving.replace("bool moving=depth", """double previous=x_history[f.t%7];x_history[f.t%7]=f.bx;
        bool moving=f.t>=7 && previous-f.bx>245. && depth""")
moving=moving.replace("?confirmed+1:", "?std::min(8,confirmed+1):")
(out/"moving_rail_guarded.hpp").write_text(moving)
pin=(root/"v5/scout/pin_release.hpp").read_text()
src=(root/"player-v4.cpp").read_text(encoding="utf8")
src=src.replace("struct MatchPlayer {",moving+"\n"+pin+"\nstatic bool testing=false;static int lead=0,offset=0,hold=0,who=0;struct MatchPlayer { MovingRailDefense mr{};PinRelease pr{};bool using_moving=false;")
src=src.replace("radio.finish(f,p,slow?","Plan option=p;using_moving=mr.route(f,option)&&testing;if(using_moving)p=option;bool pin=pr.route(f,p);radio.finish(f,p,pin?15:using_moving?17:slow?")
(out/"guard_entry.cpp").write_bytes(src.encode())
runner=(here/"moving.cpp").read_text().replace('#include "entry.cpp"','#include "guard_entry.cpp"')
runner=runner.replace("std::ifstream list(argv[1]);std::string file;int us,seed;","std::ifstream list(argv[1]);std::string file;int us,seed,t0;")
runner=runner.replace("while(list>>file>>us>>seed){","while(list>>file>>us>>seed>>t0){")
runner=runner.replace("if(r[t].kickoff==1-us && t+1<1200){","if(t==t0 && t+1<1200){")
runner=runner.replace("if(q.bvx>145. && q.bvx<375. && std::abs(q.bvy)>180. && std::abs(q.bvy)<380.){","{")
f=out/"guard.cpp";f.write_text(runner);exe=out/"guard.exe"
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(out),"-I"+str(root/"kit"),"-I"+str(root/"v4"),f,"-o",exe],check=True)
index=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"));metas={r['path']:r for r in index}
hands=json.loads((out/"handoff.json").read_text(encoding="utf8"));groups={k:[]for k in ("dev","hold","old","weak","other")}
for d in hands["games"]:
    p=root/d["path"];us=d['seat'];s,es=match(p,us)
    if d['path'] in metas:seed=metas[d['path']]['seed']
    else:seed=int(p.stem.split("-")[-2])
    old=d["name"]=="PRTS old"
    if old and "650b0c804877" not in p.name:continue
    for e in es:
        start=e['t'];end=e.get('goal',1200)
        if d['name']=="PRTS" or old:
            if e['owner'] or not e['kicks']:continue
            k=e['kicks'][0]
            if not (180<abs(k[4])<370 and k[3]>150):continue
            tag="old" if old else ("dev" if seed==917655891 else "hold")
        else:
            relevant=[a for a,b in d["moving"] if start<=a<=end]
            if not relevant:continue
            start=max(start,min(relevant)-25)
            tag="weak" if d['name']=="弱陪练" else "other"
        groups[tag].append(f"{d['path']} {us} {seed} {start}")
def run(item):
    tag,spec=item;lst=out/(tag+"-guard.list");lst.write_text("\n".join(spec))
    with (out/(tag+"-guard.txt")).open("w") as dst:subprocess.run([exe,lst,out/"best.cfg"],cwd=root,stdout=dst,stderr=subprocess.DEVNULL,check=True)
with ThreadPoolExecutor(2) as pool:list(pool.map(run,groups.items()))
