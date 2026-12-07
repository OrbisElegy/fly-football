"""v3/roster_diag.py – Optional developer diagnostic: per-seed CPU stats, digest parity,
source subset selection, and four-process verification for Astra.

Usage:
  python v3/roster_diag.py <candidate.cpp_or_exe> [options]

Options:
  --opponents NAME...      subset of opponent names (default: astra only)
  --seeds FIRST COUNT      seed range (default: 14720 6)
  --workers N              parallel workers (default: auto)
  --out PATH               write diagnostic JSON (default: v3/diag_<stem>.json)
  --verify-digest          run each game twice and check digest parity
  --step-ms N              per-step CPU budget ms (default: 10)
  --per-seed               emit per-seed breakdown in output

Output JSON:
  {
    "meta":  { candidate, candidate_sha256, seeds, timestamp, artifact_sha256 },
    "runs":  [
      { opponent, seed, side, gf, ga, digest,
        per_seed_cpu: { max_ms, timeouts, faults },   # with --per-seed
        parity_ok: true/false                          # with --verify-digest
      }, ...
    ],
    "summary": { <opponent>: { w,d,l,gf,ga,digest_parity_ok,max_cpu_ms } }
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
import roster_bench as _bench


def _run_one_game(
    arena: Path,
    cand_exe: Path,
    cand_name: str,
    opp_exe_a: Path,
    opp_exe_b: Path,
    opp_name: str,
    seed: int,
    side: int,
    step_ms: int,
) -> Optional[dict]:
    """Run one game, return arena JSON dict."""
    same = opp_exe_a == opp_exe_b
    if side == 0:
        bots  = [cand_exe,  cand_exe,  opp_exe_a, opp_exe_b if not same else opp_exe_a]
        names = [cand_name, cand_name, opp_name + ("-a" if not same else ""),
                 opp_name + ("-b" if not same else "")]
    else:
        bots  = [opp_exe_a, opp_exe_b if not same else opp_exe_a, cand_exe,  cand_exe]
        names = [opp_name + ("-a" if not same else ""),
                 opp_name + ("-b" if not same else ""), cand_name, cand_name]

    # Use workspace batch arena if available; otherwise single-game kit arena
    if _bench._ws_batch_available(arena):
        entries = [(names[0], bots[0]), (names[1], bots[1]),
                   (names[2], bots[2]), (names[3], bots[3])]
        # De-dup to indices
        seen: dict[Path, int] = {}
        idx_entries: list[tuple[str, Path]] = []
        bot_indices: list[int] = []
        for name, exe in entries:
            if exe not in seen:
                seen[exe] = len(idx_entries)
                idx_entries.append((name, exe))
            bot_indices.append(seen[exe])
        games_list = [(0, seed, 0, bot_indices)]
        raw = _bench._run_ws_batch(arena, idx_entries, games_list, 1, step_ms)
        return raw[0] if raw else None
    else:
        return _bench._run_single_game(arena, bots, names, seed, 0, step_ms)


def main() -> int:
    ap = argparse.ArgumentParser(description="Diagnostic benchmark with per-seed CPU + digest parity")
    ap.add_argument("candidate", type=Path)
    ap.add_argument("--opponents", nargs="+", default=["astra"])
    ap.add_argument("--seeds", type=int, nargs=2, default=[14720, 6],
                    metavar=("FIRST", "COUNT"))
    ap.add_argument("--workers", type=int, default=0)
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument("--verify-digest", action="store_true",
                    help="Run each game twice, confirm identical digest")
    ap.add_argument("--per-seed", action="store_true",
                    help="Include per-seed CPU stats in output")
    ap.add_argument("--step-ms", type=float, default=10.0)
    a = ap.parse_args()

    arena = _roster.arena_exe()
    seeds = list(range(a.seeds[0], a.seeds[0] + a.seeds[1]))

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

    # Resolve opponents
    opps = []
    for name in a.opponents:
        if name not in _roster.OPPONENT_BY_NAME:
            print(f"Unknown opponent: {name}", file=sys.stderr)
            return 1
        opps.append(_roster.OPPONENT_BY_NAME[name])

    workers = a.workers or max(1, min(len(seeds) * 2, (os.cpu_count() or 4) // 2, 8))
    print(f"Diagnostic: {cand_name} vs {[o['name'] for o in opps]}", flush=True)
    print(f"Seeds: {seeds}  verify_digest={a.verify_digest}  per_seed={a.per_seed}", flush=True)

    all_runs: list[dict] = []
    summary: dict[str, dict] = {}

    for opp in opps:
        opp_name = opp["name"]
        opp_exe_a, opp_exe_b = _roster.resolve_opponent(opp)
        sha_a = _roster.sha256_file(opp_exe_a)
        sha_b = _roster.sha256_file(opp_exe_b)

        jobs = [(seed, side) for seed in seeds for side in (0, 1)]

        def run_job(job: tuple[int, int]) -> dict:
            seed, side = job
            g = _run_one_game(arena, cand_exe, cand_name,
                              opp_exe_a, opp_exe_b, opp_name,
                              seed, side, int(a.step_ms))
            if g is None:
                return dict(opponent=opp_name, seed=seed, side=side,
                            gf=0, ga=0, digest="", error="arena returned no result")

            score = g.get("score", [0, 0])
            gf, ga = (score[0], score[1]) if side == 0 else (score[1], score[0])
            row = dict(opponent=opp_name, seed=seed, side=side,
                       gf=gf, ga=ga, digest=g.get("digest", ""))

            if a.per_seed and "players" in g:
                pl = g["players"]
                c_idx = (0, 1) if side == 0 else (2, 3)
                max_ms = max((pl[i].get("max_ms", pl[i].get("max_step_ms", 0))
                              for i in c_idx if i < len(pl)), default=0)
                timeouts = sum(pl[i].get("timeouts", 0) for i in c_idx if i < len(pl))
                faults   = sum(len(pl[i].get("faults", [])) for i in c_idx if i < len(pl))
                row["per_seed_cpu"] = dict(max_ms=max_ms, timeouts=timeouts, faults=faults)

            if a.verify_digest:
                # Run the identical game again and compare digest
                g2 = _run_one_game(arena, cand_exe, cand_name,
                                   opp_exe_a, opp_exe_b, opp_name,
                                   seed, side, int(a.step_ms))
                d2 = g2.get("digest", "") if g2 else ""
                row["parity_ok"] = (d2 == row["digest"]) if d2 else False
                if not row["parity_ok"]:
                    print(f"  PARITY FAIL {opp_name} seed={seed} side={side}: "
                          f"{row['digest'][:8]} vs {d2[:8]}", file=sys.stderr)

            return row

        with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
            runs = list(ex.map(run_job, jobs))

        all_runs.extend(runs)

        w = sum(r["gf"] > r["ga"] for r in runs)
        d_cnt = sum(r["gf"] == r["ga"] for r in runs)
        l = sum(r["gf"] < r["ga"] for r in runs)
        gf = sum(r["gf"] for r in runs)
        ga = sum(r["ga"] for r in runs)
        parity_issues = sum(1 for r in runs
                            if a.verify_digest and not r.get("parity_ok", True))
        max_cpu = max((r.get("per_seed_cpu", {}).get("max_ms", 0)
                       for r in runs), default=0) if a.per_seed else None

        summary[opp_name] = dict(
            w=w, d=d_cnt, l=l, gf=gf, ga=ga, games=len(runs),
            bt_rating=opp["bt_rating"],
            opponent_sha256_a=sha_a,
            opponent_sha256_b=sha_b,
            digest_parity_issues=parity_issues if a.verify_digest else None,
            max_cpu_ms=max_cpu,
        )
        parity_str = f"  parity_issues={parity_issues}" if a.verify_digest else ""
        cpu_str    = f"  max_cpu={max_cpu:.2f}ms" if max_cpu is not None else ""
        print(f"  {opp_name}: W/D/L {w}/{d_cnt}/{l}  {gf}:{ga}{parity_str}{cpu_str}", flush=True)

    # Stable hash
    stable = json.dumps({
        "candidate_sha256": cand_sha,
        "runs": [
            {k: v for k, v in r.items()
             if k in ("opponent", "seed", "side", "gf", "ga", "digest")}
            for r in sorted(all_runs,
                            key=lambda x: (x["opponent"], x["seed"], x["side"]))
        ],
    }, sort_keys=True).encode()
    artifact_sha = hashlib.sha256(stable).hexdigest()

    artifact = dict(
        meta=dict(
            candidate=cand_name,
            candidate_sha256=cand_sha,
            seeds=seeds,
            timestamp=datetime.datetime.utcnow().isoformat() + "Z",
            verify_digest=a.verify_digest,
            per_seed=a.per_seed,
            artifact_sha256=artifact_sha,
        ),
        runs=all_runs,
        summary=summary,
    )

    out_path = a.out or (ROOT / "v3" / f"diag_{cand_name}.json")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(artifact, indent=2), encoding="utf-8")
    print(f"\nDiagnostic artifact : {out_path}")
    print(f"Artifact SHA-256    : {artifact_sha}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
