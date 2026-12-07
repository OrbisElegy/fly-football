"""Verify that the 512 cells embedded in bench/flywire_probe.cpp are exactly the
cells selected by bench/make_probe.py from the published FlyWire graph, and
recover their real FlyWire root IDs.

This is a provenance check, not a build step. It re-derives the selection from
the upstream data files and refuses to report IDs unless the regenerated edge
list matches the embedded one bit for bit.

    python scripts/recover_ids.py --data F:/fly-arcaea/data/flywire

Writes src/fly_cells.inc (root IDs, in dense order) on success.
"""
from __future__ import annotations

import argparse
import csv
import re
from pathlib import Path

import numpy as np
import pyarrow.parquet as pq

COMPLETENESS = "2025_Completeness_783.csv"
CONNECTIVITY = "2025_Connectivity_783.parquet"
SYNAPSE_SCALE = 0.275

# Engineered timing channels: (source root ID, output root ID), from
# flyarcaea/brain.py. These are the first 16 cells of the probe, in this order:
# the 8 sources first, then the 8 outputs.
CHANNELS = (
    (720575940622132545, 720575940628908548),
    (720575940625959667, 720575940626979621),
    (720575940621619627, 720575940606756030),
    (720575940624931888, 720575940618321364),
    (720575940622364854, 720575940616736198),
    (720575940620975696, 720575940624547622),
    (720575940612976497, 720575940632069583),
    (720575940631945815, 720575940629959759),
)

ROOT = Path(__file__).resolve().parents[1]
PROBE = ROOT / "bench" / "flywire_probe.cpp"


def parse_probe(path: Path) -> tuple[list[int], list[int], list[str]]:
    """Return the embedded offsets, edge targets and edge weight literals."""
    source = path.read_text(encoding="utf-8")
    offsets = [
        int(value)
        for value in re.search(r"constexpr int offsets\[\] = \{([^}]*)\}", source).group(1).split(",")
    ]
    block = source[source.index("constexpr Edge edges"):]
    targets, weights = [], []
    for target, weight in re.findall(r"\{(\d+),(-?[\d.]+)f\}", block):
        targets.append(int(target))
        weights.append(weight)
    return offsets, targets, weights


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--data", required=True, type=Path, help="directory holding the two FlyWire files")
    parser.add_argument("--out", type=Path, default=ROOT / "src" / "fly_cells.inc")
    args = parser.parse_args()

    data = args.data.resolve()
    with (data / COMPLETENESS).open(newline="", encoding="utf-8") as content:
        reader = csv.reader(content)
        next(reader)
        roots = [int(row[0]) for row in reader]
    index_by_id = {root: index for index, root in enumerate(roots)}
    id_by_index = dict(enumerate(roots))
    n_neurons = len(roots)

    table = pq.read_table(
        data / CONNECTIVITY,
        columns=["Presynaptic_Index", "Postsynaptic_Index", "Excitatory x Connectivity"],
    )
    sources = table.column(0).to_numpy().astype(np.int32)
    targets = table.column(1).to_numpy().astype(np.int32)
    weights = (table.column(2).to_numpy().astype(np.float32) * SYNAPSE_SCALE).astype(np.float32)
    del table

    starts = np.empty(n_neurons + 1, dtype=np.int64)
    starts[0] = 0
    np.cumsum(np.bincount(sources, minlength=n_neurons), out=starts[1:])
    order = np.argsort(sources, kind="stable")
    targets = targets[order]
    weights = weights[order]

    # --- the selection performed by bench/make_probe.py -------------------
    io_cells = [index_by_id[source] for source, _ in CHANNELS]
    io_cells += [index_by_id[output] for _, output in CHANNELS]
    io_set = set(io_cells)

    best: dict[int, float] = {}
    for cell in io_cells:
        begin, end = starts[cell], starts[cell + 1]
        for target, weight in zip(targets[begin:end], weights[begin:end]):
            target = int(target)
            if target in io_set:
                continue
            magnitude = abs(float(weight))
            if magnitude > best.get(target, -1.0):
                best[target] = magnitude
    ranked = sorted(best, key=lambda cell: (-best[cell], int(cell)))
    cells = io_cells + ranked[: 512 - len(io_cells)]
    index = {cell: position for position, cell in enumerate(cells)}

    # --- regenerate the embedded edge list --------------------------------
    regen_offsets = [0]
    regen_targets: list[int] = []
    regen_weights: list[np.float32] = []
    for cell in cells:
        for target, weight in zip(targets[starts[cell]:starts[cell + 1]], weights[starts[cell]:starts[cell + 1]]):
            target = int(target)
            if target in index:
                regen_targets.append(index[target])
                regen_weights.append(np.float32(weight))
        regen_offsets.append(len(regen_targets))

    probe_offsets, probe_targets, probe_weights = parse_probe(PROBE)

    print(f"neurons={n_neurons} cells={len(cells)} edges={len(regen_targets)}")
    mismatch = False
    if probe_offsets != regen_offsets:
        print("OFFSETS DIFFER")
        mismatch = True
    if probe_targets != regen_targets:
        differences = sum(a != b for a, b in zip(probe_targets, regen_targets)) + abs(
            len(probe_targets) - len(regen_targets)
        )
        print(f"TARGETS DIFFER on {differences} edges")
        mismatch = True
    weight_mismatches = sum(
        np.float32(float(a)).tobytes() != b.tobytes() for a, b in zip(probe_weights, regen_weights)
    )
    if weight_mismatches:
        print(f"WEIGHTS DIFFER on {weight_mismatches} edges")
        mismatch = True
    if mismatch:
        print("FAILED: embedded graph is not reproducible from the upstream data; not writing IDs")
        return 1

    print("OK: embedded graph reproduced exactly, root IDs are trustworthy")

    root_ids = [int(id_by_index[cell]) for cell in cells]
    assert len(set(root_ids)) == 512

    lines = [
        "// FlyWire v783 root IDs for the 512 cells embedded in fly.inc, in dense index order.",
        "// Verified against the published graph by scripts/recover_ids.py; do not edit.",
        "// Cells 0-7 are the channel source neurons, 8-15 the channel output neurons,",
        "// 16-511 the strongest in-neighbourhood of those 16.",
        "",
        "inline constexpr long long kFlyRootIds[512] = {",
    ]
    for offset in range(0, 512, 4):
        lines.append("    " + ", ".join(f"{value}LL" for value in root_ids[offset:offset + 4]) + ",")
    lines.append("};")
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print(f"wrote {args.out} ({args.out.stat().st_size} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
