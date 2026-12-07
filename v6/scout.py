"""Freeze the live V5 ranking, versions, and weakest opponents' match tapes."""
import datetime
import gzip
import json
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"kit"))
import rank_cli as api

BOT="b_9c496a24e61c"
V5="v_ec45f966c4b6"
OUT=ROOT/"runs/v6/scout"

def save(path,value):
    path.write_text(json.dumps(value,ensure_ascii=False,indent=1),encoding="utf8")

def main():
    folder=OUT/"replays"
    folder.mkdir(parents=True,exist_ok=True)
    def cached(name, endpoint):
        path=OUT/name
        if path.exists():return json.loads(path.read_text(encoding="utf8"))
        return api.request("GET",endpoint,auth=False)
    profile=cached("profile.json",f"/api/rank/bots/{BOT}")
    assert profile["active_version_id"]==V5
    profile.pop("source",None)
    profile.setdefault("observed_at",datetime.datetime.now().astimezone().isoformat(timespec="seconds"))
    save(OUT/"profile.json",profile)
    board=cached("board.json","/api/rank/leaderboard?game=soccer_2v2&limit=30")
    save(OUT/"board.json",board)
    h2h=[r for r in profile["current_version_head_to_head"] if not r["opp_is_official"]]
    wanted={r["opp_version_id"] for r in h2h if (r["wins"]+.5*r["draws"])/r["games"]<=.40}
    matched=OUT/"ranked.json"
    matches=json.loads(matched.read_text(encoding="utf8")) if matched.exists() else []
    for page in ([] if matches else range(1,12)):
        data=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={BOT}&page={page}&page_size=100",auth=False)
        active=[r for r in data["matches"] if r["match_kind"]=="ranked" and any(s["version_id"]==V5 for s in r["seats"])]
        matches.extend(active)
        if not active or not data["has_more"]:break
    save(OUT/"ranked.json",matches)
    rows=[]
    for game in matches:
        mine=next(s for s in game["seats"] if s["version_id"]==V5)
        rival=game["seats"][1-mine["seat"]]
        if rival["version_id"] not in wanted and rival["bot_id"]!=board["entries"][0]["bot_id"]:continue
        rows.append(dict(id=game["match_id"],seat=mine["seat"],seed=game["seed"],name=rival["name"],
                         bot_id=rival["bot_id"],opp_version=rival["version_id"],gf=mine["goals"],ga=rival["goals"],
                         first_kick=game["first_kick"],url=game["replay_url"],
                         path=(folder/(game["match_id"]+".txt")).relative_to(ROOT).as_posix()))
    def fetch(row):
        path=ROOT/row["path"]
        if not path.exists():
            data=api.request("GET",row["url"],raw=True,auth=False)
            path.write_bytes(gzip.decompress(data) if data.startswith(b"\x1f\x8b") else data)
    save(OUT/"index.json",rows)
    priority={entry["bot_id"]:i for i,entry in enumerate(board["entries"])}
    for row in sorted(rows,key=lambda r:priority.get(r["bot_id"],999)):
        if not (ROOT/row["path"]).exists():
            for attempt in range(3):
                try:
                    fetch(row)
                    break
                except SystemExit:
                    if attempt==2: raise
                    time.sleep(15)
            time.sleep(2.6)
    print(len(matches),"V5 matches,",len(rows),"targeted tapes",flush=True)

if __name__=="__main__":main()
