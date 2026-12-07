"""Kick outcome analysis from FLY_LAB_TRACE files.
python v2/attack_trace.py trace.csv
For every effective kick by the candidate team: who touches the ball next
(next effective kick or body contact), and goals within 40 steps.
"""
import sys, math, collections

def load(fn):
    games = collections.defaultdict(list)
    for line in open(fn):
        v = list(map(int, line.split(',')))
        games[(v[0], v[1])].append(v)
    return games

def main(fn):
    games = load(fn)
    stats = collections.Counter()
    zone = collections.defaultdict(collections.Counter)
    for (seed, side), rows in games.items():
        us = {2 * side, 2 * side + 1}
        events = []  # (t, kind, team_is_us, extra)
        for i, r in enumerate(rows):
            t, s0, s1, bx, by = r[2], r[3], r[4], r[5], r[6]
            P = [r[9 + 5 * j: 14 + 5 * j] for j in range(4)]
            A = [r[29 + 4 * j: 33 + 4 * j] for j in range(4)]
            for j in range(4):
                if (A[j][2] or A[j][3]) and P[j][4] == 0 and math.hypot(bx - P[j][0], by - P[j][1]) <= 500:
                    x = bx if side == 0 else 12000 - bx
                    kx = A[j][2]
                    events.append((t, 'kick', j in us, x, math.hypot(A[j][2], A[j][3]), j))
            if i + 1 < len(rows):
                n = rows[i + 1]
                if n[3] != s0 or n[4] != s1:
                    scorer = 0 if n[3] != s0 else 1
                    events.append((t, 'goal', scorer == side, 0, 0, -1))
        for k, e in enumerate(events):
            if e[1] != 'kick' or not e[2]:
                continue
            x = e[3]
            z = 'def' if x < 4000 else 'mid' if x < 8000 else 'att'
            nxt = events[k + 1] if k + 1 < len(events) else None
            if nxt is None:
                res = 'end'
            elif nxt[1] == 'goal':
                res = 'GOAL' if nxt[2] else 'OWNGOAL?'
            else:
                res = 'us' if nxt[2] else 'them'
            fast = 'f' if e[4] > 700 else 's'
            zone[z + fast][res] += 1
            stats[res] += 1
            # goal conceded within 60 steps after this kick with them touching in between
            for m in events[k + 1:]:
                if m[0] - e[0] > 60: break
                if m[1] == 'goal':
                    if not m[2]: zone[z + fast]['conc60'] += 1
                    break
    n = len(games)
    print('games', n, {k: round(v / n, 2) for k, v in stats.items()})
    for z in sorted(zone):
        c = zone[z]
        tot = sum(v for k, v in c.items() if k != 'conc60')
        print(z, 'per game', round(tot / n, 2), {k: round(v / n, 2) for k, v in c.items()})

main(sys.argv[1])
