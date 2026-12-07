"""Attach newly available games of the weakest ranks to a later, immutable snapshot."""
from pathlib import Path
import gzip
from collect import ROOT,DEST,read,save,api,BOT,V4,score

d=sorted((DEST/"snapshots").iterdir())[-1]
profile=read(d/"profile.json")
old={x["id"] for x in read(DEST/"index.json")}
targets={r["opp_bot_id"]:r for r in profile["current_version_head_to_head"] if not r["opp_is_official"] and r["games"]>=4 and score(r)<=.25}
found=[]
for page in (1,2):
    a=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={BOT}&page={page}&page_size=100",auth=False)
    for m in a["matches"]:
        us=next((s for s in m["seats"] if s["bot_id"]==BOT and s["version_id"]==V4),None)
        if not us or m["match_kind"]!="ranked" or m["match_id"] in old:continue
        o=m["seats"][1-us["seat"]];target=targets.get(o["bot_id"])
        if not target or target["opp_version_id"]!=o["version_id"]:continue
        path=DEST/"replays"/(m["match_id"]+".txt")
        if not path.exists():
            b=api.request("GET",m["replay_url"],raw=True,auth=False)
            path.write_bytes(gzip.decompress(b) if b.startswith(b"\x1f\x8b") else b)
        old.add(m["match_id"])
        found.append(dict(id=m["match_id"],pair=m["pair_id"],seed=m["seed"],name=o["name"],seat=us["seat"],
                          gf=us["goals"],ga=o["goals"],path=path.relative_to(ROOT).as_posix(),bot_id=o["bot_id"],opp_version=o["version_id"]))
save(d/"new-games.json",found)
from review import episodes
save(d/"new-episodes.json",[episodes(m) for m in found])
print([(m["name"],m["id"],m["seed"],m["seat"],m["gf"],m["ga"]) for m in found])
