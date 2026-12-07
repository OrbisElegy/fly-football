"""Paired 70-tick neural branches of every actual V4 possession matching FlankDefense."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import json,subprocess
here=Path(__file__).resolve().parent;root=here.parents[1];out=root/"runs/v5/tactics/flank-full"
out.mkdir(exist_ok=True,parents=True)
src=(root/"player-v4.cpp").read_text(encoding="utf8");header=(root/"v5/flank.hpp").read_text()
assert "switch_tick=5,target_x=4350,offset_y=2500" in header
src=src.replace("struct MatchPlayer {",header+"\nstatic bool use_flank=false;\nstruct MatchPlayer { FlankDefense flank{};bool active_flank=false;")
src=src.replace("radio.finish(f,p,slow?","Plan branch_plan=p;active_flank=flank.route(f,branch_plan) && use_flank;if(active_flank)p=branch_plan;\n        radio.finish(f,p,slow?")
(out/"entry.cpp").write_bytes(src.encode())
exe=out/"verify.exe"
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(out),"-I"+str(root/"v4"),here/"flank_full.cpp","-o",exe],check=True)
rows=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
paths=list(dict.fromkeys((r["bot_id"],r["path"],r["seed"],r["seat"])for r in rows))
names={r["bot_id"]:r["name"] for r in rows}
def one(item):
    bot,p,seed,us=item;ref=Path(p).stem
    spec=out/(ref+".list");spec.write_text(f"{bot} {p} {seed} {us}\n")
    text=subprocess.check_output([exe,spec],cwd=root,stderr=subprocess.DEVNULL,text=True)
    return [dict(bot=bot,name=names[bot],match=ref,seed=s,seat=u,start=t,actual=recorded,feedback=f,enabled=on,
                 winner=w,goal_age=age,touch=touch,clean=clean,used=used,switched=switched)
            for line in text.splitlines()for s,u,t,recorded,f,on,w,age,touch,clean,used,switched in [map(int,line.split()[1:])]]
with ThreadPoolExecutor(3)as pool:result=[r for group in pool.map(one,paths) for r in group]
(out/"branches.json").write_text(json.dumps(result,ensure_ascii=False),encoding="utf8")
for name in sorted({r["name"] for r in result}):
    for feed in range(3):
        groups=[[r for r in result if r["name"]==name and r["feedback"]==feed and r["enabled"]==on]for on in (0,1)]
        print(name,feed,len(groups[0]),[(sum(r["winner"]==r["seat"] for r in g),sum(r["winner"]==1-r["seat"] for r in g),
                                       sum(r["winner"]<0 for r in g),sum(r["touch"]>=0 for r in g),
                                       sum(r["winner"]==r["actual"] for r in g))for g in groups],flush=True)
