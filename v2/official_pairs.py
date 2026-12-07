"""Evaluate a frozen single-file candidate with the unmodified kit referee."""
import argparse
import concurrent.futures
import hashlib
import json
from pathlib import Path
import sys

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"kit"))
import play

ap=argparse.ArgumentParser()
ap.add_argument("source",type=Path)
ap.add_argument("output",type=Path)
ap.add_argument("first",type=int)
ap.add_argument("count",type=int)
ap.add_argument("--workers",type=int,default=4)
ap.add_argument("--opponent",default="astra")
ap.add_argument("--replay-prefix",type=Path)
args=ap.parse_args()
cfg=play.load_config()
candidate=play.resolve_bot(str(args.source.resolve()),cfg)
if args.opponent in ("baseline","midfield","sparring"):
    rival=play.resolve_bot(args.opponent,cfg);rival_path=rival[1]
else:
    rival_path=(root/"meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp") if args.opponent=="astra" else Path(args.opponent).resolve()
    rival=play.resolve_bot(str(rival_path),cfg)
arena=play.require_arena()
def game(job):
    seed,side=job
    a,b=(candidate,rival) if side==0 else (rival,candidate)
    replay=(args.replay_prefix.parent/f"{args.replay_prefix.name}-{seed}-{'AB'[side]}.txt") if args.replay_prefix else None
    m=play.run_match(arena,a,b,seed=seed,replay=replay)
    if m["steps"]!=1200 or m["end_reason"]!="time_up":
        raise ValueError((seed,side,m["end_reason"]))
    def fields(seat):
        return [{k:p[k] for k in ("retired","timeouts","invalid","faults","max_step_ms","p99_step_ms","total_cpu_ms")} for p in m["seats"][seat]["players"]]
    return dict(seed=seed,side="AB"[side],gf=m["score"][side],ga=m["score"][1-side],
                players=fields(side),opponents=fields(1-side),digest=m["digest"])
jobs=[(s,h) for s in range(args.first,args.first+args.count) for h in (0,1)]
with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:rows=list(ex.map(game,jobs))
report=dict(candidate_sha256=hashlib.sha256(args.source.read_bytes()).hexdigest(),
            opponent_sha256=hashlib.sha256(rival_path.read_bytes()).hexdigest(),games=rows)
args.output.write_text(json.dumps(report,indent=2),encoding="utf-8")
for side in ("A","B"):
    scores=[g["gf"]-g["ga"] for g in rows if g["side"]==side]
    print(side,"W/D/L",sum(x>0 for x in scores),sum(x==0 for x in scores),sum(x<0 for x in scores))
print("Max player CPU ms",max(p["max_step_ms"] for g in rows for p in g["players"]),
      "faults",sum(len(p["faults"]) for g in rows for p in g["players"]),
      "opponent faults",sum(len(p["faults"]) for g in rows for p in g["opponents"]))
