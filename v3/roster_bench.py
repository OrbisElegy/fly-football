"""v3/roster_bench.py – Run the full 21-opponent local tournament benchmark.

Usage (from repo root):
  python v3/roster_bench.py <candidate.cpp_or_exe> [options]

Options:
  --seeds FIRST COUNT      seed range (default: 14720 6)
  --opponents NAME...      subset of opponent names (default: all 21)
  --workers N              parallel arena games (default: auto, max 8)
  --out PATH               write JSON artifact here (default: v3/bench_<stem>.json)
  --no-cpu                 omit per-player CPU stats from output JSON
  --step-ms N              per-step CPU budget ms (default: 10)

Output JSON layout
------------------
{
  "meta": {
    "candidate", "candidate_sha256", "seeds", "games_per_opp",
    "timestamp", "arena", "opponent_hashes", "artifact_sha256"
  },
  "games": [
    { "opponent", "seed", "side",   # side 0=candidate is A-team, 1=candidate is B-team
      "gf", "ga", "digest",
      "candidate_players": [{name,max_ms,avg_ms,timeouts,invalid,faults,status}, ...],
      "opponent_players":  [...]    # omitted with --no-cpu
    }, ...
  ],
  "per_opponent": {
    <name>: { w, d, l, gf, ga, games, bt_rating, category,
              candidate_sha256, opponent_sha256_a, opponent_sha256_b }
  }
}
"""
from __future__ import annotations

import argparse
import concurrent.futures
import datetime
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path
from typing import Optional

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "v3"))
import roster as _roster

# ---------------------------------------------------------------------------
# Arena invocation – supports both workspace batch arena and kit single-game arena
# ---------------------------------------------------------------------------

def _ws_batch_available(arena: Path) -> bool:
    """True when this arena binary supports the 'batch' sub-command."""
    # workspace/arena.exe is the one with batch; kit/build/arena_soccer.exe is single-game only
    name = arena.name.lower()
    return "arena_soccer" not in name


