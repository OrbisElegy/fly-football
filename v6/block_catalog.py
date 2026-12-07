"""Catalog ALL defender body obstruction / screening episodes across all 50 V5 ranked replays."""
import json
import math
from pathlib import Path
from collections import defaultdict
from block_analyze import parse_replay, obs_transform, act_transform, SCOUT, ROOT, OUT


def classify_episode(states, actions, events, seat, ui, oi, t0, t1):
    """Detailed characterization of a single obstruction episode."""
    # Check what happened during and shortly after [t0, t1]
    bx0, by0, bvx0, bvy0, us0, op0 = obs_transform(states[t0], seat)
    ux0, uy0, uvx0, uvy0, _ = us0[ui]
    ox0, oy0, ovx0, ovy0, _ = op0[oi]

    # Average distances and roles during episode
    sum_db = 0.0
    sum_dob = 0.0
    sum_do2b = 0.0
    sum_u_speed = 0.0
    sum_dot_a = 0.0
    sum_wall_u = 0.0
    sum_wall_b = 0.0
    ball_near_wall = 0
    both_op_near_ball = 0
    us_has_ball_ticks = 0
    op_has_ball_ticks = 0
    our_role_keeper = 0
    n = 0
    for t in range(t0, t1 + 1):
        if t not in states or t not in actions:
            continue
        bx, by, bvx, bvy, us, op = obs_transform(states[t], seat)
        ua, oa = act_transform(actions[t], seat)
        ux, uy, uvx, uvy, _ = us[ui]
        ox, oy, ovx, ovy, _ = op[oi]
        o2x, o2y = op[1 - oi][0], op[1 - oi][1]
        u2x, u2y = us[1 - ui][0], us[1 - ui][1]
        db = math.hypot(bx - ux, by - uy)
        db2 = math.hypot(bx - u2x, by - u2y)
        dob = math.hypot(bx - ox, by - oy)
        do2b = math.hypot(bx - o2x, by - o2y)
        dx, dy = ox - ux, oy - uy
        d = max(1.0, math.hypot(dx, dy))
        uax, uay = ua[ui][0], ua[ui][1]
        am = max(1.0, math.hypot(uax, uay))
        dot_a = (dx * uax + dy * uay) / (d * am)

        sum_db += db
        sum_dob += dob
        sum_do2b += do2b
        sum_u_speed += math.hypot(uvx, uvy)
        sum_dot_a += dot_a
        sum_wall_u += min(ux, 12000 - ux, uy, 8000 - uy)
        wb = min(bx, 12000 - bx, by, 8000 - by)
        sum_wall_b += wb
        if wb < 300:
            ball_near_wall += 1
        if dob < 600 and do2b < 600:
            both_op_near_ball += 1
        if min(db, db2) < min(dob, do2b):
            us_has_ball_ticks += 1
        else:
            op_has_ball_ticks += 1
        if db > db2 + 500 and ux < 4500:
            our_role_keeper += 1
        n += 1

    if n == 0:
        return None

    # Check if goal happened within 35 ticks after episode end (or during)
    goal_after = None
    for t in range(t0, min(1200, t1 + 36)):
        for kind, rest in events.get(t, []):
            if kind == "goal":
                goal_after = (t, "US" if rest[0] == seat else "THEM")
                break
        if goal_after:
            break

    avg_db = sum_db / n
    avg_dob = sum_dob / n
    avg_do2b = sum_do2b / n
    avg_wb = sum_wall_b / n

    # Categorize!
    if both_op_near_ball >= n * 0.5 and ball_near_wall >= n * 0.5:
        cat = "WALL_PIN_2OP"  # 2 opponents pinning ball on wall, blocking our chaser
    elif us_has_ball_ticks >= n * 0.6 and avg_db < 600:
        cat = "CARRIER_BLOCKED"  # our player has ball (often on wall) and defender blocks us
    elif our_role_keeper >= n * 0.4 or (avg_db > 2500 and ux0 < 4500):
        cat = "KEEPER_SCREEN"  # defender screening our goalkeeper/off-ball defender in open field!
    elif avg_db > 1000 and avg_dob < avg_db:
        cat = "CHASER_SCREEN"  # defender screening our ball-chaser from reaching ball!
    else:
        cat = "OPEN_BODY_BLOCK"

    return {
        "cat": cat, "ui": ui, "oi": oi, "t0": t0, "t1": t1, "len": n,
        "avg_db": round(avg_db), "avg_dob": round(avg_dob), "avg_do2b": round(avg_do2b),
        "avg_spd": round(sum_u_speed / n), "avg_dot_a": round(sum_dot_a / n, 2),
        "avg_wb": round(avg_wb), "ux0": ux0, "uy0": uy0, "bx0": bx0, "by0": by0,
        "goal_after": goal_after,
    }


