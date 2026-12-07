"""Deep breakdown of Leaderboard #1 (b_262ff161443b) matches and all screening-linked goals across 50 V5 replays."""
import json
import math
from pathlib import Path
from collections import defaultdict
from block_analyze import parse_replay, obs_transform, act_transform, SCOUT, ROOT, OUT


def analyze_leader():
    index = json.loads((SCOUT / "index.json").read_text(encoding="utf8"))
    leader_rows = [r for r in index if r["bot_id"] == "b_262ff161443b"]
    print("=== LEADERBOARD #1 (b_262ff161443b) COMPLETE BREAKDOWN ===")
    tot_us_ko = [0, 0, 0]  # [us_goal, op_goal, end]
    tot_op_ko = [0, 0, 0]
    for r in leader_rows:
        states, actions, events = parse_replay(ROOT / r["path"])
        seat = r["seat"]
        us_ids = {0, 1} if seat == 0 else {2, 3}
        segs = []
        s = 0
        ko = -1
        for t in range(1200):
            for k, rest in events.get(t, []):
                if k == "kickoff":
                    s = t
                    ko = rest[0]
                elif k == "goal":
                    segs.append((s, t, ko, rest[0]))
                    s = t + 1
        if s < 1200:
            segs.append((s, 1199, ko, -1))

        # Analyze each opponent kickoff opening pattern
        op_openings = []
        for s0, e0, ko0, g0 in segs:
            arr = tot_us_ko if ko0 == seat else tot_op_ko
            if g0 == seat:
                arr[0] += 1
            elif g0 >= 0:
                arr[1] += 1
            else:
                arr[2] += 1

            # Check first kick after kickoff
            fk = None
            for t in range(s0, min(e0 + 1, s0 + 15)):
                for k, rest in events.get(t, []):
                    if k == "kick":
                        fk = (t - s0, rest[0], rest[1], rest[2], rest[3], rest[4])
                        break
                if fk:
                    break
            # Count contacts during this segment
            contacts = 0
            c_ticks = []
            for t in range(s0, e0 + 1):
                if t in states:
                    bx, by, bvx, bvy, us, op = obs_transform(states[t], seat)
                    for ui in range(2):
                        for oi in range(2):
                            d = math.hypot(us[ui][0] - op[oi][0], us[ui][1] - op[oi][1])
                            if d <= 615:
                                contacts += 1
                                c_ticks.append((t, ui, oi, int(d)))
            if ko0 != seat:
                op_openings.append((s0, e0, e0 - s0, "US" if g0 == seat else ("OP" if g0 >= 0 else "END"), fk, len(c_ticks)))

        print(f"\nMatch {r['id']} seat={seat} seed={r['seed']} score={r['gf']}-{r['ga']}:")
        print(f"  OP_KO segments ({len(op_openings)}):")
        for s0, e0, dur, res, fk, nc in op_openings:
            print(f"    t={s0:4d}..{e0:4d} ({dur:3d}t) -> {res:3s} | fk={fk} | contacts={nc}")

    print(f"\nLeader totals across 4 games:")
    print(f"  US_KO: US_goal={tot_us_ko[0]}, OP_goal={tot_us_ko[1]}, END={tot_us_ko[2]}")
    print(f"  OP_KO: US_goal={tot_op_ko[0]}, OP_goal={tot_op_ko[1]}, END={tot_op_ko[2]}")


def analyze_screening_geometry():
    """Analyze ALL screening episodes across all 50 matches to understand geometry, velocities, and wall proximity."""
    catalog = json.loads((OUT / "catalog.json").read_text(encoding="utf8"))
    print("\n=== SCREENING GEOMETRY SUMMARY (KEEPER_SCREEN & CHASER_SCREEN & OPEN_BODY_BLOCK) ===")
    screen_cats = {"KEEPER_SCREEN", "CHASER_SCREEN", "OPEN_BODY_BLOCK"}
    selected = [e for e in catalog if e["cat"] in screen_cats]
    print(f"Total episodes in {screen_cats}: {len(selected)}, total ticks: {sum(e['len'] for e in selected)}")

    # Group by (opponent, cat)
    by_bot = defaultdict(lambda: [0, 0, 0, 0])  # [eps, ticks, us_goals, them_goals]
    for e in selected:
        b = by_bot[e["name"]]
        b[0] += 1
        b[1] += e["len"]
        if e["goal_after"]:
            if e["goal_after"][1] == "US":
                b[2] += 1
            else:
                b[3] += 1
    for name, vals in sorted(by_bot.items(), key=lambda kv: -kv[1][3]):
        print(f"  {name[:22]:22s}: eps={vals[0]:3d} ticks={vals[1]:4d} US_goals={vals[2]:2d} THEM_goals={vals[3]:2d}")

    # Check distribution of ball distance, defender distance, dot product, speed
    them_eps = [e for e in selected if e["goal_after"] and e["goal_after"][1] == "THEM"]
    print(f"\nEpisodes followed by THEM goal (within 35t): {len(them_eps)}")
    # Check unique goals (two players might be screened before same goal)
    uniq_goals = set((e["match_id"], e["goal_after"][0]) for e in them_eps)
    print(f"Unique THEM goals preceded by body screening: {len(uniq_goals)}")
    by_bot_g = defaultdict(int)
    for mid, gt in uniq_goals:
        name = next(e["name"] for e in them_eps if e["match_id"] == mid)
        by_bot_g[name] += 1
    for name, cnt in sorted(by_bot_g.items(), key=lambda kv: -kv[1]):
        print(f"  {name[:22]:22s}: {cnt} unique goals conceded after screening")


if __name__ == "__main__":
    analyze_leader()
    analyze_screening_geometry()
