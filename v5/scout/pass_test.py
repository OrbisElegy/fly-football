import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import subprocess
from collect import DEST,ROOT,read,save

here=ROOT/"v5/scout"
p=argparse.ArgumentParser();p.add_argument("--broader",action="store_true");p.add_argument("--all",action="store_true");args=p.parse_args()
src=(ROOT/"player-v4.cpp").read_text(encoding="utf8")
src=src.replace("struct MatchPlayer {",(here/"wall_pass.hpp").read_text()+"\nstatic int option=0;\nstruct MatchPlayer { WallPass pass{};")
src=src.replace("radio.finish(f,p,slow?","if(option)pass.apply(f,p,option);\n        radio.finish(f,p,slow?")
(DEST/"pass-entry.cpp").write_text(src,encoding="utf8")
exe=DEST/"pass-window"
subprocess.run(["g++","-O2","-std=c++17","-I",str(DEST),"-I",str(ROOT/"kit"),str(here/"pass_test.cpp"),"-o",str(exe)],check=True)
g=read(DEST/"episodes.json")
rows=g if args.all else ([m for m in g if m["name"] in ("弱陪练","MegumiSFC","豆包不是区","Neon-High 继续工程师","Phase")] if args.broader else [m for m in g if m["name"]=="弱陪练"])
def run(data):
    m,v=data
    res=subprocess.check_output([exe,ROOT/m["path"],str(m["seat"]),str(v)],stderr=subprocess.DEVNULL,text=True)
    return [dict(match=m["id"],name=m["name"],seed=m["seed"],seat=m["seat"],variant=v,t=t,feedback=fb,
                 winner=w,scored=when,layoff=a,return_pass=b,striker=c,different=d)
            for t,fb,w,when,a,b,c,d in (map(int,l.split()) for l in res.splitlines())]
with ThreadPoolExecutor(3) as pool:
    data=[r for batch in pool.map(run,[(m,v) for m in rows for v in ((0,2) if args.all else range(4))]) for r in batch]
save(DEST/("pass-all.json" if args.all else "pass-windows.json"),data)
for name in sorted(set(x["name"] for x in data)):
    for v in range(4):
        group=[x for x in data if x["name"]==name and x["variant"]==v]
        print(name,v,[(fb,Counter("win" if x["winner"]==x["seat"] else "loss" if x["winner"]==1-x["seat"] else "open"
                    for x in group if x["feedback"]==fb),sum(x["striker"]>=0 for x in group if x["feedback"]==fb)) for fb in (0,1)],flush=True)
