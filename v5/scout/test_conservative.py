"""Reconstruct the complete history and branch only when the match permits the new route."""
import json
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from collect import ROOT,DEST,read,save

here=Path(__file__).parent
src=(DEST/"conservative.cpp").read_text(encoding="utf8")
src=src.replace("struct MatchPlayer {","static int option=0;\nstruct MatchPlayer {")
src=src.replace("bool used_layoff=layoff.apply(f,p);","Plan backup=p; bool used_layoff=layoff.apply(f,p); if(!option){p=backup;used_layoff=false;}")
(DEST/"conservative-entry.cpp").write_text(src)
tool=(here/"pass_test.cpp").read_text().replace('"pass-entry.cpp"','"conservative-entry.cpp"').replace('"../../v4/league_verify.cpp"','"league_verify.cpp"').replace('"../../kit/train/bots.hpp"','"train/bots.hpp"')
tool=tool.replace('if(rr[t].kickoff==us){','''if(rr[t].kickoff==us){
            auto probe=mem[0];option=1;probe.act(to_frame(rr[t].g.observe(2*us)));
            if(!probe.layoff.trial){option=0;for(int i=0;i<2;++i)mem[i].act(to_frame(rr[t].g.observe(2*us+i)));continue;}''')
(DEST/"conservative-test.cpp").write_text(tool)
exe=DEST/"conservative-test"
subprocess.run(["g++","-O2","-std=c++17","-I",str(ROOT/"kit"),"-I",str(ROOT/"v4"),str(DEST/"conservative-test.cpp"),"-o",exe],check=True)
games=read(DEST/"index.json")
def game(job):
    g,m=job
    res=subprocess.check_output([exe,ROOT/g["path"],str(g["seat"]),str(m)],stderr=subprocess.DEVNULL,text=True)
    return [dict(match=g["id"],name=g["name"],seed=g["seed"],seat=g["seat"],mode=m,start=t,
                 feedback=feed,winner=w,when=end,layoff=a,receiver=b,striker=c)
            for t,feed,w,end,a,b,c,_ in (map(int,l.split()) for l in res.splitlines())]
with ThreadPoolExecutor(3) as pool:data=[x for q in pool.map(game,[(g,m) for g in games for m in (0,1)]) for x in q]
save(DEST/"conservative-windows.json",data)
from collections import Counter
for n in dict.fromkeys(r["name"] for r in games):
    print(n,[(m,Counter("scored" if x["winner"]==x["seat"] else ("conceded" if x["winner"]>=0 else "ongoing") for x in data if x["mode"]==m and x["name"]==n and x["feedback"]==1)) for m in (0,1)])
