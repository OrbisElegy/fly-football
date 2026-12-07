"""Deep analysis of V5 ranked matches for leaderboard leader and defender body obstruction."""
import json
import math
from pathlib import Path
from collections import defaultdict

ROOT = Path(__file__).resolve().parents[1]
SCOUT = ROOT / "runs/v6/scout"
OUT = ROOT / "runs/v6/block"
OUT.mkdir(parents=True, exist_ok=True)


def parse_replay(path: Path):
    states = {}
    actions = {}
    events = defaultdict(list)
    for line in path.read_text(encoding="utf8").splitlines():
        parts = line.split()
        if not parts:
            continue
        tok = parts[0]
        if tok == "S":
            t = int(parts[1])
            s0, s1 = int(parts[2]), int(parts[3])
            bx, by, bvx, bvy = map(int, parts[4:8])
            pl = [tuple(map(int, parts[8 + 5 * i:13 + 5 * i])) for i in range(4)]
            states[t] = (s0, s1, bx, by, bvx, bvy, pl)
        elif tok == "EV":
            t = int(parts[1])
            kind = parts[2]
            rest = [int(x) for x in parts[3:]]
            events[t].append((kind, rest))
        elif tok[0].isdigit():
            t = int(tok)
            segs = line.split("|")[1:]
            actions[t] = [tuple(map(int, seg.split())) for seg in segs]
    return states, actions, events


def obs_transform(state, seat):
    s0, s1, bx, by, bvx, bvy, pl = state
    flip = (seat == 1)
    W = 12000
    fx = (lambda x: W - x) if flip else (lambda x: x)
    fv = (lambda v: -v) if flip else (lambda v: v)
    us_idx = [0, 1] if seat == 0 else [2, 3]
    op_idx = [2, 3] if seat == 0 else [0, 1]
    us = [(fx(pl[i][0]), pl[i][1], fv(pl[i][2]), pl[i][3], pl[i][4]) for i in us_idx]
    op = [(fx(pl[i][0]), pl[i][1], fv(pl[i][2]), pl[i][3], pl[i][4]) for i in op_idx]
    return fx(bx), by, fv(bvx), bvy, us, op


def act_transform(acts, seat):
    # Actions in replay are ALREADY in each player's own perspective? Let's check!
    # Wait: in m_61585de8409f89f0, seat 0 kicked -380 200, ball moved from 6000 to 5770 (dx=-230).
    # In arena_soccer.cpp / Game::step, replay logs each player's own-perspective action!
    us_idx = [0, 1] if seat == 0 else [2, 3]
    op_idx = [2, 3] if seat == 0 else [0, 1]
    return [acts[i] for i in us_idx], [acts[i] for i in op_idx]


def analyze_match(row, path: Path):
    states, actions, events = parse_replay(path)
    seat = row["seat"]

    contact_ticks = 0          # any (us[i], op[j]) dist <= 630
    hard_contact_ticks = 0     # dist <= 608 (actual collision boundary is 600..601)
    screen_contact_ticks = 0   # contact while op is between us and ball (or screening our intended accel direction)
    # Track per-player screening episodes
    episodes = []
    active = {}  # ui -> ep dict

    # Also track possessions / kickoffs
    kickoffs = []
    for t in range(1200):
        for kind, rest in events.get(t, []):
            if kind == "kickoff":
                kickoffs.append((t, rest[0]))  # (t, team)

    for t in range(1200):
        if t not in states:
            continue
        bx, by, bvx, bvy, us, op = obs_transform(states[t], seat)
        us_acts, op_acts = act_transform(actions[t], seat) if t in actions else ([(0,0,0,0,0)]*2, [(0,0,0,0,0)]*2)

        any_c = False
        any_hc = False
        any_sc = False

        for ui in range(2):
            ux, uy, uvx, uvy, ucd = us[ui]
            uax, uay, ukx, uky, umsg = us_acts[ui]
            dbx, dby = bx - ux, by - uy
            db = math.hypot(dbx, dby)
            am = math.hypot(uax, uay)

            # Find closest opponent
            best = None
            for oi in range(2):
                ox, oy, ovx, ovy, ocd = op[oi]
                dx, dy = ox - ux, oy - uy
                d = math.hypot(dx, dy)
                if d <= 630:
                    any_c = True
                if d <= 608:
                    any_hc = True
                # Check if op[oi] is obstructing our intended movement direction OR our line to the ball
                dot_a = (dx * uax + dy * uay) / (max(1.0, d) * max(1.0, am)) if am > 5 else 0.0
                dot_b = (dx * dbx + dy * dby) / (max(1.0, d) * max(1.0, db)) if db > 50 else 0.0
                # Perpendicular distance to ray toward ball
                perp_b = abs(dx * (-dby) + dy * dbx) / max(1.0, db) if db > 50 else 9999.0
                proj_b = (dx * dbx + dy * dby) / max(1.0, db) if db > 50 else -9999.0
                # Screening condition: defender is close (d <= 850) AND blocking either our accel or our line to ball
                is_blocking_ball = (db > 520 and 150 < proj_b < db - 50 and perp_b < 620 and d < 1050)
                is_blocking_move = (d <= 660 and dot_a > 0.35)
                if is_blocking_ball or is_blocking_move:
                    if best is None or d < best[0]:
                        best = (d, oi, dot_a, dot_b, perp_b, db, is_blocking_move, is_blocking_ball)

            if best is not None and (best[0] <= 660 or (best[7] and best[0] <= 900)):
                d, oi, dot_a, dot_b, perp_b, db, bm, bb = best
                if d <= 630 and (dot_a > 0.25 or dot_b > 0.45):
                    any_sc = True
                ep = active.get(ui)
                if ep is None or t > ep["end"] + 4:
                    if ep is not None:
                        episodes.append(ep)
                    ep = {
                        "ui": ui, "oi": oi, "start": t, "end": t, "ticks": 1,
                        "contacts": int(d <= 615), "push_blocks": int(d <= 630 and dot_a > 0.4),
                        "min_d": d, "bx0": bx, "by0": by, "ux0": ux, "uy0": uy,
                        "ox0": op[oi][0], "oy0": op[oi][1], "ball_dist0": db,
                        "wall_y": min(by, 8000 - by), "max_wall_y": min(by, 8000 - by),
                        "op_ball_dist0": math.hypot(bx - op[oi][0], by - op[oi][1]),
                        "op_other_ball_dist0": math.hypot(bx - op[1 - oi][0], by - op[1 - oi][1]),
                    }
                    active[ui] = ep
                else:
                    ep["end"] = t
                    ep["ticks"] += 1
                    ep["contacts"] += int(d <= 615)
                    ep["push_blocks"] += int(d <= 630 and dot_a > 0.4)
                    ep["min_d"] = min(ep["min_d"], d)
                    ep["wall_y"] = min(ep["wall_y"], min(by, 8000 - by))
                    ep["max_wall_y"] = max(ep["max_wall_y"], min(by, 8000 - by))

        if any_c:
            contact_ticks += 1
        if any_hc:
            hard_contact_ticks += 1
        if any_sc:
            screen_contact_ticks += 1

    for ep in active.values():
        episodes.append(ep)

    return {
        **row,
        "contact_ticks": contact_ticks,
        "hard_contact_ticks": hard_contact_ticks,
        "screen_contact_ticks": screen_contact_ticks,
        "episodes": episodes,
        "states": states,
        "actions": actions,
        "events": events,
    }


