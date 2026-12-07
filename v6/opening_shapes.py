import json,sys
from collections import Counter,defaultdict
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"v5"))
from restarts import episodes
def collect(folder, pool):
    entries=[]
    for g in pool:
        path=ROOT/folder/"replays"/(g["match_id"]+".txt")
        if not path.exists():continue
        us=next(s["seat"] for s in g["seats"] if s["bot_id"]=="b_9c496a24e61c")
        epi=episodes(dict(seat=us,path=path))
        states={int(l.split()[1]):list(map(int,l.split()[1:])) for l in path.read_text(encoding="utf8").splitlines() if l.startswith("S ")}
        for e in epi:
            if not e["us"] or not e["k"]:continue
            t,ours,role,kx,ky=e["k"][0]
            if not ours or role or t!=e["t"]:continue
            row=states[t];y=row[4];back=row[13+10*us];enemy=row[8+10*(1-us)];keeper=row[13+10*(1-us)]
            entries.append(dict(name=g["seats"][1-us]["name"],match=g["match_id"],t=t,kx=kx,ky=ky,y=y,back=back-y,enemy=enemy-y,
                                keeper=keeper-y,result=e["goal"],span=e["end"]-e["t"],us=us))
    return entries
if __name__=="__main__":
    z=collect("runs/v6/scout",json.loads((ROOT/"runs/v6/scout/ranked.json").read_text(encoding="utf8")))
    old=collect("runs/v5/scout",json.loads((ROOT/"runs/v5/scout/ranked.json").read_text(encoding="utf8")))
    (ROOT/"runs/v6/open/shapes.json").write_text(json.dumps(z,ensure_ascii=False),encoding="utf8")
    for data in (z,old):
        K=defaultdict(Counter)
        for e in data:
            sx,sy=e['kx'],e['ky']
            k="slow" if sx*sx+sy*sy<400*400 else ("shot" if sx>540 else "long")
            s=1 if sy>=0 else -1
            K[k,s*e['enemy']>0,s*e['keeper']>0][e['result']]+=1
        print(len(data),sorted(K.items(),key=lambda a:str(a[0])))
    for r in z:
        if r['name'] in ('弱陪练','低调的黑客') and r['result']<0:print(r)
