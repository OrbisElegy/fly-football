"""Evaluate the immediate bank from recorded restarts with frozen seeds and seats."""
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

root=Path(__file__).resolve().parents[2]
out=root/"runs/v5/perf/opponent-review"
sys.path.insert(0,str(root))
from v5.pack import build

def setup():
    src=build(True,True,False,True,True).decode("utf8")
    route=(root/"v5/tactics/delayed_test.hpp").read_text()
    route=route.replace("DelayedFastPress","ImmediateTest").replace("age>=2 && age<=5","age==1").replace("f.bvx>=140 && f.bvx<=355","f.bvx>=155 && f.bvx<=335").replace("std::abs(f.bvy)>635","std::abs(f.bvy)>=675 && f.p[2].vx<0")
    knobs="static int use_flank; static int fx[]={4700,4700,3650,3700,5400},fy[]={-650,-1850,-1500,1300,-1800},rx[]={1000,2500,2600,2800,2600},ry[]={-1600,1400,1700,-1500,0};"
    src=src.replace("struct MatchPlayer {",route+"\n"+knobs+"\nstruct MatchPlayer {ImmediateTest route{};bool active_flank=false;")
    anchor="radio.finish(f,p,"
    assert src.count(anchor)==1
    src=src.replace(anchor,"Plan alt=p;int k=std::max(0,use_flank-1);active_flank=route.route(f,alt,fx[k],fy[k],rx[k],ry[k],0) && use_flank;if(active_flank)p=alt;"+anchor)
    (out/"entry.cpp").write_bytes(src.encode())
    code=(root/"v5/tactics/flank_full.cpp").read_text()
    code=code.replace("bool enabled,int feedback","int enabled,int feedback")
    code=code.replace("first.bvx>=-45 && first.bvx<=65 && std::abs(first.bvy)>=115 && std::abs(first.bvy)<=235","first.bvx>=155 && first.bvx<=335 && std::abs(first.bvy)>=675 && first.p[2].vx<0")
    code=code.replace("for(int f:{0,1,2})for(bool enabled:{false,true})","for(int f:{0,1,2})for(int enabled=0;enabled<=5;++enabled)")
    (out/"immediate.cpp").write_text(code)
    subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(root/"v4"),out/"immediate.cpp","-o",out/"immediate.exe"],check=True)

def run(row):
    path=Path(row["path"]);mid=path.stem
    config=out/(mid+".list");config.write_text(f'bot {path.as_posix()} {row["seed"]} {row["seat"]}\n')
    with (out/(mid+".result")).open("w") as fd:
        subprocess.run([out/"immediate.exe",config],cwd=root,stdout=fd,stderr=subprocess.DEVNULL,check=True)
    print(mid,flush=True)

if __name__=="__main__":
    if len(sys.argv)==1:setup()
    games=json.loads((out/"index.json").read_text())
    if len(sys.argv)>1:
        scout=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
        games=[r for r in scout if r["bot_id"]!="b_4c559e88ca13"]
    with ThreadPoolExecutor(max_workers=3) as pool:list(pool.map(run,games))
