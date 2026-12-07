#!/usr/bin/env python3
"""Official-referee mirrored match harness for v3 AttackingExpert development.

All compiled artifacts and logs live exclusively under v3/attack_*.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import math
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
V3 = ROOT / "v3"
BIN_DIR = V3 / "attack_bin"
LOG_DIR = V3 / "attack_logs"
ARENA = ROOT / "kit" / "build" / "arena_soccer.exe"
GXX = ROOT / ".tools" / "w64devkit" / "bin" / "g++.exe"

OPPONENTS = {
    "ctl-astra": ROOT / "meow-ai-arena/soccer-train/control/gpt-6.2-astra/player.cpp",
    "ctl-neon": ROOT / "meow-ai-arena/soccer-train/control/gemini-4-neon/player.cpp",
    "neon": ROOT / "meow-ai-arena/soccer-train/bots/gemini-4-neon/player.cpp",
    "opus": ROOT / "meow-ai-arena/soccer-train/bots/claude-opus-5.5/player.cpp",
    "astra": ROOT / "meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp",
    "sparring": ROOT / "kit/sparring/sparring.cpp",
    "baseline": ROOT / "kit/sparring/baseline.cpp",
    "v1": ROOT / "player-packed.cpp",
    "v2": ROOT / "player-v2.cpp",
}


def compiler_env() -> dict[str, str]:
    tmp = V3 / "attack_tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ)
    env["PATH"] = str(GXX.parent) + os.pathsep + env.get("PATH", "")
    env["TMP"] = str(tmp)
    env["TEMP"] = str(tmp)
    return env


def compile_bot(src: Path, out: Path, extra_flags: list[str] | None = None, force: bool = False) -> Path:
    BIN_DIR.mkdir(parents=True, exist_ok=True)
    if not force and out.is_file() and out.stat().st_mtime >= src.stat().st_mtime:
        return out
    flags = [
        str(GXX), "-pipe", "-std=c++17", "-O2", "-static", "-s",
        "-Wl,--stack,67108864", "-Werror=return-type",
        f"-I{ROOT / 'kit'}", f"-I{ROOT / 'src'}", f"-I{V3}",
    ]
    if extra_flags:
        flags.extend(extra_flags)
    flags.extend([str(src), "-o", str(out)])
    r = subprocess.run(flags, capture_output=True, text=True, env=compiler_env())
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise SystemExit(f"Compile failed for {src} -> {out}")
    return out


def ensure_opponent(name: str) -> tuple[str, Path]:
    if name in OPPONENTS:
        src = OPPONENTS[name]
        out = BIN_DIR / f"opp_{name.replace('-', '_')}.exe"
        return name, compile_bot(src, out)
    p = Path(name)
    if p.suffix == ".exe" and p.is_file():
        return p.stem, p.resolve()
    if p.is_file():
        out = BIN_DIR / f"custom_{p.stem}.exe"
        return p.stem, compile_bot(p.resolve(), out, force=True)
    raise SystemExit(f"Unknown opponent: {name}")


def run_match(
    team_a: tuple[str, Path],
    team_b: tuple[str, Path],
    seed: int,
    steps: int = 1200,
    step_ms: int = 10,
    replay: Path | None = None,
) -> dict:
    na, ea = team_a
    nb, eb = team_b
    cmd = [
        str(ARENA),
        "--seed", str(seed),
        "--first-kick", "0",
        "--steps", str(steps),
        "--step-ms", str(step_ms),
        "--first-ms", "1000",
        "--bot", str(ea), "--name", na,
        "--bot", str(ea), "--name", na,
        "--bot", str(eb), "--name", nb,
        "--bot", str(eb), "--name", nb,
        "--team-name", na, "--team-name", nb,
    ]
    if replay is not None:
        replay.parent.mkdir(parents=True, exist_ok=True)
        cmd.extend(["--replay", str(replay)])
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"arena failed ({r.returncode}): {r.stderr}")
    return json.loads(r.stdout)


def eval_vs_opponent(
    cand: tuple[str, Path],
    opp: tuple[str, Path],
    seeds: list[int],
    workers: int = 8,
    steps: int = 1200,
    step_ms: int = 10,
    replay_dir: Path | None = None,
) -> dict:
    jobs = [(s, side) for s in seeds for side in (0, 1)]
    t0 = time.time()

    def one(job: tuple[int, int]) -> dict:
        seed, side = job
        a, b = (cand, opp) if side == 0 else (opp, cand)
        rep = (replay_dir / f"{opp[0]}_s{seed}_{'AB'[side]}.txt") if replay_dir else None
        m = run_match(a, b, seed=seed, steps=steps, step_ms=step_ms, replay=rep)
        my_seat = m["seats"][side]
        op_seat = m["seats"][1 - side]
        return {
            "seed": seed,
            "side": "AB"[side],
            "gf": m["score"][side],
            "ga": m["score"][1 - side],
            "steps": m["steps"],
            "end_reason": m["end_reason"],
            "max_ms": my_seat["max_step_ms"],
            "p99_ms": my_seat["p99_step_ms"],
            "p50_ms": my_seat["p50_step_ms"],
            "faults": len(my_seat.get("faults") or []),
            "opp_faults": len(op_seat.get("faults") or []),
            "retired": bool(my_seat.get("retired")),
            "opp_retired": bool(op_seat.get("retired")),
            "digest": m["digest"],
        }

    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        rows = list(ex.map(one, jobs))

    n = len(rows)
    gf = sum(r["gf"] for r in rows)
    ga = sum(r["ga"] for r in rows)
    w = sum(r["gf"] > r["ga"] for r in rows)
    d = sum(r["gf"] == r["ga"] for r in rows)
    l = n - w - d
    pts = (w + 0.5 * d) / n
    by_seed: dict[int, list[dict]] = {}
    for r in rows:
        by_seed.setdefault(r["seed"], []).append(r)
    pw = pd = pl = 0
    for s, rs in by_seed.items():
        sp = sum((1.0 if r["gf"] > r["ga"] else (0.5 if r["gf"] == r["ga"] else 0.0)) for r in rs)
        if sp > 1.0:
            pw += 1
        elif sp == 1.0:
            pd += 1
        else:
            pl += 1
    max_ms = max(r["max_ms"] for r in rows)
    p99_ms = max(r["p99_ms"] for r in rows)
    faults = sum(r["faults"] for r in rows)
    opp_faults = sum(r["opp_faults"] for r in rows)
    elapsed = time.time() - t0
    return {
        "opponent": opp[0],
        "games": n,
        "w": w, "d": d, "l": l,
        "pair_w": pw, "pair_d": pd, "pair_l": pl,
        "gf": gf, "ga": ga,
        "gd_per_game": (gf - ga) / n,
        "pts_rate": pts,
        "max_ms": max_ms,
        "p99_ms": p99_ms,
        "faults": faults,
        "opp_faults": opp_faults,
        "elapsed_s": round(elapsed, 2),
        "rows": rows,
    }


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cand", default=str(V3 / "attack_driver.cpp"), help="Candidate .cpp or .exe or named bot")
    ap.add_argument("--opps", nargs="+", default=["ctl-astra", "ctl-neon", "neon", "opus"])
    ap.add_argument("--seed-start", type=int, default=3000)
    ap.add_argument("--seed-count", type=int, default=8)
    ap.add_argument("--seed-step", type=int, default=1)
    ap.add_argument("--workers", type=int, default=6)
    ap.add_argument("--steps", type=int, default=1200)
    ap.add_argument("--step-ms", type=int, default=10)
    ap.add_argument("--tag", default="run")
    ap.add_argument("--defines", nargs="*", default=[])
    ap.add_argument("--replays", action="store_true")
    args = ap.parse_args()

    extra_flags = [f"-D{d}" for d in args.defines]
    if args.cand in OPPONENTS:
        cand = ensure_opponent(args.cand)
    else:
        p = Path(args.cand)
        if p.suffix == ".exe" and p.is_file():
            cand = (args.tag, p.resolve())
        else:
            out = BIN_DIR / f"cand_{args.tag}.exe"
            cand = (args.tag, compile_bot(p.resolve(), out, extra_flags=extra_flags, force=True))

    seeds = [args.seed_start + i * args.seed_step for i in range(args.seed_count)]
    replay_dir = (LOG_DIR / f"replays_{args.tag}") if args.replays else None

    results = []
    tot_w = tot_d = tot_l = tot_gf = tot_ga = tot_g = 0
    for opp_name in args.opps:
        opp = ensure_opponent(opp_name)
        res = eval_vs_opponent(cand, opp, seeds, workers=args.workers, steps=args.steps,
                               step_ms=args.step_ms, replay_dir=replay_dir)
        results.append(res)
        tot_w += res["w"]; tot_d += res["d"]; tot_l += res["l"]
        tot_gf += res["gf"]; tot_ga += res["ga"]; tot_g += res["games"]
        print(
            f"vs {opp_name:10s} | W/D/L {res['w']:2d}/{res['d']:2d}/{res['l']:2d} "
            f"(pairs {res['pair_w']}/{res['pair_d']}/{res['pair_l']}) "
            f"| pts {res['pts_rate']*100:5.1f}% | GF:GA {res['gf']:3d}:{res['ga']:3d} "
            f"(GD {res['gd_per_game']:+6.2f}/g) | p99={res['p99_ms']:.2f}ms max={res['max_ms']:.2f}ms "
            f"faults={res['faults']} ({res['elapsed_s']:.1f}s)",
            flush=True,
        )

    if len(results) > 1:
        tot_pts = (tot_w + 0.5 * tot_d) / tot_g
        print(
            f"TOTAL ({len(results)} opps) | W/D/L {tot_w:2d}/{tot_d:2d}/{tot_l:2d} "
            f"| pts {tot_pts*100:5.1f}% | GF:GA {tot_gf:3d}:{tot_ga:3d} "
            f"(GD {(tot_gf-tot_ga)/tot_g:+6.2f}/g)",
            flush=True,
        )

    LOG_DIR.mkdir(parents=True, exist_ok=True)
    log_path = LOG_DIR / f"{args.tag}.json"
    log_path.write_text(json.dumps({
        "tag": args.tag,
        "cand": args.cand,
        "seeds": seeds,
        "results": results,
    }, indent=2), encoding="utf-8")
    print(f"Saved log to {log_path}", flush=True)


if __name__ == "__main__":
    main()
