"""Classify every actual opponent kickoff for one ranked pairing."""
from collections import Counter
import gzip
import json
from pathlib import Path
import sys
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/"kit"))
import rank_cli

ours="b_9c496a24e61c";their="b_4c559e88ca13"
versions=("v_0c335a398f25","v_2a11a9beecfc")
out=root/"runs/v5/perf/opponent-review"
out.mkdir(exist_ok=True,parents=True)
fixtures=[]
matches=[]
for page in range(1,8):
    rows=rank_cli.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={ours}&page_size=100&page={page}",auth=False)
    for m in rows["matches"]:
        if m["match_kind"]!="ranked":continue
        pair={s["bot_id"]:s for s in m["seats"]}
        if ours not in pair or their not in pair or tuple(pair[i]["version_id"] for i in (ours,their))!=versions:continue
        if int(m["created_at"])>1796647464:continue
        matches.append(m)
        seat=pair[ours]["seat"];mid=m["match_id"]
        location=root/"runs/v5/scout/replays"/(mid+".txt")
        if not location.is_file():
            location=out/(mid+".txt")
            if not location.is_file():
                data=rank_cli.request("GET",f"{rank_cli.REPLAY_BASE}/api/rank/replays/{mid}.txt.gz",raw=True,auth=False)
                location.write_bytes(gzip.decompress(data) if data[:2]==b"\x1f\x8b" else data)
        fixtures.append(dict(id=mid,seed=m["seed"],seat=seat,path=str(location.relative_to(root)),score=m["score"]))
    if not rows["has_more"] or all(s["version_id"]!=versions[0] for m in rows["matches"] for s in m["seats"]):break
episodes=[]
for m in fixtures:
    lines=(root/m["path"]).read_text(encoding="utf8").splitlines();seat=m["seat"];orient=1-2*seat
    states={};entry=None
    for line in lines:
        f=line.split()
        if f[0]=="S":states[int(f[1])]=list(map(int,f[2:]))
        if f[0]!="EV":continue
        t=int(f[1])
        if f[2]=="kickoff":
            entry=dict(game=m['id'],start=t,owner=int(f[3]),seat=seat,kicks=[],goal=None,age=None)
            episodes.append(entry)
        if f[2]=="kick":
            who,kx,ky=map(int,f[3:6]);s=states[t]
            entry["kicks"].append([t-entry["start"],who//2==seat,who%2,orient*kx,ky,s[2] if seat==0 else 12000-s[2],s[3]])
        if f[2]=="goal":
            entry["goal"]=int(f[3]);entry["age"]=t-entry["start"]
    for e in [x for x in episodes if x["game"]==m["id"] and x["owner"]!=seat]:
        start=e["start"];hits=set()
        for age in range(1,min(13,1200-start)):
            s=states[start+age];prev=states[start+age-1];vx=s[4]*orient;vy=s[5]
            if s[6+10*(1-seat)+4]!=5:continue
            if age==1 and -45<=vx<=65 and 115<=abs(vy)<=235:hits.add("flank")
            if 2<=age<=11 and 350<=vx<=420 and abs(vy)<185 and abs(s[2]-6000)<1000:hits.add("short")
            if 2<=age<=5 and 140<=vx<=355 and abs(vy)>635 and abs(s[2]-6000)<500:hits.add("delayed")
        e["detected"]=sorted(hits)
        e["first_state"]=states[start]
        if e["kicks"]:
            a=e["kicks"][0][0]
            e["after_first"]=states[min(start+a+1,1200)][2:6]
(out/"index.json").write_text(json.dumps(fixtures,indent=1),encoding="utf8")
(root/"runs/v5/scout/hacker-ranked.json").write_text(json.dumps([m for m in matches if m["seed"]==1580016763],ensure_ascii=False,indent=1),encoding="utf8")
(out/"episodes.json").write_text(json.dumps(episodes),encoding="utf8")
for m in fixtures:print(m["seed"],m["seat"],m["score"],m["path"])
for mine in [True,False]:
    eset=[e for e in episodes if (e["owner"]==e["seat"])==mine]
    print("our kickoff",mine,len(eset),"our goals",sum(e["goal"]==e["seat"] for e in eset),"their goals",sum(e["goal"]==1-e["seat"] for e in eset))
    if not mine:
        print("triggers",Counter(tuple(e["detected"]) for e in eset))
        print("firsts",Counter((x[0],x[3],abs(x[4])) for e in eset if e["kicks"] for x in e["kicks"][:1]).most_common(20))
        print("chains",Counter(tuple(x[2] for x in e["kicks"][:4]) for e in eset if e["kicks"]).most_common(6))
