import json,math
from collections import Counter,defaultdict,deque
from pathlib import Path
from episodes import match
root=Path(__file__).resolve().parents[2];out=root/"runs/v5/tactics/prts"
rows=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
games=[(r["name"],root/r["path"],r["seat"])for r in rows]
for p in (root/"runs/v5/trials").glob("*/b_*.txt"):
    js=json.loads(p.with_suffix(".json").read_text(encoding="utf8"));games.append((js["opponent_name"],p,int(js["swap_seats"])))
for p in (root/"runs/v4").glob("b_065ba3f17bb3-*.txt"):games.append(("PRTS old",p,int(p.stem.split("-")[-1])))
def spans(indices):
    r=[]
    for n in indices:
        if r and r[-1][1]==n-1:r[-1][1]=n
        else:r.append([n,n])
    return r
def scan(path,us):
    quiet=0;anchor=0;edge=0;wait=-1;moving=[dict(c=0,until=-1,side=1),dict(c=0,until=-1,side=1)]
    result=[[],[],[]]; trail=deque(maxlen=7)
    for line in path.read_text(encoding="utf8").splitlines():
        if not line.startswith("S "):continue
        t,sa,sb,x,y,vx,vy,*p=map(int,line.split()[1:]);d=min(y,8000-y);sign=1 if y<4000 else -1;opp=10*(1-us)
        if t>=1200:continue
        xx=12000-x if us else x;vv=-vx if us else vx;dx=p[opp]-x;ex=p[opp+5]-x;dy=p[opp+1]-y;ey=p[opp+6]-y
        if (sa,sb)[us]>=(sa,sb)[1-us]:quiet=0;edge=0;wait=-1;anchor=0
        else:
            trapped=d<=235 and 1400<x<10600 and dx*ex<0 and max(abs(dx),abs(ex))<480 and max(abs(dy),abs(ey))<285 and math.hypot(vx,vy)<118
            if not trapped or edge!=sign or abs(x-anchor)>210:quiet=0;anchor=x
            if trapped:
                quiet+=1
                if quiet>=20:wait=t+58
            edge=sign
            if d>1050:quiet=0;wait=-1
            if t<=wait:result[0].append(t)
        for idx,st in enumerate(moving):
            good=d<=250 and 1250<xx<10600 and dx*ex<0 and max(abs(dx),abs(ex))<610 and max(abs(dy),abs(ey))<490 and -190<vv<-38 and abs(vy)<115
            if idx:good=good and len(trail)>=7 and trail[0]-xx>245
            st['c']=(min(8,st['c']+1) if idx else st['c']+1) if good and sign==st['side'] else max(0,st['c']-2)
            if st['c']>=5:st['until']=t+8;st['side']=sign
            on=t<=st['until'] and d<=450 and xx>=1150
            if not on and not good:st['side']=sign
            if on:result[idx+1].append(t)
        trail.append(xx)
    return result
def comparable():
    d=defaultdict(list)
    for name,p,us in games:
        if name!="PRTS old":continue
        st,es=match(p,us);_,our,seed,_=p.stem.split("-")
        for e in es:
            ks=e["kicks"];t=e["t"]
            if e["owner"] or len(ks)<2:continue
            first,second=ks[:2]
            if first[0]!=t or first[3]<145 or abs(first[4])<680 or second[1] or second[2]!=1 or second[0]-t>17:continue
            x,y,vx,vy,pl=st[t]
            k=(seed,us,y,*[v[1] for v in pl],first[3],first[4])
            d[k].append([our,t,second[0]-t,*second[3:5],second[5],second[6]])
    groups=[dict(key=k,samples=v) for k,v in d.items() if len(set(q[0] for q in v))>1]
    diverged=[g for g in groups if any(math.hypot(a[3]-b[3],a[4]-b[4])>300 for a in g["samples"] for b in g["samples"])]
    return dict(repeated=len(groups),substantial=len(diverged),examples=diverged,groups=groups)
reports=[];totals=defaultdict(Counter)
for name,p,u in games:
    stat,orig,guard=scan(p,u)
    if not (stat or orig or guard):continue
    report=dict(name=name,path=p.relative_to(root).as_posix(),seat=u,pin=spans(stat),moving=spans(orig),guarded=spans(guard),overlap=len(set(orig)&set(stat)),guarded_overlap=len(set(guard)&set(stat)))
    reports.append(report); totals[name].update(games=1,pin=len(stat),moving=len(orig),guarded=len(guard),overlap=report["overlap"],guarded_overlap=report["guarded_overlap"])
responses=comparable()
(out/"handoff.json").write_text(json.dumps(dict(games=reports,summary=totals,return_audit=responses),ensure_ascii=False,indent=2),encoding="utf8")
print(totals);print("same-layout different returns",responses["repeated"],responses["substantial"],responses["examples"][:1])
