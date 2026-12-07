"""Collect the current-version head-to-head replays using anonymous public GETs."""
import collections
from concurrent.futures import ThreadPoolExecutor
import gzip
import json
import math
from pathlib import Path
import statistics
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"kit"))
import rank_cli as api

OUT=ROOT/"runs/v4/league-scout"
TARGET={"b_51294b768dd5":"yfc7878","b_95e61454960e":"Lite0812","b_33c6296f5415":"DSN90"}

def fixtures():
    rows=json.loads((OUT/"index.json").read_text(encoding="utf8"))
    for p in sorted((ROOT/"runs/v4").glob("b_065ba3f17bb3-eeef1847d38c-*.txt")):
        opponent=next(int(l.split()[1])//2 for l in p.read_text(encoding="utf8").splitlines()
                      if l.startswith("PLAYER ") and l.endswith(" PRTS"))
        seed=int(p.stem.split("-")[-2])
        rows.append(dict(id=p.stem,name="PRTS",seat=1-opponent,seed=seed,pair=f"PRTS-{seed}",path=str(p)))
    return rows

def collect():
    profile=json.loads((ROOT/"runs/v4/profile.json").read_text(encoding="utf8"))
    fly,version=profile["bot_id"],profile["active_version_id"]
    opp_versions={r["opp_bot_id"]:r["opp_version_id"] for r in profile["current_version_head_to_head"]}
    OUT.mkdir(exist_ok=True)
    index={}
    page=1
    while True:
        file=OUT/f"page{page}.json"
        if not file.exists():
            data=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={fly}&page={page}&page_size=100",auth=False)
            file.write_text(json.dumps(data,ensure_ascii=False),encoding="utf8")
        data=json.loads(file.read_text(encoding="utf8"))
        for row in data["matches"]:
            if row["match_kind"]!="ranked":continue
            us=next((s for s in row["seats"] if s["bot_id"]==fly and s["version_id"]==version),None)
            if us is None:continue
            seat=us["seat"];s=row["seats"][1-seat]
            if s["bot_id"] in TARGET and s["version_id"]==opp_versions[s["bot_id"]]:
                index[row["match_id"]]={"id":row["match_id"],"name":TARGET[s["bot_id"]],
                                        "seat":seat,"seed":row["seed"],"score":row["score"],"pair":row["pair_id"]}
        if not data["has_more"]:break
        page+=1
    def fetch(item):
        path=OUT/(item["id"]+".txt")
        if not path.exists():
            raw=api.request("GET",f"{api.REPLAY_BASE}/api/rank/replays/{item['id']}.txt.gz",raw=True,auth=False)
            path.write_bytes(gzip.decompress(raw) if raw.startswith(b"\x1f\x8b") else raw)
    with ThreadPoolExecutor(2) as pool:list(pool.map(fetch,index.values()))
    (OUT/"index.json").write_text(json.dumps(list(index.values()),indent=2),encoding="utf8")
    return index.values()

def parse(item):
    us=item["seat"];opp=1-us
    rows={};kicks=[];goals=[];starts=[];ko=owner=0;pin=0;pin_total=0;longest=0
    for line in (OUT/(item["id"]+".txt")).read_text(encoding="utf8").splitlines():
        r=line.split()
        if r[0]=="S":
            t,sa,sb,x,y,vx,vy,*pos=map(int,r[1:]);rows[t]=(x,y,vx,vy,pos)
            near=max(math.hypot(pos[i]-x,pos[i+1]-y) for i in (10*opp,10*opp+5))
            depth=min(y,8000-y);xx=12000-x if opp else x
            gap=min(depth-150,(11000-xx+depth)/math.sqrt(2)-150,11850-xx)
            good=near<=650 and gap<=240 and math.hypot(vx,vy)<=150
            pin=pin+1 if good else 0;pin_total+=good;longest=max(longest,pin)
        if r[0]!="EV":continue
        t=int(r[1])
        if r[2]=="kickoff":
            ko=t;owner=int(r[3]);kicks=[];starts.append((ko,owner))
        if r[2]=="kick":kicks.append(tuple(map(int,[r[1],*r[3:6]])))
        if r[2]=="goal":
            score=int(r[3]);x,y,vx,vy,pos=rows[t]
            flip=-1 if opp else 1
            near=min(math.hypot(pos[i]-x,pos[i+1]-y) for i in (10*us,10*us+5))
            goals.append(dict(us=score==us,our_ko=owner==us,age=t-ko,ko=ko,t=t,near=round(near),
                              x=x if opp==0 else 12000-x,y=y,vx=vx*flip,vy=vy,
                              kicks=[(tt-ko,i//2==us,i%2,kx*flip,ky) for tt,i,kx,ky in kicks]))
    return dict(**item,goals=goals,pin=pin_total,longest=longest,ko=len(starts))

if __name__=="__main__":
    results=[parse(item) for item in collect()]
    (OUT/"features.json").write_text(json.dumps(results),encoding="utf8")
    for name in TARGET.values():
        games=[r for r in results if r["name"]==name]
        goals=[g for r in games for g in r["goals"]]
        print(name,len(games),"pins",[(r["pin"],r["longest"]) for r in games])
        for our_goal in [False,True]:
            for our_ko in [False,True]:
                sub=[g for g in goals if g["us"]==our_goal and g["our_ko"]==our_ko]
                print(our_goal,our_ko,len(sub),"median age",statistics.median(g["age"] for g in sub) if sub else "-", 
                      "within 10/25/40",[sum(g["age"]<=v for g in sub) for v in (10,25,40)])
