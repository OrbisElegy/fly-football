"""Parallel paired evaluation for the attack lab.

python v2/attack_eval.py EXE FIRST COUNT MASK[,MASK2...] [--procs N] [--steps S] [--env K=V ...]
Prints goals for/against, W/D/L and per-mask paired differences on identical seeds.
"""
import argparse, os, subprocess, sys, math, time
from concurrent.futures import ThreadPoolExecutor


def run_chunk(exe, first, count, mask, steps, env):
    cmd = [exe, str(first), str(count), str(mask)] + ([str(steps)] if steps else [])
    e = dict(os.environ); e.update(env)
    out = subprocess.run(cmd, capture_output=True, text=True, env=e, check=True).stdout
    rows = []
    for line in out.splitlines()[1:]:
        s, side, gf, ga = line.split(',')
        rows.append((int(s), side, int(gf), int(ga)))
    return rows


def evaluate(exe, first, count, mask, procs, steps, env):
    chunk = max(1, math.ceil(count / procs))
    jobs = [(first + i, min(chunk, count - i)) for i in range(0, count, chunk)]
    with ThreadPoolExecutor(len(jobs)) as ex:
        parts = list(ex.map(lambda j: run_chunk(exe, j[0], j[1], mask, steps, env), jobs))
    return {(s, side): (gf, ga) for p in parts for s, side, gf, ga in p}


def summary(res):
    n = len(res); gf = sum(v[0] for v in res.values()); ga = sum(v[1] for v in res.values())
    w = sum(v[0] > v[1] for v in res.values()); d = sum(v[0] == v[1] for v in res.values())
    return n, gf, ga, w, d, n - w - d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe'); ap.add_argument('first', type=int); ap.add_argument('count', type=int)
    ap.add_argument('masks'); ap.add_argument('--procs', type=int, default=12)
    ap.add_argument('--steps', type=int, default=0); ap.add_argument('--env', nargs='*', default=[])
    a = ap.parse_args()
    env = dict(kv.split('=', 1) for kv in a.env)
    base = None
    for m in a.masks.split(','):
        t = time.time()
        res = evaluate(a.exe, a.first, a.count, int(m), a.procs, a.steps, env)
        n, gf, ga, w, d, l = summary(res)
        line = f"mask {m}: games {n} GF {gf/n:.3f} GA {ga/n:.3f} GD {(gf-ga)/n:+.3f} W/D/L {w}/{d}/{l} pts {(w+.5*d)/n:.3f} ({time.time()-t:.0f}s)"
        if base is not None:
            diffs = [(res[k][0] - res[k][1]) - (base[k][0] - base[k][1]) for k in res]
            mu = sum(diffs) / len(diffs)
            sd = math.sqrt(sum((x - mu) ** 2 for x in diffs) / max(1, len(diffs) - 1))
            line += f" | paired dGD {mu:+.3f} +- {sd/math.sqrt(len(diffs)):.3f}"
        else:
            base = res
        print(line, flush=True)


if __name__ == '__main__':
    main()
