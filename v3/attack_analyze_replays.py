#!/usr/bin/env python3
"""Classify every goal scored and conceded in arena_soccer replay files."""
from __future__ import annotations

import glob
import math
import sys
from collections import Counter
from pathlib import Path


def parse_replay(path: Path, cand_name_prefix: str = "cand"):
    lines = path.read_text(encoding="utf-8").splitlines()
    my_team = 0
    for l in lines[:15]:
        if l.startswith("PLAYER 0 A ") and cand_name_prefix in l:
            my_team = 0
        elif l.startswith("PLAYER 2 B ") and cand_name_prefix in l:
            my_team = 1

    states = {}
    kicks = []  # (tick, player_id, kx, ky)
    kickoffs = []  # tick
    goals_for = []
    goals_against = []

    prev_sc = (0, 0)
    for l in lines:
        if l.startswith("EV "):
            parts = l.split()
            t = int(parts[1])
            ev = parts[2]
            if ev == "kickoff":
                kickoffs.append(t)
            elif ev == "kick":
                pid = int(parts[3])
                kx, ky = int(parts[4]), int(parts[5])
                kicks.append((t, pid, kx, ky))
            elif ev == "goal":
                pass
        elif l.startswith("S "):
            parts = l.split()
            t = int(parts[1])
            sc = (int(parts[2]), int(parts[3]))
            bx, by, bvx, bvy = map(int, parts[4:8])
            pls = []
            for i in range(4):
                base = 8 + 5 * i
                pls.append(tuple(map(int, parts[base:base + 5])))
            states[t] = (sc, (bx, by, bvx, bvy), pls)
            if sc != prev_sc:
                scorer = 0 if sc[0] > prev_sc[0] else 1
                if scorer == my_team:
                    goals_for.append(t)
                else:
                    goals_against.append(t)
                prev_sc = sc
        elif l.startswith("END "):
            parts = l.split()
            sc = (int(parts[1]), int(parts[2]))
            if sc != prev_sc:
                scorer = 0 if sc[0] > prev_sc[0] else 1
                if scorer == my_team:
                    goals_for.append(1200)
                else:
                    goals_against.append(1200)
                prev_sc = sc

    def to_my_view(x, y):
        return (x, y) if my_team == 0 else (12000 - x, y)

    conceded_info = []
    for gt in goals_against:
        last_ko = max([kt for kt in kickoffs if kt < gt] or [0])
        since_ko = gt - last_ko
        # Find last kick before gt by opponent vs by us
        recent_kicks = [k for k in kicks if last_ko <= k[0] < gt]
        opp_kicks = [k for k in recent_kicks if (k[1] // 2) != my_team]
        my_kicks = [k for k in recent_kicks if (k[1] // 2) == my_team]
        last_k = recent_kicks[-1] if recent_kicks else None

        if since_ko <= 24 and len(my_kicks) == 0:
            cat = "opp_kickoff_snipe"
        elif last_k and (last_k[1] // 2) == my_team and (not opp_kicks or last_k[0] > opp_kicks[-1][0]):
            cat = "own_goal_or_deflection"
        elif opp_kicks:
            kt, pid, kx, ky = opp_kicks[-1]
            st = states.get(kt)
            if st:
                _, (bx, by, _, _), pls = st
                mbx, mby = to_my_view(bx, by)
                my_pls = pls[0:2] if my_team == 0 else pls[2:4]
                my_xs = [to_my_view(p[0], p[1])[0] for p in my_pls]
                min_my_x = min(my_xs)
                flight = gt - kt
                if min_my_x > 2800:
                    cat = "empty_net_transition"
                elif mbx < 2400:
                    if abs(mby - 4000) > 1500:
                        cat = "close_steep_corner"
                    else:
                        cat = "close_central_box"
                elif mbx < 5500:
                    cat = "mid_range_shot_or_bank"
                else:
                    cat = "long_range_snipe_or_bank"
            else:
                cat = "unknown_opp_kick"
        else:
            cat = "scramble_dribble_in"

        conceded_info.append((cat, gt, since_ko))
    return len(goals_for), len(goals_against), conceded_info


def main():
    rep_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("v3/attack_logs/replays_cand_v1")
    by_opp = {}
    for p in sorted(rep_dir.glob("*.txt")):
        opp = p.name.split("_s")[0]
        gf, ga, cinfo = parse_replay(p)
        d = by_opp.setdefault(opp, {"gf": 0, "ga": 0, "cats": Counter(), "samples": []})
        d["gf"] += gf
        d["ga"] += ga
        for cat, gt, sko in cinfo:
            d["cats"][cat] += 1
            if len(d["samples"]) < 12:
                d["samples"].append((p.name, cat, gt, sko))

    for opp, d in by_opp.items():
        print(f"=== vs {opp}: GF={d['gf']} GA={d['ga']} ===")
        for cat, cnt in d["cats"].most_common():
            pct = 100.0 * cnt / max(1, d["ga"])
            print(f"  {cat:26s}: {cnt:3d} ({pct:5.1f}%)")


if __name__ == "__main__":
    main()
