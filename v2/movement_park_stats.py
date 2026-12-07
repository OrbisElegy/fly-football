import csv
from pathlib import Path
import sys
import math

for path in sys.argv[1:]:
    print(path)
    n=behind=slow=held=wall=0; edges={}; egs=0;prev=None
    for row in csv.reader(Path(path).open()):
        a=list(map(int,row))
        seed,seat,t,sa,sb,bx,by,bvx,bvy=a[:9]
        margin=(sa-sb)*(1 if seat==0 else -1)
        n+=1
        if margin>=0: continue
        behind+=1
        if math.hypot(bvx,bvy)>80: continue
        slow+=1
        bodies=[(a[9+i*5],a[10+i*5]) for i in range(4)]
        ed=min(math.hypot(x-bx,y-by) for x,y in bodies[(seat^1)*2:(seat^1)*2+2])
        if ed>850:continue
        held+=1
        if min(bx,by,12000-bx,8000-by)>900:continue
        wall+=1
        if egs<6 and t%100==0:
            print("eg",t,(bx,by),bodies);egs+=1
    print(n,behind,slow,held,wall)
