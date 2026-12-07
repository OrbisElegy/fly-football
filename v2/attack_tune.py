"""Stochastic hill climbing of the attack knobs on paired Astra matches.
python v2/attack_tune.py FIRST COUNT ITER [--procs N] [--start k=v ...]
Logs to v2/attack_tmp/tune.log; prints accepted incumbents.
"""
import argparse, json, random, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from attack_eval import evaluate, summary

SPACE = {  # name: (default, step, lo, hi)
    'r_opp': (440, 40, 300, 700), 'r_us': (400, 40, 250, 600),
    'acc_opp': (39, 3, 25, 45), 'acc_us': (36, 3, 20, 42),
    'k_race': (0.55, 0.12, 0.1, 2.0), 'm_race': (1.0, 0.8, -3, 6),
    'k_shot': (0.75, 0.15, 0.2, 2.5), 'b_shot': (-0.5, 0.6, -5, 4),
    'lane': (0.75, 0.15, 0, 1), 'own0': (0.07, 0.03, -0.1, 0.4),
    'own1': (0.18, 0.04, 0, 0.6), 'own_y': (0.05, 0.03, 0, 0.3),
    'shot_w': (0.85, 0.12, 0, 1.2), 'lose0': (0.11, 0.04, 0, 0.6),
    'lose1': (0.10, 0.05, 0, 0.8), 't_cost': (0.002, 0.0015, 0, 0.02),
    'body': (0.6, 0.2, 0, 2), 'min_speed': (160, 80, 100, 800), 'opp_lag': (0, 1, 0, 4),
}


def score(res):
    n, gf, ga, w, d, l = summary(res)
    return (gf - ga) / n + 2.0 * (w + 0.5 * d) / n, gf / n, ga / n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('first', type=int); ap.add_argument('count', type=int); ap.add_argument('iters', type=int)
    ap.add_argument('--procs', type=int, default=16); ap.add_argument('--start', nargs='*', default=[])
    ap.add_argument('--exe', default='v2/attack_labt.exe'); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--log', default='v2/attack_tmp/tune.log')
    a = ap.parse_args()
    rng = random.Random(a.seed)
    cur = {k: v[0] for k, v in SPACE.items()}
    for kv in a.start:
        k, v = kv.split('='); cur[k] = float(v)
    env = lambda p: {'ATK_' + k: repr(v) for k, v in p.items()}
    best, gf, ga = score(evaluate(a.exe, a.first, a.count, 4, a.procs, 0, env(cur)))
    log = open(a.log, 'a')
    print(f'start {best:.3f} GF {gf:.3f} GA {ga:.3f} {json.dumps(cur)}', file=log, flush=True)
    print(f'start {best:.3f} GF {gf:.3f} GA {ga:.3f}', flush=True)
    for it in range(a.iters):
        cand = dict(cur)
        for k in rng.sample(list(SPACE), rng.choice([1, 2, 3])):
            d, s, lo, hi = SPACE[k]
            cand[k] = round(min(hi, max(lo, cand[k] + rng.gauss(0, s))), 5)
        sc, gf, ga = score(evaluate(a.exe, a.first, a.count, 4, a.procs, 0, env(cand)))
        changed = {k: cand[k] for k in cand if cand[k] != cur[k]}
        acc = sc > best
        print(f'{it} {sc:.3f} GF {gf:.3f} GA {ga:.3f} {"ACCEPT" if acc else ""} {json.dumps(changed)}', file=log, flush=True)
        if acc:
            best, cur = sc, cand
            print(f'{it} accept {best:.3f} GF {gf:.3f} GA {ga:.3f} {json.dumps(cur)}', flush=True)
    print('final', json.dumps(cur), flush=True)


if __name__ == '__main__':
    main()
