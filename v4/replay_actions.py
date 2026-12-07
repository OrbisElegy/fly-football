"""Compare candidate outputs on the complete histories of earlier private matches."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess

ROOT=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument("candidate",type=Path)
parser.add_argument("tested",type=Path)
parser.add_argument("output",type=Path)
args=parser.parse_args()
digest=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
folder=ROOT/"runs/v4"
exe=folder/("replay-actions-"+digest(args.candidate)[:12])
subprocess.run(["g++","-O2","-std=c++17","-I",str(ROOT/"kit"),
                '-DENTRY="'+str(args.candidate.resolve())+'"',str(ROOT/"v4/replay_actions.cpp"),"-o",exe],check=True)
traces=sorted(folder.glob("b_*-"+digest(args.tested)[:12]+"-*.txt"))
games=[]
for trace in traces:
    seat=trace.stem.rsplit("-",1)[1]
    line=subprocess.check_output([exe,trace,seat],stderr=subprocess.DEVNULL,text=True)
    different,first=map(int,line.split()[-2:])
    games.append(dict(replay=trace.name,compared=2400,different=different,first=first,detail=line.split()[-3]))
out=dict(candidate=digest(args.candidate),tested=digest(args.tested),games=games)
args.output.write_text(json.dumps(out,indent=1),encoding="utf8")
print("replays",len(games),"identical",sum(g["different"]==0 for g in games),"actions",2400*len(games))