def _run_single_game(
    arena: Path,
    bot_exes: list[Path],     # [A1, A2, B1, B2]
    bot_names: list[str],
    seed: int,
    first_kick: int,
    step_ms: int,
) -> Optional[dict]:
    """Run one game with the kit arena_soccer.exe single-game interface."""
    cmd = [str(arena)]
    for exe, name in zip(bot_exes, bot_names):
        cmd += ["--bot", str(exe), "--name", name]
    cmd += ["--seed", str(seed), "--first-kick", str(first_kick),
            "--step-ms", str(step_ms), "--sandbox", "none"]
    r = subprocess.run(cmd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    for ln in r.stdout.splitlines():
        ln = ln.strip()
        if ln.startswith("{"):
            try:
                return json.loads(ln)
            except ValueError:
                pass
    return None


def _run_ws_batch(
    arena: Path,
    entries: list[tuple[str, Path]],
    games: list[tuple[int, int, int, list[int]]],
    workers: int,
    step_ms: int,
) -> list[dict]:
    """
    Run many games via workspace arena batch interface.
    entries: [(name, exe), ...]
    games:   [(gid, seed, first_kick, [A1_idx, A2_idx, B1_idx, B2_idx]), ...]
    """
    lines: list[str] = []
    for i, (name, exe) in enumerate(entries):
        lines.append(f"BOT {i} {name} {exe}")
    for gid, seed, fk, seats in games:
        lines.append("GAME {} {} {} {}".format(
            gid, seed, fk, " ".join(str(s) for s in seats)))

    cmd = [str(arena), "batch",
           "--workers", str(workers),
           "--step-ms", str(step_ms),
           "--sandbox", "none"]
    r = subprocess.run(cmd, input="\n".join(lines) + "\n",
                       capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    results: list[dict] = []
    for ln in r.stdout.splitlines():
        ln = ln.strip()
        if ln.startswith("{"):
            try:
                results.append(json.loads(ln))
            except ValueError:
                pass
        elif ln:
            print("  [arena]", ln, flush=True)
    if r.returncode != 0:
        print(f"  arena exit {r.returncode}: {r.stderr[-800:]}", file=sys.stderr)
    return results


# ---------------------------------------------------------------------------
# Player-stats extraction helper
# ---------------------------------------------------------------------------

def _pstats(pl: dict) -> dict:
    return {
        "name":     pl.get("name", ""),
        "max_ms":   pl.get("max_ms", pl.get("max_step_ms", 0)),
        "avg_ms":   pl.get("avg_ms", 0),
        "timeouts": pl.get("timeouts", 0),
        "invalid":  pl.get("invalid", 0),
        "faults":   len(pl.get("faults", [])),
        "status":   pl.get("status", "ok"),
    }


# ---------------------------------------------------------------------------
# Per-opponent benchmark driver
# ---------------------------------------------------------------------------

def bench_opponent(
    candidate_exe: Path,
    candidate_name: str,
    opp: dict,
    seeds: list[int],
    arena: Path,
    workers: int,
    include_cpu: bool,
    step_ms: int,
) -> list[dict]:
    """
    Run candidate vs opp for each seed on both sides.
    Returns list of game result dicts.
    """
    opp_exe_a, opp_exe_b = _roster.resolve_opponent(opp)
    opp_name = opp["name"]
    same_exe = (opp_exe_a == opp_exe_b)

    use_batch = _ws_batch_available(arena)

    rows: list[dict] = []

    if use_batch:
        if same_exe:
            entries = [
                (candidate_name, candidate_exe),  # idx 0
                (opp_name,       opp_exe_a),       # idx 1
            ]
            def seat_list(side: int) -> list[int]:
                return [0, 0, 1, 1] if side == 0 else [1, 1, 0, 0]
        else:
            entries = [
                (candidate_name,        candidate_exe),  # idx 0
                (opp_name + "-a",       opp_exe_a),      # idx 1
                (opp_name + "-b",       opp_exe_b),      # idx 2
            ]
            def seat_list(side: int) -> list[int]:
                return [0, 0, 1, 2] if side == 0 else [1, 2, 0, 0]

        arena_games: list[tuple[int, int, int, list[int]]] = []
        gid_meta: dict[int, tuple[int, int]] = {}
        gid = 0
        for seed in seeds:
            for side in (0, 1):
                arena_games.append((gid, seed, 0, seat_list(side)))
                gid_meta[gid] = (seed, side)
                gid += 1

        raw = _run_ws_batch(arena, entries, arena_games, workers, step_ms)

        for g in raw:
            gid_val = g.get("id", -1)
            if gid_val not in gid_meta:
                continue
            seed, side = gid_meta[gid_val]
            score = g.get("score", [0, 0])
            gf, ga = (score[0], score[1]) if side == 0 else (score[1], score[0])
            row: dict = dict(opponent=opp_name, seed=seed, side=side,
                             gf=gf, ga=ga, digest=g.get("digest", ""))
            if include_cpu and "players" in g:
                pl = g["players"]
                c_idx = (0, 1) if side == 0 else (2, 3)
                o_idx = (2, 3) if side == 0 else (0, 1)
                row["candidate_players"] = [_pstats(pl[i]) for i in c_idx if i < len(pl)]
                row["opponent_players"]  = [_pstats(pl[i]) for i in o_idx if i < len(pl)]
            rows.append(row)

    else:
        # Single-game fallback: kit arena_soccer.exe
        jobs = [(seed, side) for seed in seeds for side in (0, 1)]

        def run_one(job: tuple[int, int]) -> Optional[dict]:
            seed, side = job
            if same_exe:
                bots = ([candidate_exe, candidate_exe, opp_exe_a, opp_exe_a] if side == 0
                        else [opp_exe_a, opp_exe_a, candidate_exe, candidate_exe])
                names = ([candidate_name, candidate_name, opp_name, opp_name] if side == 0
                         else [opp_name, opp_name, candidate_name, candidate_name])
            else:
                bots = ([candidate_exe, candidate_exe, opp_exe_a, opp_exe_b] if side == 0
                        else [opp_exe_a, opp_exe_b, candidate_exe, candidate_exe])
                names = ([candidate_name, candidate_name, opp_name + "-a", opp_name + "-b"] if side == 0
                         else [opp_name + "-a", opp_name + "-b", candidate_name, candidate_name])
            g = _run_single_game(arena, bots, names, seed, 0, step_ms)
            return (seed, side, g)

        wk = max(1, min(len(jobs), workers))
        with concurrent.futures.ThreadPoolExecutor(max_workers=wk) as ex:
            futures = list(ex.map(run_one, jobs))

        for seed, side, g in futures:
            if g is None:
                continue
            score = g.get("score", [0, 0])
            gf, ga = (score[0], score[1]) if side == 0 else (score[1], score[0])
            row = dict(opponent=opp_name, seed=seed, side=side,
                       gf=gf, ga=ga, digest=g.get("digest", ""))
            if include_cpu and "players" in g:
                pl = g["players"]
                c_idx = (0, 1) if side == 0 else (2, 3)
                o_idx = (2, 3) if side == 0 else (0, 1)
                row["candidate_players"] = [_pstats(pl[i]) for i in c_idx if i < len(pl)]
                row["opponent_players"]  = [_pstats(pl[i]) for i in o_idx if i < len(pl)]
            rows.append(row)

    return rows


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def main() -> int:
    ap = argparse.ArgumentParser(
        description="Run full 21-opponent tournament benchmark")
    ap.add_argument("candidate", type=Path)
    ap.add_argument("--seeds", type=int, nargs=2, default=[14720, 6],
                    metavar=("FIRST", "COUNT"))
    ap.add_argument("--opponents", nargs="+", default=None)
    ap.add_argument("--workers", type=int, default=0)
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument("--no-cpu", action="store_true")
    ap.add_argument("--step-ms", type=float, default=10.0)
    a = ap.parse_args()

    arena = _roster.arena_exe()
    seeds = list(range(a.seeds[0], a.seeds[0] + a.seeds[1]))
    n_games_per_opp = len(seeds) * 2

    # Resolve candidate
    cand_path = a.candidate.resolve()
    if not cand_path.is_file():
        print(f"Candidate not found: {cand_path}", file=sys.stderr)
        return 1
    is_src = cand_path.suffix.lower() in (".cpp", ".cc", ".cxx")
    if is_src:
        print(f"Compiling candidate: {cand_path.name} ...", flush=True)
        cand_exe = _roster.compile_source(cand_path)
    else:
        cand_exe = cand_path
    cand_sha = _roster.sha256_file(cand_path)
    cand_name = cand_path.stem

    # Select opponents
    if a.opponents:
        opps = []
        for name in a.opponents:
            if name not in _roster.OPPONENT_BY_NAME:
                print(f"Unknown opponent: {name}. Valid: "
                      + ", ".join(_roster.OPPONENT_BY_NAME), file=sys.stderr)
                return 1
            opps.append(_roster.OPPONENT_BY_NAME[name])
    else:
        opps = _roster.OPPONENTS

    workers = a.workers or max(1, min(n_games_per_opp, (os.cpu_count() or 4) // 2, 8))
    batch_mode = _ws_batch_available(arena)
    print(f"Candidate : {cand_name}  sha256={cand_sha[:12]}...", flush=True)
    print(f"Seeds     : {seeds[0]}..{seeds[-1]}  ({len(seeds)} seeds × 2 sides = {n_games_per_opp} games/opp)", flush=True)
    print(f"Opponents : {len(opps)}  total games ≈ {len(opps) * n_games_per_opp}", flush=True)
    print(f"Workers   : {workers}  arena={'batch' if batch_mode else 'single-game'}  {arena.name}", flush=True)

    # Pre-compile / pre-resolve all opponents
    print("Pre-resolving opponents ...", flush=True)
    opp_hashes: dict[str, dict] = {}
    resolved: dict[str, tuple[Path, Path]] = {}
    for opp in opps:
        try:
            exe_a, exe_b = _roster.resolve_opponent(opp)
            sha_a = _roster.sha256_file(exe_a)
            sha_b = _roster.sha256_file(exe_b)
            opp_hashes[opp["name"]] = {
                "sha256_a": sha_a, "sha256_b": sha_b, "same": sha_a == sha_b,
            }
            resolved[opp["name"]] = (exe_a, exe_b)
            print(f"  ok  {opp['name']}", flush=True)
        except (FileNotFoundError, RuntimeError) as e:
            print(f"  SKIP {opp['name']}: {e}", file=sys.stderr)

    all_games: list[dict] = []
    per_opponent: dict[str, dict] = {}

    for opp in opps:
        name = opp["name"]
        if name not in opp_hashes:
            continue
        rt_str = (f"{opp['bt_rating']:+.0f}" if opp["bt_rating"] is not None else "  n/a")
        print(f"  vs {name:<22} ({opp['category']:<12} BT {rt_str:>6}) ...",
              end=" ", flush=True)
        rows = bench_opponent(
            cand_exe, cand_name, opp, seeds, arena, workers,
            include_cpu=not a.no_cpu,
            step_ms=int(a.step_ms),
        )
        all_games.extend(rows)
        w = sum(r["gf"] > r["ga"] for r in rows)
        d = sum(r["gf"] == r["ga"] for r in rows)
        l = sum(r["gf"] < r["ga"] for r in rows)
        gf = sum(r["gf"] for r in rows)
        ga = sum(r["ga"] for r in rows)
        per_opponent[name] = dict(
            w=w, d=d, l=l, gf=gf, ga=ga, games=len(rows),
            bt_rating=opp["bt_rating"], category=opp["category"],
            candidate_sha256=cand_sha,
            opponent_sha256_a=opp_hashes[name]["sha256_a"],
            opponent_sha256_b=opp_hashes[name]["sha256_b"],
        )
        print(f"W/D/L {w}/{d}/{l}  {gf}:{ga}", flush=True)

    # Deterministic stable hash
    stable = json.dumps({
        "candidate_sha256": cand_sha,
        "opponent_hashes":  opp_hashes,
        "games": [
            {k: v for k, v in g.items()
             if k in ("opponent", "seed", "side", "gf", "ga", "digest")}
            for g in sorted(
                all_games,
                key=lambda x: (x["opponent"], x["seed"], x["side"]))
        ],
    }, sort_keys=True).encode()
    artifact_sha = hashlib.sha256(stable).hexdigest()

    artifact = dict(
        meta=dict(
            candidate=cand_name,
            candidate_sha256=cand_sha,
            seeds=seeds,
            games_per_opp=n_games_per_opp,
            timestamp=datetime.datetime.utcnow().isoformat() + "Z",
            arena=str(arena),
            batch_mode=batch_mode,
            opponent_hashes=opp_hashes,
            artifact_sha256=artifact_sha,
        ),
        games=all_games,
        per_opponent=per_opponent,
    )

    out_path = a.out or (ROOT / "v3" / f"bench_{cand_name}.json")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(artifact, indent=2), encoding="utf-8")
    print(f"\nArtifact : {out_path}")
    print(f"SHA-256  : {artifact_sha}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
