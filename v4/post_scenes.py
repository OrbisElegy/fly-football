"""Export end-line pins with documented player order and actual opponent actions."""
from pathlib import Path
import argparse
import math

def export(files,out):
    count=0
    for f in files:
        seat=None;states={};actions={}
        for line in f.read_text(encoding="utf8").splitlines():
            a=line.split()
            if not a:continue
            if a[0]=="PLAYER" and a[4]=="PRTS":seat=int(a[1])//2
            if a[0]=="S":
                v=list(map(int,a[1:]));states[v[0]]=v
            if "|" in line:actions[int(a[0])]=[list(map(int,s.split())) for s in line.split("|")[1:]]
        if seat is None:continue
        kept=0
        for t in range(100,1081,17):
            a=states[t]; bx,by=a[3:5]; d=min(by,8000-by)
            if not (2200<d<2950 and (bx<380 if seat else bx>11620)
                    and max(math.hypot(a[7+5*j]-bx,a[8+5*j]-by) for j in (2*seat,2*seat+1))<680):continue
            if kept and t-kept<150:continue
            kept=t
            print(seat,*a,file=out)
            for k in range(t,t+104):
                print(*actions[k][2*seat][:4],*actions[k][2*seat+1][:4],file=out)
            count+=1
    return count

if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("out",type=Path);p.add_argument("files",type=Path,nargs="+")
    a=p.parse_args()
    with a.out.open("w") as out:print(export(a.files,out),"end-line scenes")
