import argparse
import csv
import json
from pathlib import Path
import subprocess

root=Path(__file__).resolve().parents[2]
out=root/"runs/v5/perf"
parser=argparse.ArgumentParser()
parser.add_argument("source",type=Path)
parser.add_argument("label")
parser.add_argument("replays",nargs="*",type=Path)
args=parser.parse_args()
out.mkdir(parents=True,exist_ok=True)
src=args.source.read_text(encoding="utf8")
for key,block in (("inline Plan plan(const Frame& f) {",0),("void apply(const Frame& f, V acc_des, Plan& out) {",1),
                  ("        brain.decide(f, acc, kick, msg);",2),("bool board(const Frame& f,Plan& p,int mode){",3),
                  ("inline Option kick(const Frame& f,const ReachTable& tab) {",4)):
    assert key in src,key
    src=src.replace(key,key+" Scope time_"+str(block)+"("+str(block)+");" if block!=2 else "{Scope time_brain(2);"+key+"}")
entry=out/(args.label+"-profile.inc")
entry.write_text(src,encoding="utf8")
exe=out/(args.label+"-profile")
subprocess.run(["g++","-std=c++17","-O2","-I"+str(root/"kit"),'-DENTRY="'+str(entry)+'"',root/"v5/perf/profile.cpp","-o",exe],check=True)
all_rows=[]
for f in args.replays or sorted((root/"runs/v4").glob("b_*-650b0c804877-*.txt")):
    p=out/(args.label+"-"+f.stem+".csv")
    with p.open("w") as stream:
        subprocess.run([exe,f,f.stem.rsplit("-",1)[1]],stdout=stream,stderr=subprocess.DEVNULL,check=True)
    rows=list(csv.DictReader(p.open()))
    all_rows.extend([{**{k:int(v) for k,v in row.items()},"name":f.stem} for row in rows if int(row["tick"])>0])
summ={}
for key in ("total","plan","inverse","brain","board","kick"):
    arr=sorted(r[key]/1e6 for r in all_rows)
    summ[key]=[round(arr[min(len(arr)-1,int(len(arr)*q))],4) for q in (.50,.95,.99,.999,1)]
summ["worst"]=sorted(all_rows,key=lambda r:-r["total"])[:16]
(out/(args.label+"-profile.json")).write_text(json.dumps(summ,indent=1))
print({k:v for k,v in summ.items() if k!="worst"})
