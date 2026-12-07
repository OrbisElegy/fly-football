"""Reproduce the paired training split, fast comparisons and official-process matches."""
import argparse
from collections import defaultdict
import concurrent.futures as cf
import csv
import io
import json
import os
from pathlib import Path
import random
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
RUN = ROOT/"runs"
KIT = ROOT/"kit"
OPPONENTS = ("baseline", "midfield", "sparring")
SUFFIX = ".exe" if os.name == "nt" else ""


def build(name, path, *flags):
    subprocess.run(["g++", "-O2", "-std=c++17", "-I"+str(KIT), *flags, str(path),
                    "-o", str(RUN/(name+SUFFIX))], cwd=ROOT, check=True)


def parallel(func, jobs, workers=4):
    with cf.ThreadPoolExecutor(max_workers=workers) as executor:
        return list(executor.map(func, jobs))


def collect():
    build("collect", ROOT/"tools/scrimmage.cpp", "-DCOLLECT_MOTORS")
    def one(job):
        split, opp, seed, count = job
        name = f"{split}-{opp}"
        env = dict(os.environ, FLY_SAMPLES=str(RUN/(name+".raw")))
        stdout = subprocess.check_output([RUN/("collect"+SUFFIX), "teacher", opp, str(seed), str(count)], env=env)
        (RUN/(name+".csv")).write_bytes(stdout)
        print(name, len(stdout.splitlines())-1, "games", flush=True)
    parallel(one, [(split, opp, seed, count) for split, seed, count in
                   (("train", 100, 12), ("val", 5100, 3)) for opp in OPPONENTS])


def encode(topology):
    flags = ["-DFLY_SHUFFLE=1"] if topology == "shuffled" else []
    exe = "encode-"+topology
    build(exe, ROOT/"tools/encode.cpp", *flags)
    def one(file):
        subprocess.run([RUN/(exe+SUFFIX), file, RUN/(file.stem+"-"+topology+".bin")], check=True)
    parallel(one, sorted(RUN.glob("*.raw")))


def benchmark():
    def make(topology):
        flags = ["-DFLY_SHUFFLE=1", "-DSHUFFLED_READOUT"] if topology == "shuffled" else []
        build("match-"+topology, ROOT/"tools/scrimmage.cpp", *flags)
    parallel(make, ("real", "shuffled"))
    def one(job):
        name, opp = job
        exe = RUN/("match-"+("shuffled" if name == "shuffled" else "real")+SUFFIX)
        mode = "fly" if name in ("real","shuffled") else name
        out = subprocess.check_output([exe, mode, opp, "27100", "12"])
        records = list(csv.DictReader(io.StringIO(out.decode())))
        result = []
        for r in records:
            result.append(dict(policy=name, opponent=opp, seed=int(r["seed"]), side=r["side"],
                               gf=int(r["for"]), ga=int(r["against"])))
        print(name, opp, sum(r["gf"]>r["ga"] for r in result), "wins", flush=True)
        return result
    jobs = [(name, opp) for name in ("real", "shuffled", "teacher", "ablation") for opp in OPPONENTS]
    records = [r for leg in parallel(one, jobs) for r in leg]
    with (RUN/"holdout.csv").open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=list(records[0]))
        writer.writeheader()
        writer.writerows(records)
    summary = {}
    seed_differences = defaultdict(float)
    for name, opp in jobs:
        sample = [r for r in records if r["policy"]==name and r["opponent"]==opp]
        gf, ga = sum(r["gf"] for r in sample), sum(r["ga"] for r in sample)
        wins = sum(r["gf"]>r["ga"] for r in sample)
        draws = sum(r["gf"]==r["ga"] for r in sample)
        summary.setdefault(name, {})[opp] = dict(wins=wins, draws=draws, losses=len(sample)-wins-draws, gf=gf, ga=ga)
        if name in ("real", "shuffled"):
            for r in sample:
                seed_differences[r["seed"]] += (1 if name=="real" else -1) * (r["gf"]-r["ga"]) / (2*len(OPPONENTS))
    values = list(seed_differences.values())
    rng = random.Random(8903)
    estimates = sorted(sum(rng.choices(values, k=len(values)))/len(values) for _ in range(10000))
    summary["real_minus_shuffled_goal_difference_per_game"] = dict(
        mean=sum(values)/len(values), paired_seed_bootstrap_95=[estimates[249],estimates[9749]], seeds=len(values))
    (RUN/"summary.json").write_text(json.dumps(summary,indent=2)+"\n", encoding="utf-8")


def official(archived=False):
    sys.path.insert(0, str(KIT))
    import play
    cfg = play.load_config()
    candidate = play.resolve_bot(str(ROOT/"player.cpp"), cfg)
    arena = play.require_arena()
    report = []
    # Fixed-seed games verify the same results as the first held-out pair.
    archived_root=ROOT/"meow-ai-arena"/"soccer-train"/"bots"
    opponents=sorted(p.parent.name for p in archived_root.glob("*/player.cpp")) if archived else OPPONENTS
    def series(opp):
        report=[]
        if archived:
            source=ROOT/"meow-ai-arena"/"soccer-train"/"bots"/opp/"player.cpp"
            _,binary=play.resolve_bot(str(source),cfg)
            other=(opp,binary)
        else:
            other=play.resolve_bot(opp,cfg)
        legs=[(s,side) for s in (range(28000,28008) if archived else (27100,)) for side in (0,1)]
        for seed,side in legs:
            teams = (other,candidate) if side else (candidate,other)
            replay = RUN/f"sparring-{sys.platform}-replay.txt" if opp=="sparring" and side==0 else None
            game = play.run_match(arena, *teams, seed=seed, replay=replay)
            seat = game["seats"][side]
            if game["steps"] != 1200 or game["end_reason"] != "time_up":
                raise RuntimeError(f"Incomplete official game: {game['steps']} steps")
            fields = ("retired","timeouts","invalid","first_cpu_ms","total_cpu_ms","max_step_ms","p99_step_ms","faults")
            players = [{key:p[key] for key in fields} for p in seat["players"]]
            opposing=game["seats"][1-side]
            entry = dict(opponent=opp, seed=seed, side="AB"[side], gf=game["score"][side],
                         ga=game["score"][1-side], players=players, digest=game["digest"],
                         opponent_retired=opposing["retired"], opponent_faults=opposing["faults"])
            report.append(entry)
        print(opp, sum(r["gf"]>r["ga"] for r in report), "wins in", len(report), flush=True)
        return report
    report=[r for group in parallel(series,opponents,3 if archived else 1) for r in group]
    label="archived" if archived else "official"
    (RUN/f"{label}-{sys.platform}.json").write_text(json.dumps(report, indent=2)+"\n", encoding="utf-8")
    if any(p["retired"] or p["faults"] for r in report for p in r["players"]):
        raise RuntimeError("Player reported a fault in the official arena")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("action", choices=("collect","encode-real","encode-shuffled","benchmark","official","archived"))
    action = parser.parse_args().action
    RUN.mkdir(exist_ok=True)
    if action.startswith("encode-"):
        encode(action.split("-")[1])
    else:
        {"collect":collect, "benchmark":benchmark, "official":official, "archived":lambda:official(True)}[action]()