def dump_match_detail(res, max_eps=15):
    print(f"\n================ {res['id']} vs {res['name']} ({res['bot_id']}) seat={res['seat']} seed={res['seed']} score={res['gf']}-{res['ga']} ================")
    print(f"  contact_ticks={res['contact_ticks']} hard_contact={res['hard_contact_ticks']} screen_contact={res['screen_contact_ticks']}")
    eps = [e for e in res["episodes"] if e["contacts"] >= 3 or e["ticks"] >= 10]
    eps.sort(key=lambda e: (-e["contacts"], -e["ticks"]))
    print(f"  notable screening/blocking episodes: {len(eps)}")
    states = res["states"]
    actions = res["actions"]
    seat = res["seat"]
    for ep in eps[:max_eps]:
        print(f"    t={ep['start']:4d}..{ep['end']:4d} ({ep['ticks']:3d}t, contacts={ep['contacts']:3d}, push={ep['push_blocks']:3d}) "
              f"ui={ep['ui']} vs oi={ep['oi']} min_d={ep['min_d']:.0f} ball=({ep['bx0']},{ep['by0']}) wall_y=[{ep['wall_y']},{ep['max_wall_y']}] "
              f"d(u,b)={ep['ball_dist0']:.0f} d(o,b)={ep['op_ball_dist0']:.0f} d(o2,b)={ep['op_other_ball_dist0']:.0f}")

    # Also summarize goals and long possessions!
    events = res["events"]
    goals = []
    for t in range(1200):
        for kind, rest in events.get(t, []):
            if kind == "goal":
                goals.append((t, "US" if rest[0] == seat else "THEM", rest[2], rest[3]))
    print(f"  goals ({len(goals)}): " + ", ".join(f"{t}:{w}" for t, w, _, _ in goals))


def main():
    index = json.loads((SCOUT / "index.json").read_text(encoding="utf8"))
    results = []
    for row in index:
        p = ROOT / row["path"]
        if not p.exists():
            continue
        results.append(analyze_match(row, p))

    print(f"Analyzed {len(results)} / {len(index)} indexed replays\n")
    print(f"{'ID':18s} {'BOT':14s} {'NAME':18s} {'S':1s} {'SC':5s} {'CONT':4s} {'HARD':4s} {'SCRN':4s} {'EP>=3c':6s} {'MAX_C':5s}")
    for r in sorted(results, key=lambda x: -x["screen_contact_ticks"]):
        eps3 = [e for e in r["episodes"] if e["contacts"] >= 3]
        maxc = max((e["contacts"] for e in r["episodes"]), default=0)
        print(f"{r['id']:18s} {r['bot_id']:14s} {r['name'][:18]:18s} {r['seat']:1d} {r['gf']:2d}-{r['ga']:<2d} "
              f"{r['contact_ticks']:4d} {r['hard_contact_ticks']:4d} {r['screen_contact_ticks']:4d} {len(eps3):6d} {maxc:5d}")

    # Dump all 4 leader matches in detail!
    print("\n\n==================== LEADERBOARD #1 MATCHES (b_262ff161443b) ====================")
    for r in results:
        if r["bot_id"] == "b_262ff161443b":
            dump_match_detail(r, max_eps=20)

    # Also dump top 6 other matches with highest screen_contact_ticks
    print("\n\n==================== TOP OTHER HIGH-CONTACT/SCREENING MATCHES ====================")
    others = [r for r in results if r["bot_id"] != "b_262ff161443b"]
    others.sort(key=lambda x: -x["screen_contact_ticks"])
    for r in others[:8]:
        dump_match_detail(r, max_eps=10)


if __name__ == "__main__":
    main()