def main():
    index = json.loads((SCOUT / "index.json").read_text(encoding="utf8"))
    all_eps = []
    by_cat = defaultdict(list)
    by_bot = defaultdict(list)

    for row in index:
        p = ROOT / row["path"]
        if not p.exists():
            continue
        states, actions, events = parse_replay(p)
        seat = row["seat"]

        # Detect contiguous episodes where us[ui] is pushing into op[oi] (d <= 650 and dot(op-us, accel) > 0.25)
        for ui in range(2):
            cur = None
            for t in range(1200):
                if t not in states or t not in actions:
                    continue
                bx, by, bvx, bvy, us, op = obs_transform(states[t], seat)
                ua, oa = act_transform(actions[t], seat)
                ux, uy, uvx, uvy, _ = us[ui]
                uax, uay = ua[ui][0], ua[ui][1]
                am = math.hypot(uax, uay)
                hit = None
                if am > 10:
                    for oi in range(2):
                        ox, oy = op[oi][0], op[oi][1]
                        dx, dy = ox - ux, oy - uy
                        d = math.hypot(dx, dy)
                        if d <= 650:
                            dot = (dx * uax + dy * uay) / (max(1.0, d) * am)
                            if dot > 0.25:
                                if hit is None or d < hit[0]:
                                    hit = (d, oi)
                if hit is not None:
                    d, oi = hit
                    if cur is None or t > cur["t1"] + 3 or cur["oi"] != oi:
                        if cur is not None and cur["cnt"] >= 5:
                            info = classify_episode(states, actions, events, seat, ui, cur["oi"], cur["t0"], cur["t1"])
                            if info:
                                info["match_id"] = row["id"]
                                info["bot_id"] = row["bot_id"]
                                info["name"] = row["name"]
                                info["seat"] = seat
                                info["seed"] = row["seed"]
                                all_eps.append(info)
                                by_cat[info["cat"]].append(info)
                                by_bot[row["name"]].append(info)
                        cur = {"oi": oi, "t0": t, "t1": t, "cnt": 1}
                    else:
                        cur["t1"] = t
                        cur["cnt"] += 1
            if cur is not None and cur["cnt"] >= 5:
                info = classify_episode(states, actions, events, seat, ui, cur["oi"], cur["t0"], cur["t1"])
                if info:
                    info["match_id"] = row["id"]
                    info["bot_id"] = row["bot_id"]
                    info["name"] = row["name"]
                    info["seat"] = seat
                    info["seed"] = row["seed"]
                    all_eps.append(info)
                    by_cat[info["cat"]].append(info)
                    by_bot[row["name"]].append(info)

    print(f"Total pushing-into-defender episodes (>=5 ticks): {len(all_eps)}")
    print("\n=== BY CATEGORY ===")
    for cat, eps in sorted(by_cat.items(), key=lambda kv: -sum(e["len"] for e in kv[1])):
        tot_t = sum(e["len"] for e in eps)
        conceded = sum(1 for e in eps if e["goal_after"] and e["goal_after"][1] == "THEM")
        scored = sum(1 for e in eps if e["goal_after"] and e["goal_after"][1] == "US")
        bots = sorted({e["name"] for e in eps})
        print(f"  {cat:18s}: {len(eps):3d} eps, {tot_t:5d} ticks | goals after: US={scored:2d}, THEM={conceded:2d} | bots={bots}")

    print("\n=== BY OPPONENT ===")
    for name, eps in sorted(by_bot.items(), key=lambda kv: -sum(e["len"] for e in kv[1])):
        tot_t = sum(e["len"] for e in eps)
        cats = defaultdict(int)
        for e in eps:
            cats[e["cat"]] += e["len"]
        conceded = sum(1 for e in eps if e["goal_after"] and e["goal_after"][1] == "THEM")
        print(f"  {name[:22]:22s}: {len(eps):3d} eps, {tot_t:5d} ticks, THEM_goals={conceded:2d} | {dict(cats)}")

    print("\n=== ALL EPISODES FOLLOWED BY OPPONENT GOAL (THEM) ===")
    them_eps = [e for e in all_eps if e["goal_after"] and e["goal_after"][1] == "THEM"]
    them_eps.sort(key=lambda e: (-e["len"], e["cat"]))
    for e in them_eps[:40]:
        print(f"  {e['match_id']} {e['name'][:14]:14s} {e['cat']:16s} t={e['t0']:4d}..{e['t1']:4d} ({e['len']:3d}t) "
              f"ui={e['ui']} oi={e['oi']} db={e['avg_db']:4d} dob={e['avg_dob']:4d} wb={e['avg_wb']:4d} "
              f"spd={e['avg_spd']:3d} dot={e['avg_dot_a']:.2f} goal@{e['goal_after'][0]}")

    print("\n=== ALL LEADER (b_262ff161443b) EPISODES ===")
    for e in all_eps:
        if e["bot_id"] == "b_262ff161443b":
            print(f"  {e['match_id']} seat={e['seat']} {e['cat']:16s} t={e['t0']:4d}..{e['t1']:4d} ({e['len']:3d}t) "
                  f"ui={e['ui']} oi={e['oi']} db={e['avg_db']:4d} dob={e['avg_dob']:4d} wb={e['avg_wb']:4d} "
                  f"spd={e['avg_spd']:3d} dot={e['avg_dot_a']:.2f} goal={e['goal_after']}")

    (OUT / "catalog.json").write_text(json.dumps(all_eps, ensure_ascii=False, indent=2), encoding="utf8")


if __name__ == "__main__":
    main()
