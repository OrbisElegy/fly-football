"""Resumable, source- and opponent-version-tagged official friendlies, both seats."""
import argparse
import gzip
import hashlib
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"v4"))
from trial import queue,rank_cli,save

def run(raw,bot,seed,seat):
    sha=hashlib.sha256(raw).hexdigest()
    folder=ROOT/"runs/v6/trials"/sha[:12]
    folder.mkdir(parents=True,exist_ok=True)
    copy=folder/"player.cpp"
    if not copy.exists():copy.write_bytes(raw)
    assert copy.read_bytes()==raw
    path=folder/f"{bot}-{seed}-{seat}.json"
    if path.exists():record=json.loads(path.read_text(encoding="utf8"))
    else:
        record=queue(dict(game_id="soccer_2v2",lang="cpp17",source=raw.decode("utf8"),
                          opponent_bot_id=bot,seed=seed,swap_seats=bool(seat)),True)
        save(path,record)
    while record["status"] in ("queued","running","compiling"):
        record=rank_cli.request("GET",f"/api/rank/test-games/{record['test_game_id']}?wait=25")
        save(path,record)
    game=record["result"]
    assert game["ok"] and game["steps"]==1200 and record["logs"]["seat"]==seat and record["seed"]==seed
    replay=path.with_suffix(".txt")
    if not replay.exists():
        data=rank_cli.request("GET",record["replay_url"],raw=True)
        replay.write_bytes(gzip.decompress(data) if data.startswith(b"\x1f\x8b") else data)
    print(sha[:12],bot,record["opponent_version_id"],seed,seat,game["score"][seat],game["score"][1-seat],
          game["seats"][seat]["max_step_ms"],sum(len(p["faults"]) for p in record["logs"]["players"]),flush=True)

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("source",type=Path)
    p.add_argument("rival")
    p.add_argument("seeds",nargs="+",type=int)
    a=p.parse_args()
    raw=a.source.read_bytes()
    for seed in a.seeds:
        for seat in (0,1):run(raw,a.rival,seed,seat)
