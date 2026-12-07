"""Archive the four official V4 versus Sariabell V5 matches observed at 21:15."""
from concurrent.futures import ThreadPoolExecutor
import gzip
from collect import api,BOT,V4,ROOT,DEST,read,save
from review import episodes

profile=read(DEST/"snapshots/20261207-211528/profile.json")
target=next(r for r in profile["current_version_head_to_head"] if r["opp_name"].startswith("Sariabell"))
assert target["opp_version_no"]==5 and target["games"]==4
observed=profile["observed_at"]
def pair(m):
    return m["match_kind"]=="ranked" and {s["version_id"] for s in m["seats"]}=={V4,target["opp_version_id"]}

def fetch(m):
    path=DEST/"replays"/(m["match_id"]+".txt")
    if not path.exists():
        b=api.request("GET",m["replay_url"],raw=True,auth=False)
        path.write_bytes(gzip.decompress(b) if b.startswith(b"\x1f\x8b") else b)
    seat=next(s["seat"] for s in m["seats"] if s["version_id"]==V4)
    return episodes(dict(id=m["match_id"],seat=seat,seed=m["seed"],name=target["opp_name"],
                         gf=m["score"][seat],ga=m["score"][1-seat],path=path.relative_to(ROOT).as_posix()))

if __name__=="__main__":
    from datetime import datetime
    matches={}
    for page in range(1,8):
        q=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={BOT}&page_size=100&page={page}",auth=False)
        for m in q["matches"]:
            if pair(m) and m["created_at"]<=datetime.fromisoformat(observed).timestamp():
                matches[m["match_id"]]=m
        if len(matches)>=4 or not q["has_more"]:break
    assert len(matches)==4,matches.keys()
    fixtures=sorted(matches.values(),key=lambda m:(m["seed"],m["seats"][0]["version_id"]!=V4))
    assert len({m["pair_id"] for m in fixtures})==2
    save(DEST/"saria-v5-ranked.json",fixtures)
    with ThreadPoolExecutor(4) as pool:data=list(pool.map(fetch,fixtures))
    save(DEST/"saria-v5-episodes.json",data)
    for d in data:
        print(d["seed"],d["seat"],d["gf"],d["ga"])
        for e in d["episodes"]:
            if e["owner"]==d["seat"] or e["winner"]!=1-d["seat"]:continue
            print(e["start"],e["age"],[(k[0],k[1:5]) for k in e["kicks"][:3]])
