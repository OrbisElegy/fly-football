"""Summarize full, paired official games; test each opponent at the seed level."""
import argparse
from collections import defaultdict
import hashlib
import json
import math
import random
from pathlib import Path

p=argparse.ArgumentParser();p.add_argument("source",type=Path);p.add_argument("output",type=Path);p.add_argument("runs",nargs="+",type=Path)
p.add_argument("--ablation",type=Path)
args=p.parse_args();digest=hashlib.sha256(args.source.read_bytes()).hexdigest()
groups=defaultdict(dict);opponents={}
for report in args.runs:
    d=json.loads(report.read_text())
    if d["candidate_sha256"]!=digest:raise ValueError(f"Candidate hash mismatch in {report}")
    for name,h in d["opponent_sha256"].items():
        if opponents.setdefault(name,h)!=h:raise ValueError(f"Opponent changed: {name}")
    for g in d["games"]:
        k=g["seed"],g["side"]
        if k in groups[g["rival"]]:raise ValueError(f"Repeated fixture {g['rival']} {k}")
        groups[g["rival"]][k]=g
def record(gs):
    d=[v["gf"]-v["ga"] for v in gs]
    return [sum(x>0 for x in d),d.count(0),sum(x<0 for x in d)]
summary={};allgames=[]
for name,fixtures in groups.items():
    gs=list(fixtures.values());allgames.extend(gs);seeds=sorted({k[0] for k in fixtures})
    pairs=[];margins=[]
    for s in seeds:
        diff=[fixtures[s,h]["gf"]-fixtures[s,h]["ga"] for h in (0,1)]
        pairs.append(sum((x>0)-(x<0) for x in diff));margins.append(sum(diff))
    wins=sum(x>0 for x in pairs);losses=sum(x<0 for x in pairs)
    n=wins+losses
    prob=sum(math.comb(n,i) for i in range(wins,n+1))*.5**n
    w,d,l=record(gs)
    summary[name]=dict(games=len(gs),seeds=len(seeds),wdl=[w,d,l],
        as_first=record([g for g in gs if not g["side"]]),as_second=record([g for g in gs if g["side"]]),
        gf=sum(g["gf"] for g in gs),ga=sum(g["ga"] for g in gs),
        point_rate=(w+.5*d)/len(gs),paired_wdl=[wins,pairs.count(0),losses],paired_sign_test_p=prob)
ordered=sorted(summary,key=lambda name:summary[name]["paired_sign_test_p"])
bound=0
for i,name in enumerate(ordered):
    bound=min(1,max(bound,(len(ordered)-i)*summary[name]["paired_sign_test_p"]))
    summary[name]["holm_adjusted_p"]=bound
raw=args.source.read_bytes()
out=dict(candidate_sha256=digest,characters=len(raw.decode()),bytes=len(raw),rivals=len(summary),
    games=len(allgames),wdl=record(allgames),wins_more_than_losses=sum(v["wdl"][0]>v["wdl"][2] for v in summary.values()),
    player_faults=sum(g["own"]["faults"] for g in allgames),opponent_faults=sum(g["opponent"]["faults"] for g in allgames),
    player_retirements=sum(g["own"]["retired"] for g in allgames),opponent_retirements=sum(g["opponent"]["retired"] for g in allgames),
    maximum_player_step_ms=max(g["own"]["peak_ms"] for g in allgames),
    opponents=summary,source_reports=[str(k) for k in args.runs])
if args.ablation:
    control=json.loads(args.ablation.read_text())
    paired=defaultdict(list);treat=[];comp=[]
    for g in control["games"]:
        name=g["rival"];key=(g["seed"],g["side"])
        if control["opponent_sha256"][name]!=opponents[name]:raise ValueError("Ablation opponent mismatch")
        match=groups[name][key]
        def pts(row):return 1. if row["gf"]>row["ga"] else (.5 if row["gf"]==row["ga"] else 0.)
        paired[name,g["seed"]].append(pts(match)-pts(g))
        treat.append(match);comp.append(g)
    if not all(len(v)==2 for v in paired.values()):raise ValueError("Incomplete ablation pair")
    delta=[sum(v)/2 for v in paired.values()]
    rng=random.Random(711806);n=len(delta)
    boot=sorted(sum(rng.choices(delta,k=n))/n for _ in range(10000))
    out["fixed_open_ablation"]=dict(sha256=control["candidate_sha256"],games=len(comp),candidate_wdl=record(treat),
        fixed_open_wdl=record(comp),point_rate_delta=sum(delta)/n,paired_bootstrap_95=[boot[249],boot[9749]],
        candidate_faults=sum(v["own"]["faults"] for v in treat),fixed_open_faults=sum(v["own"]["faults"] for v in comp))
args.output.write_text(json.dumps(out,indent=2)+"\n")
print({k:v for k,v in out.items() if k not in ("opponents","source_reports")})
for k,v in sorted(summary.items(),key=lambda kv:kv[1]["point_rate"]):
    print(k,v["wdl"],v["paired_wdl"],round(v["point_rate"],4),f'p(Holm)={v["holm_adjusted_p"]:.4g}')
