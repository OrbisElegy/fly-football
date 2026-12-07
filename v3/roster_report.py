"""v3/roster_report.py – Print a human-readable matrix + BT summary from a bench artifact.

Usage:
  python v3/roster_report.py bench_<stem>.json [bench2.json ...]

Prints:
  - Per-opponent W/D/L table sorted by BT rating
  - Combined score-rate and net-goal summary
  - Deterministic JSON section with artifact hashes for parity checks
"""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "v3"))
import roster as _roster


def _load(path: Path) -> dict:
    return json.loads(path.read_text(encoding="utf-8"))


def _artifact_hash(artifact: dict) -> str:
    """Recompute the stable content hash and return it."""
    meta = artifact.get("meta", {})
    stable = json.dumps({
        "candidate_sha256": meta.get("candidate_sha256", ""),
        "opponent_hashes":  meta.get("opponent_hashes", {}),
        "games": [
            {k: v for k, v in g.items()
             if k in ("opponent", "seed", "side", "gf", "ga", "digest")}
            for g in sorted(
                artifact.get("games", []),
                key=lambda x: (x.get("opponent", ""), x.get("seed", 0), x.get("side", 0)))
        ],
    }, sort_keys=True).encode()
    return hashlib.sha256(stable).hexdigest()


def _category_order(cat: str) -> int:
    return {"learned": 0, "handwritten": 1, "ep8": 2, "ref": 3}.get(cat, 9)


def report(artifact: dict) -> None:
    meta = artifact.get("meta", {})
    per_opp = artifact.get("per_opponent", {})

    candidate = meta.get("candidate", "?")
    seeds = meta.get("seeds", [])
    gpo   = meta.get("games_per_opp", "?")
    ts    = meta.get("timestamp", "?")
    csha  = meta.get("candidate_sha256", "?")
    recorded_sha = meta.get("artifact_sha256", "?")
    computed_sha = _artifact_hash(artifact)
    parity = "OK" if recorded_sha == computed_sha else f"MISMATCH recorded={recorded_sha[:12]} computed={computed_sha[:12]}"

    print("=" * 72)
    print(f"Benchmark report: {candidate}")
    print(f"  Candidate SHA-256 : {csha}")
    print(f"  Seeds             : {seeds[0] if seeds else '?'}..{seeds[-1] if seeds else '?'}  ({len(seeds)} seeds × 2 sides = {gpo} games/opp)")
    print(f"  Timestamp         : {ts}")
    print(f"  Artifact SHA-256  : {recorded_sha}  [{parity}]")
    print("=" * 72)

    # Sort opponents: by category first, then by BT rating descending
    rows = list(per_opp.values())
    rows.sort(key=lambda r: (_category_order(r.get("category", "")),
                              -(r.get("bt_rating") or 0)))

    hdr = f"{'Opponent':<24} {'Cat':<12} {'BT':>7}  {'W':>4}{'D':>4}{'L':>4}  {'GF':>5}{'GA':>5}  {'Net':>6}  {'Pts%':>6}"
    print(hdr)
    print("-" * len(hdr))

    total_w = total_d = total_l = total_gf = total_ga = total_games = 0
    for r in rows:
        name = r.get("name", "?") if "name" in r else next(
            (k for k, v in per_opp.items() if v is r), "?")
        # backfill name from key
        for k, v in per_opp.items():
            if v is r:
                name = k
                break
        bt  = r.get("bt_rating")
        cat = r.get("category", "")
        w, d, l = r.get("w", 0), r.get("d", 0), r.get("l", 0)
        gf, ga  = r.get("gf", 0), r.get("ga", 0)
        n       = r.get("games", w + d + l)
        pts     = w + 0.5 * d
        pts_pct = 100.0 * pts / n if n else 0.0
        net     = gf - ga
        bt_str  = f"{bt:+.0f}" if bt is not None else "  n/a"
        print(f"{name:<24} {cat:<12} {bt_str:>7}  {w:>4}{d:>4}{l:>4}  {gf:>5}{ga:>5}  {net:>+6}  {pts_pct:>5.1f}%")
        total_w  += w
        total_d  += d
        total_l  += l
        total_gf += gf
        total_ga += ga
        total_games += n

    print("-" * len(hdr))
    total_pts = total_w + 0.5 * total_d
    total_pct = 100.0 * total_pts / total_games if total_games else 0.0
    print(f"{'TOTAL':<24} {'':<12} {'':>7}  {total_w:>4}{total_d:>4}{total_l:>4}  "
          f"{total_gf:>5}{total_ga:>5}  {total_gf - total_ga:>+6}  {total_pct:>5.1f}%")
    print(f"\nTotal games: {total_games}   Score-rate: {total_pct:.1f}%   "
          f"Net goals: {total_gf - total_ga:+d}")

    # CPU summary if present
    all_games = artifact.get("games", [])
    cand_max_ms = []
    for g in all_games:
        for pl in g.get("candidate_players", []):
            v = pl.get("max_ms", 0)
            if v:
                cand_max_ms.append(v)
    if cand_max_ms:
        print(f"\nCandidate CPU (step):  max {max(cand_max_ms):.3f} ms  "
              f"p99≈{sorted(cand_max_ms)[int(0.99 * len(cand_max_ms))]:.3f} ms  "
              f"over {len(cand_max_ms)} player-steps")

    print()


def main() -> int:
    if len(sys.argv) < 2:
        print(f"Usage: python {Path(__file__).name} bench_<stem>.json ...", file=sys.stderr)
        return 1
    for arg in sys.argv[1:]:
        p = Path(arg)
        if not p.is_file():
            # try v3/ relative path
            p2 = ROOT / "v3" / arg
            if p2.is_file():
                p = p2
            else:
                print(f"File not found: {arg}", file=sys.stderr)
                continue
        report(_load(p))
    return 0


if __name__ == "__main__":
    sys.exit(main())
