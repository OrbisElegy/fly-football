"""Run or resume one private comparison using the official test-game API."""
import argparse
import gzip
import hashlib
import json
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "kit"))
import rank_cli


def save(path, value):
    temp = path.with_suffix(".tmp")
    temp.write_text(json.dumps(value, ensure_ascii=False), encoding="utf8")
    temp.replace(path)


def queue(body,wait_quota):
    if not wait_quota:
        return rank_cli.request("POST", "/api/rank/test-games?wait=1", body)
    data=json.dumps(body,ensure_ascii=False).encode()
    req=urllib.request.Request(rank_cli.BASE+"/api/rank/test-games?wait=1",data=data,
            headers={"Content-Type":"application/json","User-Agent":"meow-rank-cli/2",
                     "Authorization":"Bearer "+rank_cli.TOKEN},method="POST")
    while True:
        try:
            with urllib.request.urlopen(req,timeout=60) as response:
                return json.load(response)
        except urllib.error.HTTPError as err:
            if err.code!=429:raise
            decoded=json.loads(err.read())
            delay=int(err.headers.get("Retry-After") or decoded.get("retry_after") or 60)
            print("Private trial quota refresh in",delay,"seconds",flush=True)
            deadline=time.monotonic()+max(1,delay)
            while time.monotonic()<deadline:
                time.sleep(min(30,max(0,deadline-time.monotonic())))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("source", type=Path)
    parser.add_argument("seed", type=int)
    parser.add_argument("side", type=int, choices=[0, 1])
    parser.add_argument("opponent", nargs="?", default="b_065ba3f17bb3")
    parser.add_argument("--wait-quota",action="store_true")
    args = parser.parse_args()
    src = args.source.read_text(encoding="utf8")
    digest = hashlib.sha256(src.encode()).hexdigest()[:12]
    base = ROOT / "runs/v4" / f"{args.opponent}-{digest}-{args.seed}-{args.side}"
    path = base.with_suffix(".json")
    if path.exists():
        res = json.loads(path.read_text(encoding="utf8"))
    else:
        body = dict(game_id="soccer_2v2", lang="cpp17", source=src,
                    opponent_bot_id=args.opponent, swap_seats=bool(args.side), seed=args.seed)
        res = queue(body,args.wait_quota)
        save(path, res)
    while res["status"] in ("queued", "running", "compiling"):
        res = rank_cli.request("GET", f"/api/rank/test-games/{res['test_game_id']}?wait=25")
        save(path, res)
    print(res["test_game_id"], res["status"], res.get("result", {}).get("score"), base.name, flush=True)
    if res.get("result", {}).get("ok") and not base.with_suffix(".txt").exists():
        url = res.get("replay_url") or f"/api/rank/test-games/{res['test_game_id']}/replay"
        data = rank_cli.request("GET", url, raw=True)
        if data.startswith(b"\x1f\x8b"):
            data = gzip.decompress(data)
        base.with_suffix(".txt").write_bytes(data)


if __name__ == "__main__":
    main()
