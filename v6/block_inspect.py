"""Inspect exact trajectories in leaderboard #1 matches and defender body obstruction cases."""
import json
import math
from pathlib import Path
from block_analyze import parse_replay, obs_transform, act_transform, SCOUT, ROOT


def print_window(path, seat, t0, t1, step=5, title=""):
    states, actions, events = parse_replay(path)
    print(f"\n--- {title} ({path.name} seat={seat} t={t0}..{t1}) ---")
    print("  t  |    ball (x,y,vx,vy)     |      us0 (x,y,vx,vy,cd) [ax,ay,kx,ky]      |      us1 (x,y,vx,vy,cd) [ax,ay,kx,ky]      |     op0 (x,y,vx,vy,cd)    |     op1 (x,y,vx,vy,cd)    | d(u0,o0/1) d(u1,o0/1)")
    for t in range(t0, min(1201, t1 + 1), step):
        if t not in states:
            continue
        bx, by, bvx, bvy, us, op = obs_transform(states[t], seat)
        ua, oa = act_transform(actions[t], seat) if t in actions else ([(0,0,0,0,0)]*2, [(0,0,0,0,0)]*2)
        d00 = math.hypot(us[0][0] - op[0][0], us[0][1] - op[0][1])
        d01 = math.hypot(us[0][0] - op[1][0], us[0][1] - op[1][1])
        d10 = math.hypot(us[1][0] - op[0][0], us[1][1] - op[0][1])
        d11 = math.hypot(us[1][0] - op[1][0], us[1][1] - op[1][1])
        evs = [e[0] for e in events.get(t, [])]
        ev_s = (" EV:" + ",".join(evs)) if evs else ""
        print(f"{t:4d} | {bx:5d},{by:4d} ({bvx:4d},{bvy:4d}) | "
              f"{us[0][0]:5d},{us[0][1]:4d} ({us[0][2]:4d},{us[0][3]:4d}) c{us[0][4]} [{ua[0][0]:3d},{ua[0][1]:3d},{ua[0][2]:4d},{ua[0][3]:4d}] | "
              f"{us[1][0]:5d},{us[1][1]:4d} ({us[1][2]:4d},{us[1][3]:4d}) c{us[1][4]} [{ua[1][0]:3d},{ua[1][1]:3d},{ua[1][2]:4d},{ua[1][3]:4d}] | "
              f"{op[0][0]:5d},{op[0][1]:4d} ({op[0][2]:4d},{op[0][3]:4d}) c{op[0][4]} | "
              f"{op[1][0]:5d},{op[1][1]:4d} ({op[1][2]:4d},{op[1][3]:4d}) c{op[1][4]} | "
              f"{d00:4.0f}/{d01:4.0f} {d10:4.0f}/{d11:4.0f}{ev_s}")


def summarize_leader_possessions(path, seat, label):
    states, actions, events = parse_replay(path)
    print(f"\n================ {label} ({path.name} seat={seat}) ================")
    # Segment by kickoff..goal
    segs = []
    cur_start = 0
    cur_ko = -1
    for t in range(1200):
        for kind, rest in events.get(t, []):
            if kind == "kickoff":
                cur_start = t
                cur_ko = rest[0]
            elif kind == "goal":
                segs.append((cur_start, t, cur_ko, rest[0]))
                cur_start = t + 1
    if cur_start < 1200:
        segs.append((cur_start, 1199, cur_ko, -1))

    for s, e, ko, g in segs:
        dur = e - s
        who_ko = "US_KO" if ko == seat else "OP_KO"
        who_g = "US_GOAL" if g == seat else ("OP_GOAL" if g >= 0 else "END")
        # Count kicks and min dists in segment
        us_kicks = 0
        op_kicks = 0
        contacts = 0
        min_d_uo = 9999
        us_ids = {0, 1} if seat == 0 else {2, 3}
        for t in range(s, e + 1):
            for kind, rest in events.get(t, []):
                if kind == "kick":
                    if rest[0] in us_ids:
                        us_kicks += 1
                    else:
                        op_kicks += 1
            if t in states:
                bx, by, bvx, bvy, us, op = obs_transform(states[t], seat)
                d = min(math.hypot(us[i][0] - op[j][0], us[i][1] - op[j][1]) for i in range(2) for j in range(2))
                min_d_uo = min(min_d_uo, d)
                if d <= 615:
                    contacts += 1
        print(f"  t={s:4d}..{e:4d} ({dur:3d}t) {who_ko} -> {who_g:7s} | kicks us={us_kicks:2d} op={op_kicks:2d} | contacts={contacts:3d} min_d={min_d_uo:4.0f}")


def main():
    index = {r["id"]: r for r in json.loads((SCOUT / "index.json").read_text(encoding="utf8"))}
    leader_ids = ["m_f70f4d814e5df600", "m_d975dbf19573f830", "m_b800e709300f1035", "m_591d82b9c7b9119d"]
    for mid in leader_ids:
        r = index[mid]
        summarize_leader_possessions(ROOT / r["path"], r["seat"], f"{mid} vs Leader {r['gf']}-{r['ga']}")

    # Inspect key windows in Leader matches!
    # 1) m_d975dbf19573f830: t=455..500 (contacts!), t=495..765 (long segment!), t=775..920 (long segment!)
    r = index["m_d975dbf19573f830"]
    print_window(ROOT / r["path"], r["seat"], 458, 492, step=2, title="Leader m_d975 contact ep 460..488")
    print_window(ROOT / r["path"], r["seat"], 500, 620, step=10, title="Leader m_d975 long seg 500..620")
    print_window(ROOT / r["path"], r["seat"], 775, 925, step=15, title="Leader m_d975 long seg 775..925")

    # 2) m_591d82b9c7b9119d: t=168..260, t=690..850
    r = index["m_591d82b9c7b9119d"]
    print_window(ROOT / r["path"], r["seat"], 168, 258, step=6, title="Leader m_591d ep 168..258")
    print_window(ROOT / r["path"], r["seat"], 690, 820, step=10, title="Leader m_591d long seg 690..820")

    # 3) m_f70f4d814e5df600: t=915..1197
    r = index["m_f70f4d814e5df600"]
    print_window(ROOT / r["path"], r["seat"], 915, 1080, step=15, title="Leader m_f70f long seg 915..1080")

    # 4) m_61585de8409f89f0 (弱陪练): open-field screening! t=535..600 and t=904..980
    r = index["m_61585de8409f89f0"]
    print_window(ROOT / r["path"], r["seat"], 535, 605, step=5, title="Weak m_6158 screen 535..605")
    print_window(ROOT / r["path"], r["seat"], 904, 974, step=5, title="Weak m_6158 screen 904..974")

    # 5) m_56ff90915f2ea5b0 (弱陪练): t=85..143, t=339..384
    r = index["m_56ff90915f2ea5b0"]
    print_window(ROOT / r["path"], r["seat"], 85, 143, step=4, title="Weak m_56ff screen 85..143")
    print_window(ROOT / r["path"], r["seat"], 339, 384, step=3, title="Weak m_56ff screen 339..384")


if __name__ == "__main__":
    main()
