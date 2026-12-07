"""Private trials matched to ranked V4 fixtures by seed, seat and rival version."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"v4"))
from trial import queue, rank_cli, save


def trial(source,digest,row,dest):
    prefix=dest/f"{row['bot_id']}-{digest[:12]}-{row['seed']}-{row['seat']}"
    path=prefix.with_suffix(".json")
    if path.exists():
        response=json.loads(path.read_text(encoding="utf8"))
    else:
        response=queue(dict(game_id="soccer_2v2",lang="cpp17",source=source,seed=row["seed"],
                           opponent_bot_id=row["bot_id"],swap_seats=bool(row["seat"])),True)
        save(path,response)
    while response["status"] in ("queued","compiling","running"):
        response=rank_cli.request("GET",f"/api/rank/test-games/{response['test_game_id']}?wait=25")
        save(path,response)
    if not response.get("result",{}).get("ok"):
        raise RuntimeError(f"{path}: {response['status']}")
    if not prefix.with_suffix(".txt").exists():
        data=rank_cli.request("GET",response["replay_url"],raw=True)
        prefix.with_suffix(".txt").write_bytes(gzip.decompress(data) if data.startswith(b"\x1f\x8b") else data)
    score=response["result"]["score"]
    side=row["seat"]
    assert int(response["seed"])==row["seed"] and int(response["logs"]["seat"])==side
    assert response["result"]["first_kick"]==row["first_kick"] and response["result"]["steps"]==1200
    assert response["opponent_bot_id"]==row["bot_id"]
    meta=response["result"]["seats"][side]
    match=dict(opponent=row["name"],opponent_id=row["bot_id"],seed=row["seed"],side=side,ranked_id=row["id"],
               trial_id=response["test_game_id"],same_version=response["opponent_version_id"]==row["opp_version"],
               trial_opponent_version=response["opponent_version_id"],v4_opponent_version=row["opp_version"],
               v4=[row["gf"],row["ga"]],v5=[score[side],score[1-side]],peak=meta["max_step_ms"],
               faults=sum(len(p["faults"]) for p in response["logs"]["players"]),file=path.name)
    print(json.dumps(match,ensure_ascii=False),flush=True)
    return match


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("entry",type=Path)
    p.add_argument("seeds",nargs="+",type=int)
    p.add_argument("--fixtures",type=Path,action="append",default=[],
                   help="Additional official ranked fixture arrays")
    args=p.parse_args()
    raw=args.entry.read_bytes()
    digest=hashlib.sha256(raw).hexdigest()
    dest=ROOT/"runs/v5/trials"/digest[:12]
    dest.mkdir(parents=True,exist_ok=True)
    archive=dest/"player.cpp"
    if not archive.exists():archive.write_bytes(raw)
    assert archive.read_bytes()==raw
    fixtures=[ROOT/"runs/v5/scout/ranked.json",*args.fixtures]
    ranked={g["match_id"]:g for path in fixtures for g in json.loads(path.read_text(encoding="utf8"))}
    rows=[]
    for game in ranked.values():
        for seat in game["seats"]:
            if seat["version_id"]!="v_0c335a398f25":continue
            side=seat["seat"]
            opp=game["seats"][1-side]
            rows.append(dict(id=game["match_id"],seed=game["seed"],seat=side,first_kick=game["first_kick"],name=opp["name"],bot_id=opp["bot_id"],
                             opp_version=opp["version_id"],gf=game["score"][side],ga=game["score"][1-side]))
    matches=[]
    for seed in args.seeds:
        pair=sorted((r for r in rows if r["seed"]==seed),key=lambda r:r["seat"])
        assert [r["seat"] for r in pair]==[0,1],seed
        finished=[]
        for row in pair:
            finished.append(trial(raw.decode("utf8"),digest,row,dest))
        save(dest/f"pairs-{seed}.json",finished)
        matches.extend(finished)
    save(dest/("pairs-"+"-".join(map(str,args.seeds))+".json"),matches)
