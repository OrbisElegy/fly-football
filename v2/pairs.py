"""Evaluate candidates on identical seeds and both seats, parallelized by seed."""
import argparse
import concurrent.futures
import csv
import io
import os
from pathlib import Path
import subprocess

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser()
parser.add_argument("exe", type=Path)
parser.add_argument("name")
parser.add_argument("first", type=int)
parser.add_argument("count", type=int)
parser.add_argument("variants", type=int, nargs="+")
parser.add_argument("--workers", type=int, default=10)
args = parser.parse_args()

def run(job):
    seed, variant = job
    raw = subprocess.check_output([str(args.exe.resolve()), str(seed), "1", str(variant)])
    rows = list(csv.DictReader(io.StringIO(raw.decode())))
    if [r["side"] for r in rows] != ["A", "B"]:
        raise ValueError((job, rows))
    return [(variant, int(r["seed"]), r["side"], int(r["for"]), int(r["against"])) for r in rows]

jobs = [(seed, variant) for seed in range(args.first, args.first+args.count) for variant in args.variants]
results = []
with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as pool:
    for rows in pool.map(run, jobs):
        results.extend(rows)
out = root / "runs" / (args.name + ".csv")
with out.open("w", newline="") as dst:
    writer = csv.writer(dst)
    writer.writerow(["variant", "seed", "side", "for", "against"])
    writer.writerows(results)
for variant in args.variants:
    games = [(a,b) for v,s,h,a,b in results if v == variant]
    print(variant, [sum(a>b for a,b in games), sum(a==b for a,b in games), sum(a<b for a,b in games)],
          sum(a for a,b in games), sum(b for a,b in games))
