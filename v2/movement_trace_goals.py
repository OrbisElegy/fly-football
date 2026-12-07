import csv
import sys
from pathlib import Path

for source in sys.argv[1:]:
    rows=list(csv.reader(Path(source).open()))
    tape=[];header=None
    for data in rows:
        a=list(map(int,data))
        seed,seat,t,sa,sb,*_=a
        if t==0:tape=[]
        elif tape and (sa,sb)!=tuple(tape[-1][3:5]):
            scorer=0 if sa>tape[-1][3] else 1
            if scorer!=seat:
                hit=None
                for b in reversed(tape[-80:]):
                    for j in range(scorer*2,scorer*2+2):
                        kx,ky=b[31+j*4:33+j*4]
                        if kx or ky:
                            hit=b,j,kx,ky
                            break
                    if hit:break
                if hit:
                    b,j,kx,ky=hit
                    def xy(x,y):return (12000-x if seat else x,y)
                    bodies=[xy(*b[9+i*5:11+i*5]) for i in (seat*2,seat*2+1)]
                    print(seed,seat,t-b[2],*xy(*b[5:7]),min(bodies),max(bodies))
        tape.append(a)
