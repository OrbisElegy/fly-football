"""Summarize match points with bootstrap resampling of whole swapped-seed pairs."""
from pathlib import Path
import argparse
import collections
import json
import numpy as np

ap=argparse.ArgumentParser()
ap.add_argument("files",type=Path,nargs="+")
ap.add_argument("--output",type=Path)
args=ap.parse_args()
def tally(games):
    goals=np.array([(r["gf"],r["ga"]) for r in games]);d=goals[:,0]-goals[:,1]
    return dict(w=int((d>0).sum()),d=int((d==0).sum()),l=int((d<0).sum()),
                gf=int(goals[:,0].sum()),ga=int(goals[:,1].sum()))
def describe(games):
    seeds=collections.defaultdict(dict)
    for g in games:
        if g["side"] in seeds[g["seed"]]:raise ValueError("Duplicate seed and side")
        seeds[g["seed"]][g["side"]]=g
    if any(set(pair)!={"A","B"} for pair in seeds.values()):raise ValueError("Unpaired results")
    pts=lambda g:1. if g["gf"]>g["ga"] else 0. if g["gf"]<g["ga"] else .5
    pairs=np.asarray([sum(pts(g) for g in v.values()) for v in seeds.values()])
    draws=np.random.default_rng(61837).choice(pairs,(30000,len(pairs)),replace=True).mean(1)/2
    plays=[p for g in games for p in g["players"]];enemies=[p for g in games for p in g["opponents"]]
    return dict(games=len(games),seeds=len(seeds),total=tally(games),
                own_kickoff=tally([r for r in games if r["side"]=="A"]),
                opposing_kickoff=tally([r for r in games if r["side"]=="B"]),
                paired=dict(w=int((pairs>1).sum()),d=int((pairs==1).sum()),l=int((pairs<1).sum())),
                match_point_rate=float(pairs.mean()/2),
                point_rate_bootstrap95=[float(x) for x in np.quantile(draws,[.025,.975])],
                max_step_cpu_ms=max(p["max_step_ms"] for p in plays),
                faults=sum(len(p["faults"]) for p in plays),opponent_faults=sum(len(p["faults"]) for p in enemies),
                retired_players=sum(bool(p["retired"]) for p in plays+enemies))
reports={};all_games=[];hashes=set()
for file in args.files:
    raw=json.loads(file.read_text(encoding="utf8"));rows=raw["games"]
    hashes.add((raw["candidate_sha256"],raw["opponent_sha256"]))
    reports[file.stem]=describe(rows);all_games.extend(rows)
if len(hashes)!=1:raise ValueError("Source hashes changed between cohorts")
reports["combined"]=describe(all_games)
reports["candidate_sha256"],reports["opponent_sha256"]=hashes.pop()
text=json.dumps(reports,indent=2)
if args.output:args.output.write_text(text+"\n",encoding="utf8")
print(text)
