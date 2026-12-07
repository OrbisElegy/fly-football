"""Look for free kickoff shots using a conservative physical reach envelope."""
from collections import Counter
import math
from pathlib import Path
import numpy as np
from collect import ROOT,DEST,read

def best_shot(body,by):
    angles=np.linspace(-.28,.28,113)
    vx=np.rint(799*np.cos(angles)).astype(int);vy=np.rint(799*np.sin(angles)).astype(int)
    x=np.full(vx.shape,6000);y=np.full(vx.shape,by)
    live=np.ones(vx.shape,dtype=bool);margin=np.full(vx.shape,4000.)
    rx=400*(np.arange(0,16)-9*(1-.9**np.arange(0,16)))
    for k in range(1,14):
        x+=vx;y+=vy
        for ox,oy in body:
            dx=np.hypot(x-ox,y-oy)-rx[k]
            margin=np.where(live,np.minimum(margin,dx),margin)
        went=live & (x>12000)
        live[went]=False
        margin[(went & ((y<3005)|(y>4995)))]=-1e4
        vx=np.trunc(vx*.97).astype(int);vy=np.trunc(vy*.97).astype(int)
    i=np.argmax(margin)
    return round(margin[i]),int(np.rint(799*np.cos(angles[i]))),int(np.rint(799*np.sin(angles[i])))

if __name__=="__main__":
    counts=Counter()
    for g in read(DEST/"episodes.json"):
        states={}
        for line in (ROOT/g["path"]).read_text(encoding="utf8").splitlines():
            if line.startswith("S "):
                tick,sa,sb,bx,by,vx,vy,*pos=map(int,line.split()[1:])
                if bx!=6000 or vx or vy:continue
                body=[(pos[10*(1-g["seat"])+j],pos[10*(1-g["seat"])+j+1]) for j in (0,5)]
                body=[(12000-x if g["seat"] else x,y) for x,y in body]
                states[tick]=(body,by)
        for e in g["episodes"]:
            if e["owner"]!=g["seat"] or e["start"] not in states:continue
            best=best_shot(*states[e["start"]])
            key="own" if e["winner"]==g["seat"] else ("conceded" if e["winner"]!=None else "end")
            counts[(g["name"],key)]+=1
            if best[0]>500:
                counts[(g["name"],key+"-safe")]+=1
                if key!="own":print(g["name"],g["id"],e["start"],key,best,flush=True)
    print(counts)
