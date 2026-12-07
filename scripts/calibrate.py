"""Fit a local BT strength conditional on the public opponent ratings."""
import csv
import json
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
RUN = ROOT/"runs"
IDS = {"gpt-6.2-astra":"astra", "claude-opus-5.5":"opus", "gemini-4-neon":"neon",
       "qwen4-max-preview":"qwen", "deepseek-v4.1-flash":"deepseek", "glm-5.4":"glm",
       "kimi-k3.1-pro":"kimi", "doubao-seed-evolving":"doubao", "minimax-m4":"minimax",
       "baseline":"baseline", "midfield":"midfield", "sparring":"sparring"}

def main():
    board=json.loads((RUN/"leaderboard.json").read_text(encoding="utf-8"))
    ratings={a["bot_id"]:a["rating"] for a in board["entries"]}
    if board["has_more"]:
        raise ValueError("The entire board is required for the average-rating prior")
    prior=np.mean(list(ratings.values()))
    archived=json.loads((RUN/"archived-linux.json").read_text(encoding="utf-8"))
    with (RUN/"holdout.csv").open(encoding="utf-8",newline="") as f:
        practice=[g for g in csv.DictReader(f) if g["policy"]=="real"]
    rows=archived+practice
    def points(g):
        margin=int(g["gf"])-int(g["ga"])
        return 1 if margin>0 else .5 if margin==0 else 0
    details={}
    anchor=[]
    games=[]
    for name,key in IDS.items():
        sample=[g for g in rows if g["opponent"]==name]
        counts=[sum(points(g)==v for g in sample) for v in (1,.5,0)]
        rating=ratings["ai:soccer:"+key]
        details[name]=dict(rating=rating,wins=counts[0],draws=counts[1],losses=counts[2],
                           gf=sum(int(g["gf"]) for g in sample),ga=sum(int(g["ga"]) for g in sample))
        anchor.append(rating)
        games.append(len(sample))
    anchor=np.array([*anchor,prior])
    games=np.array([*games,1])
    def fit(scores):
        low=np.full(len(scores),-3000.); high=np.full(len(scores),4000.)
        for _ in range(45):
            mid=(low+high)/2
            expected=(games/(1+10**((anchor-mid[:,None])/400))).sum(1)
            higher=expected<scores+.5
            low,high=np.where(higher,mid,low),np.where(higher,high,mid)
        return (low+high)/2
    point=fit(np.array([sum(points(g) for g in rows)]))[0]
    rng=np.random.default_rng(8903)
    draws=np.zeros(4000)
    for group in (archived,practice):
        seeds=sorted({int(g["seed"]) for g in group})
        totals=np.array([sum(points(g) for g in group if int(g["seed"])==s) for s in seeds])
        draws+=rng.choice(totals,size=(len(draws),len(seeds)),replace=True).sum(1)
    lo,hi=np.quantile(fit(draws),[.025,.975])
    report=dict(opponents=details, games=len(rows), conditional_bt=round(point,1),
                seed_bootstrap_95=[round(lo,1),round(hi,1)],fixed_prior_rating=round(prior,1),
                board_leader=float(board["entries"][0]["rating"]),board_updated=board["entries"][0]["updated_at"])
    (RUN/"calibration.json").write_text(json.dumps(report,indent=2)+"\n",encoding="utf-8")
    print(point,lo,hi)

if __name__=="__main__":
    main()
