"""Freeze official ranked fixtures, weakest opponents and timing evidence for V4."""
import datetime
import gzip
import json
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/"kit"))
import rank_cli as api

DEST=ROOT/"runs/v5/scout"
BOT="b_9c496a24e61c"
V4="v_0c335a398f25"

def save(path,data):
    path.write_text(json.dumps(data,ensure_ascii=False,indent=1),encoding="utf8")

def read(path):
    return json.loads(path.read_text(encoding="utf8"))

def score(row):
    return (row["wins"]+.5*row["draws"])/row["games"]

def main():
    for d in ("replays","logs"):
        (DEST/d).mkdir(parents=True,exist_ok=True)
    profile=api.request("GET",f"/api/rank/bots/{BOT}",auth=False)
    assert profile["active_version_id"]==V4
    profile.pop("source",None)
    profile["observed_at"]=datetime.datetime.now().astimezone().isoformat(timespec="seconds")
    save(DEST/"profile.json",profile)
    rows=sorted((r for r in profile["current_version_head_to_head"] if not r["opp_is_official"]),
                key=lambda r:(score(r),-r["games"],r["opp_name"]))
    targets={r["opp_bot_id"]:r for r in rows if r["wins"]==0 or (r["games"]>=4 and score(r)<=.25)}
    matches={}
    page=1
    while True:
        batch=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={BOT}&page_size=100&page={page}",auth=False)
        for m in batch["matches"]:
            us=next((s for s in m["seats"] if s["bot_id"]==BOT and s["version_id"]==V4),None)
            if not us or m["match_kind"]!="ranked":continue
            matches[m["match_id"]]=m
        if not batch["has_more"] or all(all(s["version_id"]!=V4 for s in m["seats"]) for m in batch["matches"]):break
        page+=1
    save(DEST/"ranked.json",list(matches.values()))
    index=[];timing=[]
    for m in matches.values():
        us=next(s for s in m["seats"] if s["bot_id"]==BOT)
        opp=m["seats"][1-us["seat"]]
        entry=dict(id=m["match_id"],pair=m["pair_id"],seed=m["seed"],seat=us["seat"],name=opp["name"],
                   bot_id=opp["bot_id"],opp_version=opp["version_id"],published=m["created_at"],
                   score=m["score"],gf=us["goals"],ga=opp["goals"],path=f"runs/v5/scout/replays/{m['match_id']}.txt")
        timing.append(dict(**entry,peak=us["max_step_ms"],faults=us["faults_count"],players=us["players"]))
        if opp["bot_id"] in targets and opp["version_id"]==targets[opp["bot_id"]]["opp_version_id"]:
            index.append(entry)
    save(DEST/"index.json",index);save(DEST/"timing.json",timing)
    risky=sorted(timing,key=lambda r:(r["faults"],r["peak"]),reverse=True)
    samples={r["id"]:r for r in index}
    for row in risky[:6]:samples[row["id"]]=row
    def fetch(row):
        f=ROOT/row["path"]
        if f.exists():return
        raw=api.request("GET",f"{api.REPLAY_BASE}/api/rank/replays/{row['id']}.txt.gz",raw=True,auth=False)
        f.write_bytes(gzip.decompress(raw) if raw.startswith(b"\x1f\x8b") else raw)
    candidates=sorted(samples.values(),key=lambda r:(r["bot_id"]!="b_4629e826dce4",r["name"]))
    with ThreadPoolExecutor(3) as pool:list(pool.map(fetch,candidates))
    for r in risky[:6]:
        path=DEST/"logs"/(r["id"]+".json")
        if not path.exists():save(path,api.request("GET",f"/api/rank/matches/{r['id']}/logs"))
    print(profile["observed_at"],"rank",profile["rank"],"games",len(matches),"opponent fixtures",len(index),"replays",len(samples))
    print("timing peak",max(r["peak"] for r in risky),"fault count",sum(r["faults"] for r in risky))

if __name__=="__main__":main()
