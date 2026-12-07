"""Keep additional timestamped leaderboard snapshots without modifying the frozen scouting set."""
import datetime
import json
from pathlib import Path
from collect import api,BOT,DEST,read,save,score,V4

profile=api.request("GET",f"/api/rank/bots/{BOT}",auth=False)
assert profile["active_version_id"]==V4
profile.pop("source",None)
now=datetime.datetime.now().astimezone()
profile["observed_at"]=now.isoformat(timespec="seconds")
dest=DEST/"snapshots"/now.strftime("%Y%m%d-%H%M%S")
dest.mkdir(parents=True)
save(dest/"profile.json",profile)
prior=read(DEST/"profile.json")
old={r["opp_bot_id"]:r for r in prior["current_version_head_to_head"]}
rows=sorted((r for r in profile["current_version_head_to_head"] if not r['opp_is_official']),key=lambda r:(score(r),-r["games"],r["opp_name"]))
lines=["# V4 现役交手更新","",f"旧快照 {prior['observed_at']}，新快照 {profile['observed_at']}，新版档案排名 {profile['rank']}，积分 {profile['rating']['rating']}。下表按平局计半分的得分率排序。","",
       "| 对手 | 上次胜/平/负 | 本次胜/平/负 | 对手版本 | 本次得分率 |","|---|---|---|---:|---:|"]
for r in rows:
    o=old.get(r['opp_bot_id'],{})
    display=lambda a:"/".join(str(a[k]) for k in ('wins','draws','losses')) if a else "—"
    previous=display(o) if r['opp_version_id']==o.get('opp_version_id') else "版本不同"
    lines.append(f"| {r['opp_name']} | {previous} | {display(r)} | {r['opp_version_no']} | {score(r):.1%} |")
(dest/"RESULTS.md").write_text("\n".join(lines)+"\n",encoding="utf8")
print(now,dest);print("\n".join(lines[:17]))
