"""Save a dated public snapshot of V6 and its matches with the scouting opponents."""
from datetime import datetime
from pathlib import Path
import json
import sys
import time

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"kit"))
import rank_cli as api

def timing(version):
    rows={}
    for page in range(1,10):
        batch=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id=b_9c496a24e61c&page={page}&page_size=100",auth=False)
        seen_older=False
        for match in batch["matches"]:
            if match["match_kind"]!="ranked":continue
            us=next((s for s in match["seats"] if s["version_id"]==version),None)
            if us is None:
                seen_older=True
                continue
            other=match["seats"][1-us["seat"]]
            key=match["match_id"]
            rows[key]=dict(match_id=key,seat=us["seat"],seed=match["seed"],opponent=other["name"],
                           opponent_version=other["version_id"],gf=us["goals"],ga=other["goals"],
                           faults=us["faults_count"],peak_ms=us["max_step_ms"])
        if seen_older or not batch["has_more"]:break
    times=[r["peak_ms"] for r in rows.values() if r["peak_ms"] is not None]
    summary=dict(version_id=version,observed_at=datetime.now().astimezone().isoformat(timespec="seconds"),
                 matches=len(rows),timed_matches=len(times),peak_ms=max(times) if times else None,
                 faults=sum(r["faults"] or 0 for r in rows.values()),
                 matches_with_fault_data=sum(r["faults"] is not None for r in rows.values()))
    print(summary,flush=True)
    (ROOT/"runs/v6/ranked-timing.json").write_text(
        json.dumps(dict(**summary,rows=list(rows.values())),ensure_ascii=False,indent=1),encoding="utf8")

def monitor():
    folder=ROOT/"runs/v6"
    version=json.loads((folder/"published.json").read_text(encoding="utf8"))["version_id"]
    targets={"b_065ba3f17bb3","b_262ff161443b","b_0e32b087fb6b","b_4629e826dce4","b_71433a36699b"}
    deadline=time.monotonic()+720
    while True:
        d=api.request("GET","/api/rank/bots/b_9c496a24e61c?game=soccer_2v2",auth=False)
        if d["active_version_id"]!=version:raise RuntimeError("Active version changed")
        d.pop("source",None)
        d["observed_at"]=datetime.now().astimezone().isoformat(timespec="seconds")
        games=d["rating"]["games_played"]
        rivals=[r for r in d["current_version_head_to_head"] if r["opp_bot_id"] in targets]
        print(d["observed_at"],games,d["rank"],d["rating"]["rating"],
              [(r["opp_name"],r["wins"],r["draws"],r["losses"]) for r in rivals],flush=True)
        if games>=128 or time.monotonic()>=deadline:
            (folder/"ranked-followup.json").write_text(json.dumps(d,ensure_ascii=False,indent=1),encoding="utf8")
            return
        time.sleep(45)

if __name__=="__main__":
    if "--timing-only" not in sys.argv:monitor()
    version=json.loads((ROOT/"runs/v6/published.json").read_text(encoding="utf8"))["version_id"]
    timing(version)
