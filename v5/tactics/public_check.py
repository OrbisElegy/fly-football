"""Replay extra current-version matches of the targeted team on unopened seeds."""
from concurrent.futures import ThreadPoolExecutor
import gzip
import json
from pathlib import Path
import subprocess
import sys

here=Path(__file__).resolve().parent; root=here.parents[1]
out=root/"runs/v5/tactics"
folder=out/"public";folder.mkdir(exist_ok=True)
sys.path.insert(0,str(root/"kit"))
import rank_cli as api
team="b_4629e826dce4"
d=api.request("GET",f"/api/rank/matches?game=soccer_2v2&bot_id={team}&page_size=100",auth=False)
source=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
old={m["seed"] for m in source}
version=next(m["opp_version"] for m in source if m["bot_id"]==team)
cases=[]
for game in d["matches"]:
    side=next((i for i,s in enumerate(game["seats"]) if s["bot_id"]==team and s["version_id"]==version),None)
    if side is None or game["seed"] in old:continue
    old.add(game["seed"])
    cases.append((game["match_id"],game["seed"],side))
    if len(cases)==12:break
def fetch(item):
    match,seed,seat=item
    dst=folder/(match+".txt")
    if not dst.exists():
        b=api.request("GET",f"{api.REPLAY_BASE}/api/rank/replays/{match}.txt.gz",raw=True,auth=False)
        dst.write_bytes(gzip.decompress(b) if b.startswith(b"\x1f\x8b") else b)
    return f"{team} {dst.relative_to(root).as_posix()} {seed} {1-seat}"
with ThreadPoolExecutor(2) as pool:rows=list(pool.map(fetch,cases))
(out/"public.list").write_text("\n".join(rows)+"\n")
for policy in ("off","on"):
    with (out/("public-"+policy+".txt")).open("w") as stream:
        subprocess.run([out/"verify.exe",out/"public.list",out/(policy+".cfg")],cwd=root,stdout=stream,stderr=subprocess.DEVNULL,check=True)
