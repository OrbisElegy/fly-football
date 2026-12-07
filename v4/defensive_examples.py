"""Find real examples of teams winning the ball after a PRTS kickoff."""
from concurrent.futures import ThreadPoolExecutor
import gzip
import json
from pathlib import Path
import sys

from collect import ROOT, api

folder=ROOT/"runs/v4/reference"
out=ROOT/"runs/v4/defenders"


def review(row):
    name=row["match_id"]+".txt"
    path=folder/name
    if not path.is_file():
        path=out/name
        if not path.is_file():
            b=api.request("GET",f"{api.REPLAY_BASE}/api/rank/replays/{name}.gz",auth=False,raw=True)
            path.write_bytes(gzip.decompress(b) if b.startswith(b"\x1f\x8b") else b)
    seat=next(p["seat"] for p in row["seats"] if p["name"]=="PRTS")
    episodes=[];current=None;states={}
    for line in path.read_text(encoding="utf8").splitlines():
        a=line.split()
        if a[0]=="S":
            t,sa,sb,bx,by,bvx,bvy,*players=map(int,a[1:])
            states[t]=[bx,by,bvx,bvy,*players]
        if a[0]!="EV":continue
        tick=int(a[1])
        if a[2]=="kickoff":
            current=None
            if int(a[3])==seat:
                current=dict(match=row["match_id"],seed=row["seed"],opponent=row["seats"][1-seat]["name"],
                             path=str(path.relative_to(ROOT)),prts_seat=seat,start=tick,kicks=[])
                episodes.append(current)
        if current is None:continue
        if a[2]=="goal":
            current["prts_scored"]=int(a[3])==seat
        if a[2]=="kick" and tick-current["start"]<110:
            pid,kx,ky=map(int,a[3:6])
            current["kicks"].append([tick-current["start"],pid//2==seat,pid%2,kx*(1-2*seat),ky,*states[tick][:2]])
    return episodes


if __name__=="__main__":
    out.mkdir(exist_ok=True)
    rows=json.loads((folder/"index.json").read_text(encoding="utf8"))
    if "--offline" in sys.argv:
        rows=[r for r in rows if any((f/(r["match_id"]+".txt")).exists() for f in (out,folder))]
    with ThreadPoolExecutor(2) as pool:
        data=[ep for batch in pool.map(review,rows) for ep in batch if ep["kicks"]]
    (out/"examples.json").write_text(json.dumps(data,ensure_ascii=False),encoding="utf8")
    for label in ("slow","bank"):
        selected=[ep for ep in data if ep["kicks"][0][1] and ep["kicks"][0][3]<0 and
                  ((180<abs(ep["kicks"][0][4])<380) if label=="slow" else abs(ep["kicks"][0][4])>670)]
        wins=[ep for ep in selected if ep.get("prts_scored")==False]
        stops=[ep for ep in selected if any(not k[1] and k[0]<38 for k in ep["kicks"])]
        print(label,"episodes",len(selected),"rival first goal",len(wins),"rival contact before 38",len(stops))
        for e in stops[:6]:
            k=next(k for k in e["kicks"] if not k[1])
            print(e["match"],e["start"],e["opponent"],"first rival kick",k)
