"""Describe results on identical opposing player versions in two dated ranking snapshots."""
import json
from pathlib import Path
from statistics import mean

OUT=Path(__file__).resolve().parents[1]/"runs/v6"

def record(row):
    return [row[k] for k in ("wins","draws","losses")]

def rate(counts):
    return (counts[0]+counts[1]*.5)/sum(counts)

def compare():
    names=("scout/profile.json","ranked-followup.json")
    snapshots=[json.loads((OUT/name).read_text(encoding="utf8")) for name in names]
    def rivals(s):
        return {(r["opp_bot_id"],r["opp_version_id"]):r for r in s["current_version_head_to_head"]
                if not r["opp_is_official"] and r["games"]>=2}
    old,new=map(rivals,snapshots)
    rows=[]
    for key in sorted(old.keys() & new.keys()):
        a,b=record(old[key]),record(new[key])
        rows.append(dict(name=new[key]["opp_name"],bot_id=key[0],opponent_version=key[1],
                         v5=a,v6=b,difference=rate(b)-rate(a)))
    rows.sort(key=lambda r:(r["difference"],r["bot_id"]))
    report=dict(observed_at=[s["observed_at"] for s in snapshots],opponents=len(rows),
                v5_games=sum(sum(r["v5"]) for r in rows),v6_games=sum(sum(r["v6"]) for r in rows),
                v5_equal_weight=mean(rate(r["v5"]) for r in rows) if rows else None,
                v6_equal_weight=mean(rate(r["v6"]) for r in rows) if rows else None,
                improved=sum(r["difference"]>0 for r in rows),tied=sum(r["difference"]==0 for r in rows),
                regressed=sum(r["difference"]<0 for r in rows))
    print(report)
    report["rows"]=rows
    (OUT/"matched-rivals.json").write_text(json.dumps(report,ensure_ascii=False,indent=1),encoding="utf8")

if __name__=="__main__":compare()
