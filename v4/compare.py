"""Compare the frozen upload with seat-normalized private or ranked controls."""
import hashlib
import json
import argparse
from pathlib import Path
from radio_sparring_verify import summarize

root=Path(__file__).resolve().parents[1]
folder=root/"runs/v4"


def load(path):return json.loads(path.read_text(encoding="utf8"))


def selection(source):
    return hashlib.sha256(source.read_bytes()).hexdigest()[:12]


def private(version):
    found={}
    for path in folder.glob(f"b_*-{version}-*.json"):
        v=load(path)
        if v.get("status")!="done" or not v.get("result",{}).get("ok"):continue
        side=int(v["swap_seats"]);r=v["result"];score=r["score"]
        found[v["opponent_bot_id"],v["seed"],side]=dict(gf=score[side],ga=score[1-side],
            version=v.get("opponent_version_id"),id=v["test_game_id"],origin="private",
            trace=path.with_suffix(".txt").name,errors=sum(len(p["faults"]) for p in v["logs"]["players"]),
            stderr_bytes=[len(p["stderr"].encode()) for p in v["logs"]["players"]])
    return found


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--source",type=Path,default=root/"player-v4.cpp")
    parser.add_argument("--output",type=Path,default=folder/"comparison.json")
    args=parser.parse_args()
    ids={"DSN90":"b_33c6296f5415","Lite0812":"b_95e61454960e","yfc7878":"b_51294b768dd5","PRTS":"b_065ba3f17bb3"}
    old=private(selection(root/"player-v3.cpp"));new=private(selection(args.source))
    # Check the two actual versions in the ranked fixture before comparing.
    records={}
    for page in (folder/"league-scout").glob("page*.json"):
        data=load(page);records.update({m["match_id"]:m for m in data.get("matches",[])})
    for row in load(folder/"league-scout/index.json"):
        m=records[row["id"]];side=row["seat"];score=m["score"]
        assert m["seats"][side]["version_id"]=="v_5b4f433f37da"
        opp=m["seats"][1-side];key=ids[row["name"]],row["seed"],side
        old.setdefault(key,dict(gf=score[side],ga=score[1-side],id=row["id"],version=opp["version_id"],origin="ranked"))
    result=[]
    for key,v in new.items():
        opp,seed,side=key
        if key not in old:continue
        o=old[key];equal=o["version"]==v["version"]
        if opp==ids["PRTS"]:
            for game in [o,v]:
                replay=folder/game["trace"]
                if replay.exists():
                    pins=summarize(replay,1-side)
                    spans=pins["longest"]
                    game["opponent_pin_frames"]=pins["pin_frames"]
                    game["longest_opponent_pin"]=spans[0][1][0]-spans[0][0][0]+1 if spans else 0
                    game["opponent_goal_ticks"]=pins["goals"]
        result.append(dict(opponent=next(n for n,i in ids.items() if i==opp),seed=seed,seat=side,
                           same_opponent_version=equal,v3=o,v4=v))
    args.output.write_text(json.dumps(result,ensure_ascii=False,indent=1),encoding="utf8")
    for r in sorted(result,key=lambda x:(x["opponent"],x["seed"],x["seat"])):
        print(r["opponent"],r["seed"],r["seat"],"v3",r["v3"]["gf"],r["v3"]["ga"],
              "v4",r["v4"]["gf"],r["v4"]["ga"],"matched",r["same_opponent_version"])
