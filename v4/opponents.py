"""Save the official current-version head-to-head table with both rate definitions."""
import datetime
import json
import sys
from pathlib import Path

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"kit"))
import rank_cli
dest=root/"runs/v4"
bot="b_9c496a24e61c"
url=f"https://arena.meowllm.top/rank/soccer/bot.html#{bot}"
d=rank_cli.request("GET",f"/api/rank/bots/{bot}",auth=False)
keys=("bot_id","name","active_version_id","rank","total_ranked","rating","record_vs",
      "current_version_head_to_head","recent_matches","tech_stats")
d={k:d[k] for k in keys}
d["observed_at"]=datetime.datetime.now().astimezone().isoformat(timespec="seconds")
(dest/"profile.json").write_text(json.dumps(d,ensure_ascii=False,indent=1),encoding="utf8")
rows=sorted(d["current_version_head_to_head"],key=lambda a:(-a["games"],a["win_rate"],a["opp_name"]))
lines=["# 果蝇线上逐对手战绩","",f"记录于 {d['observed_at']}，出战版本 {d['active_version_id']}。仅计双方现役版本的直接交手。"
       f"胜率按胜场除以总场数计算，得分率将每场平局计作半胜。[官方选手档案]({url})","",
       "| 对手 | 当时版本 | 场数 | 胜 | 平 | 负 | 胜率 | 得分率 |",
       "|---|---:|---:|---:|---:|---:|---:|---:|"]
for row in rows:
    n,w,t,l=(row[k] for k in ("games","wins","draws","losses"))
    assert n==w+t+l
    name=row["opp_name"].replace("|",r"\|")
    lines.append(f"| {name} | {row.get('opp_version_no') or '官方'} | {n} | {w} | {t} | {l} | {w/n:.1%} | {(w+.5*t)/n:.1%} |")
(dest/"opponents.md").write_text("\n".join(lines)+"\n",encoding="utf8")
print(d["observed_at"],d["record_vs"],len(rows))
