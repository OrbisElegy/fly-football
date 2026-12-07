"""Measure observed contact on the same four official fixtures before and after V6."""
from collections import Counter
import json
from math import hypot
from block_analyze import ROOT,parse_replay,obs_transform,act_transform

OUT=ROOT/"runs/v6"
LEADER="b_262ff161443b"

def measure(path,seat):
    states,actions,events=parse_replay(path)
    counts=Counter()
    start=None
    for tick in range(1200):
        for kind,data in events.get(tick,()):
            if kind=="kickoff":
                start="own" if data[0]==seat else "opponent"
                counts[f"{start}_restarts"]+=1
            if kind=="goal" and start is not None:
                winner="scored" if data[0]==seat else "conceded"
                counts[f"{start}_restart_{winner}"]+=1
                start=None
        bx,by,_,_,ours,theirs=obs_transform(states[tick],seat)
        acc,_=act_transform(actions[tick],seat)
        for p,a in zip(ours,acc):
            if hypot(p[0]-bx,p[1]-by)<=600:continue
            counts["off_ball"]+=1
            enemy=min(theirs,key=lambda q:hypot(q[0]-p[0],q[1]-p[1]))
            dx,dy=enemy[0]-p[0],enemy[1]-p[1]
            distance=hypot(dx,dy)
            if distance>650:continue
            counts["close"]+=1
            power=hypot(a[0],a[1])
            if power>10 and (dx*a[0]+dy*a[1])>.25*distance*power:
                counts["pushing"]+=1
                if bx<6000:counts["pushing_own_half"]+=1
    return dict(counts)

if __name__=="__main__":
    rows=[]
    for seed in (1608801353,1009242328):
        for seat in (0,1):
            name=f"{LEADER}-{seed}-{seat}.txt"
            v5=(OUT/"trials/2c884ca9d96c"/name if seed==1608801353 else
                OUT/"scout/replays"/("m_e6ddb37e833fd3ec.txt" if seat else "m_02bdba4728f92735.txt"))
            v6=OUT/"trials/2f82010549e9"/name
            rows.append(dict(seed=seed,seat=seat,v5=measure(v5,seat),v6=measure(v6,seat)))
    total={v:dict(sum((Counter(r[v]) for r in rows),Counter())) for v in ("v5","v6")}
    (OUT/"paired-screens.json").write_text(json.dumps(dict(rows=rows,total=total),indent=1))
    print(total)
