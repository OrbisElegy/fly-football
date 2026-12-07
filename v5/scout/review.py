"""Summarize real kickoff outcomes, first touches and referee timeouts by version."""
import collections
import json
import math
import statistics
from pathlib import Path

from collect import DEST, ROOT, V4, read, score, save

def episodes(meta):
    seat=meta["seat"];opp=1-seat
    path=ROOT/meta["path"]
    sections=[];section=None;worst=0;pin=0
    for line in path.read_text(encoding="utf8").splitlines():
        a=line.split()
        if a[0]=="S":
            t,sa,sb,bx,by,bvx,bvy,*players=map(int,a[1:])
            near=max(math.hypot(players[i]-bx,players[i+1]-by) for i in (10*opp,10*opp+5))
            depth=min(by,8000-by);x=bx if opp==0 else 12000-bx
            edge=min(depth-150,(11000-x+depth)*.70710678-150,11850-x)
            pin=pin+1 if near<=650 and edge<=240 and math.hypot(bvx,bvy)<=150 else 0
            worst=max(pin,worst)
        if a[0]!="EV":continue
        t=int(a[1])
        if a[2]=="kickoff":
            section=dict(start=t,owner=int(a[3]),winner=None,age=1200-t,kicks=[])
            sections.append(section)
        if a[2]=="kick":
            pid,kx,ky=map(int,a[3:6])
            section["kicks"].append([t-section["start"],pid//2,pid%2,kx*(1 if pid//2==0 else -1),ky,bx,by])
        if a[2]=="goal":
            section["winner"]=int(a[3]);section["age"]=t-section["start"]
    return dict(**meta,episodes=sections,longest_pin=worst)

def shape(episode):
    if not episode["kicks"]:return "无踢球"
    _,_,_,vx,vy,*_=episode["kicks"][0]
    if vx>450:return "向前大力"
    if vx<0 and abs(vy)>600:return "后场高速折返"
    if vx<0 and 160<abs(vy)<400:return "后场慢速斜开"
    return "其他"

def main():
    profile=read(DEST/"profile.json")
    rows=sorted((r for r in profile["current_version_head_to_head"] if not r["opp_is_official"]),
                key=lambda r:(score(r),-r["games"],r["opp_name"]))
    index=read(DEST/"index.json")
    features=[episodes(r) for r in index if (ROOT/r["path"]).exists()]
    save(DEST/"episodes.json",features)
    groups=collections.defaultdict(list)
    for g in features:groups[g["bot_id"]].append(g)
    lines=["# V4 排位对手与超时复盘","",
           f"双方现役版本统计取自 {profile['observed_at']} 的果蝇档案。平台计平局半分。表格另列胜场占比，相同得分率优先列交手较多的对手。"
           f"果蝇线上版本号为 4（`{V4}`）。[官方档案](https://arena.meowllm.top/rank/soccer/bot.html#b_9c496a24e61c)","",
           "| 对手 | 版本 | 场数 | 胜 | 平 | 负 | 纯胜率 | 得分率 |",
           "|---|---:|---:|---:|---:|---:|---:|---:|"]
    for r in rows:
        lines.append(f"| {r['opp_name']} | {r['opp_version_no']} | {r['games']} | {r['wins']} | {r['draws']} | {r['losses']} | {r['wins']/r['games']:.1%} | {score(r):.1%} |")
    lines+=["","## 低胜率对手的实际开球","",
        "每个回合从开球开始，到下一球或终场。表格中的分母包含终场未进球的回合。回放列表与档案请求独立，期间新增或更换对手版本会造成场数差异。[逐局索引](index.json) · [逐开球与每脚传球](episodes.json)","",
        "| 对手 | 比赛/种子 | 果蝇进失球 | 我方开球后我方进球 | 敌方开球后敌方进球 | 我方开球丢分 | 敌方开球被断后我方得分 | 最长敌方沿墙夹球 |",
        "|---|---:|---:|---:|---:|---:|---:|---:|"]
    for k in dict.fromkeys(r["opp_bot_id"] for r in rows):
        g=groups[k]
        if not g:continue
        own=[(e,x["seat"]) for x in g for e in x["episodes"] if e["owner"]==x["seat"]]
        enemy=[(e,x["seat"]) for x in g for e in x["episodes"] if e["owner"]!=x["seat"]]
        def count(seq,mine):return sum(e["winner"]==(seat if mine else 1-seat) for e,seat in seq)
        lines.append(f"| {g[0]['name']} | {len(g)}/{len({x['seed'] for x in g})} | {sum(x['gf'] for x in g)}–{sum(x['ga'] for x in g)} | {count(own,True)}/{len(own)} | {count(enemy,False)}/{len(enemy)} | {count(own,False)} | {count(enemy,True)} | {max(x['longest_pin'] for x in g)} 帧 |")
    slow=read(DEST/"timing.json")
    faults=[g for g in slow if g["faults"]]
    lines+=["","## 单步 CPU","",
            f"读取采集时可见的 {len(slow)} 场正式 V4 比赛（包括对方后来换版的场次）。记录 {sum(g['faults'] for g in slow)} 次故障，涉及 {len(faults)} 场。"
            f"常规帧最高 {max(g['peak'] for g in slow):.2f} ms。当前双方现役积分口径公开值为 {profile['rating']['max_step_ms']} ms。"
            "性能统计与裁判判罚采用各自字段，首帧另有独立预算。[全部比赛时序摘要](timing.json)",""]
    for g in faults:
        log=read(DEST/"logs"/(g["id"]+".json"))
        ps=next(t["players"] for t in log["seats"] if t["seat"]==g["seat"])
        for a in ps:
            for tick,kind,detail in a["faults"]:
                other=next(p for p in ps if p["slot"]!=a["slot"])
                lines.append(f"- {g['name']}，种子 {g['seed']}，我方席位 {g['seat']}、球员 {a['slot']}，第 {tick} 帧被判 {kind}，常规单步 {g['peak']} ms。"
                    f"该球员首帧 {a['first_cpu_ms']} ms，队友同一帧 {other['step_cpu_ms_x10'][tick]/10:.1f} ms。"
                    f"[本队裁判日志](logs/{g['id']}.json) · [回放](replays/{g['id']}.txt)")
    (DEST/"RESULTS.md").write_text("\n".join(lines)+"\n",encoding="utf8")

if __name__=="__main__":main()
