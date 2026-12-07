"""Collect public examples and counterexamples of prolonged two-player carries."""
import concurrent.futures
import gzip
import json
import sys
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"kit"))
import rank_cli as api


def collect():
    folder=ROOT/"runs/v4/reference"
    folder.mkdir(exist_ok=True)
    matches=api.request("GET","/api/rank/matches?game=soccer_2v2&bot_id=b_065ba3f17bb3&page=1&page_size=100",auth=False)["matches"]
    rows=[m for m in matches if m.get("score") and any(p["name"]=="PRTS" for p in m["seats"])]
    (folder/"index.json").write_text(json.dumps(rows,ensure_ascii=False),encoding="utf8")
    def fetch(m):
        tag=m["match_id"]
        out=folder/(tag+".txt")
        if not out.exists():
            raw=api.request("GET",f"{api.REPLAY_BASE}/api/rank/replays/{tag}.txt.gz",raw=True,auth=False)
            out.write_bytes(gzip.decompress(raw) if raw.startswith(b"\x1f\x8b") else raw)
        return tag
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        print("public replays",len(list(pool.map(fetch,rows[:48]))))


if __name__=="__main__":
    collect()
