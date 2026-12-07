"""Split an observed match into kickoff possessions and record the actual touches."""
from pathlib import Path
import json
import math

ROOT=Path(__file__).resolve().parents[2]
DATA=ROOT/"runs/v5/scout"


def match(path, us):
    states={}; episodes=[]
    for line in path.read_text(encoding="utf8").splitlines():
        a=line.split()
        if a[0]=="S":
            t,sa,sb,x,y,vx,vy,*players=map(int,a[1:])
            states[t]=(x,y,vx,vy,[players[i:i+5] for i in range(0,20,5)])
        elif a[0]=="EV":
            t=int(a[1])
            if a[2]=="kickoff":
                episodes.append(dict(t=t,owner=int(a[3])==us,kicks=[],winner=None))
            if a[2]=="goal":
                episodes[-1].update(winner=int(a[3])==us,goal=t)
            if a[2]=="kick":
                k,kx,ky=map(int,a[3:6]);x,y,vx,vy,players=states[t]
                episodes[-1]["kicks"].append((t,k//2==us,k%2,kx*(1-2*us),ky,x if us==0 else 12000-x,y))
    return states,episodes


def show(path,us):
    _,eps=match(path,us)
    print(path.name,len(eps))
    for owner in (True,False):
        g=[ep for ep in eps if ep["owner"]==owner]
        print(owner,[(ep["t"],ep["winner"],ep.get("goal",1200)-ep["t"],[(k[0]-ep["t"],int(k[1]),k[2],k[3],k[4])for k in ep["kicks"][:4]])for ep in g[:8]])


if __name__=="__main__":
    import sys
    show(Path(sys.argv[1]),int(sys.argv[2]))
