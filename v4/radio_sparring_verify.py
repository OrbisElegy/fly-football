"""Run the adaptive rail sparring partner under the kit referee and summarize its pin."""
import argparse
import hashlib
import itertools
import json
import math
from pathlib import Path
import subprocess
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"kit"))
from play import run_match, require_arena


def summarize(path,seat):
    states=[]
    events=[]
    for line in path.read_text(encoding="utf-8").splitlines():
        row=line.split()
        if row[0]=="EV" and row[2]=="goal" and int(row[3])==seat:
            events.append(int(row[1]))
        if row[0]!="S":
            continue
        tick,sa,sb,x,y,vx,vy,*pos=map(int,row[1:])
        # Our geometry advances right and treats the top and bottom symmetrically.
        near=max(math.hypot(pos[i]-x,pos[i+1]-y) for i in (10*seat,10*seat+5))
        x=12000-x if seat else x
        depth=min(y,8000-y)
        gap=min(depth-150,(11000-x+depth)/math.sqrt(2)-150,11850-x)
        pin=near<=650 and gap<=240 and math.hypot(vx,vy)<=150
        states.append((pin,tick,x,y))
    spans=[(block[0][1:],block[-1][1:]) for k,g in itertools.groupby(states,key=lambda a:a[0])
           if k and len(block:=list(g))>=5]
    spans.sort(key=lambda s:s[0][0]-s[1][0])
    return {"pin_frames":sum(s[0] for s in states),"longest":spans[:2],"goals":events}


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--out",type=Path,default=ROOT/"runs/v4/rail-sparring")
    parser.add_argument("--seeds",type=int,nargs="+",default=[602712,602713])
    parser.add_argument("--v3",type=Path)
    args=parser.parse_args()
    args.out.mkdir(parents=True,exist_ok=True)
    src=ROOT/"v4/rail_sparring.cpp"
    binary=args.out/"rail_sparring"
    subprocess.run(["g++","-std=c++17","-O2","-I",str(ROOT/"kit"),str(src),"-o",str(binary)],check=True)
    cand=args.v3
    if cand is None:
        v3=ROOT/"player-v3.cpp"
        cand=ROOT/"kit/build"/("player-v3_"+hashlib.sha256(v3.read_bytes()).hexdigest()[:10])
        if not cand.exists():
            cand=args.out/"player-v3"
            subprocess.run(["g++","-std=c++17","-O2","-I",str(ROOT/"kit"),str(v3),"-o",str(cand)],check=True)
    for seed in args.seeds:
        for seat in (0,1):
            out=args.out/f"{seed}-{seat}.txt"
            teams=[("sparring",binary.resolve()),("v3",cand.resolve())]
            if seat:teams.reverse()
            game=run_match(require_arena(),*teams,seed=seed,replay=out.resolve())
            print(json.dumps({"seed":seed,"seat":seat,"score":game["score"],"faults":[s["faults"] for s in game["seats"]],
                              **summarize(out,seat)}),flush=True)


if __name__=="__main__":
    main()
