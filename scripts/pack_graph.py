"""Pack the FlyWire movement reservoir into src/fly.inc.

Reads the signed directed graph embedded in bench/flywire_probe.cpp (512 cells,
12824 synapses), verifies that every weight is an exact multiple of the source
graph's 0.275 mV synapse quantum, and writes:

    src/fly.inc           the circuit, packed to stay well under 120k characters
    src/fly_provenance.h  counts and connectivity statistics for the same graph

The packing is lossless. Each synapse becomes six lowercase hex digits: three
for the postsynaptic index and three for the signed synapse count in 12-bit two's
complement. Reconstructing a weight is exactly

    float(count) * 0.275f

in float32, which reproduces the original literal bit for bit for all 12824
synapses -- the script refuses to write anything if that stops being true.

    python scripts/pack_graph.py            # regenerate
    python scripts/pack_graph.py --check    # verify only, write nothing
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
PROBE = ROOT / "bench" / "flywire_probe.cpp"
TEMPLATE = Path(__file__).resolve().parent / "fly_template.inc"
OUT_CIRCUIT = ROOT / "src" / "fly.inc"
OUT_PROVENANCE = ROOT / "src" / "fly_provenance.h"

# The source graph builds every weight as an integer synapse count times this
# constant (flyarcaea/brain.py `_SYNAPSE_SCALE`).
QUANTUM = 0.275
CHAR_BUDGET = 120_000
CELLS = 512
SENSE_CELLS = 8   # cells 0-7:  channel source neurons
MOTOR_CELLS = 8   # cells 8-15: channel target neurons
WIDTH = 80        # FlyCircuit::WIDTH


class PackError(Exception):
    pass


def parse_probe(path: Path) -> tuple[list[int], np.ndarray, np.ndarray]:
    """Return (offsets, targets, weights) from the embedded probe graph."""
    source = path.read_text(encoding="utf-8")
    match = re.search(r"constexpr int offsets\[\] = \{([^}]*)\}", source)
    if not match:
        raise PackError(f"no offsets[] array in {path}")
    offsets = [int(value) for value in match.group(1).split(",")]

    block = source[source.index("constexpr Edge edges"):]
    pairs = re.findall(r"\{(\d+),(-?[\d.]+)f\}", block)
    if not pairs:
        raise PackError(f"no edges[] entries in {path}")
    targets = np.array([int(target) for target, _ in pairs], dtype=np.int64)
    weights = np.array([float(weight) for _, weight in pairs], dtype=np.float32)
    return offsets, targets, weights


def verify_and_encode(offsets: list[int], targets: np.ndarray, weights: np.ndarray) -> tuple[np.ndarray, str]:
    """Check the graph is what we expect and return (counts, packed hex)."""
    if len(offsets) != CELLS + 1:
        raise PackError(f"expected {CELLS + 1} offsets, found {len(offsets)}")
    if offsets[0] != 0 or offsets[-1] != len(targets):
        raise PackError("offset table does not span the edge array")
    if np.any(np.diff(offsets) < 0):
        raise PackError("offset table is not monotonic")
    if targets.min() < 0 or targets.max() >= CELLS:
        raise PackError("postsynaptic index out of range")

    # Integer synapse counts, and a bit-exact float32 round trip.
    counts = np.rint(weights.astype(np.float64) / QUANTUM)
    if counts.min() < -2048 or counts.max() > 2047:
        raise PackError("synapse count does not fit signed 12-bit")
    rebuilt = counts.astype(np.float32) * np.float32(QUANTUM)
    differs = np.nonzero(rebuilt.view(np.int32) != weights.view(np.int32))[0]
    if differs.size:
        first = int(differs[0])
        raise PackError(
            f"{differs.size} of {len(weights)} weights are not an exact multiple of "
            f"{QUANTUM} (first at index {first}: {weights[first]!r} vs {rebuilt[first]!r})"
        )

    packed = np.array([((target << 12) | (int(count) & 0xFFF)) for target, count in zip(targets, counts)],
                      dtype=np.int64)
    if np.any((packed >> 21) != 0):
        raise PackError("packed value needs more than 21 bits")
    hexed = "".join(f"{int(value):06x}" for value in packed)

    # Decode back from the text so the encoding itself is checked, not just the maths.
    for index in range(len(packed)):
        digits = hexed[6 * index:6 * index + 6]
        value = int(digits, 16)
        target = (value >> 12) & 0x1FF
        count = value & 0xFFF
        if count & 0x800:
            count -= 0x1000
        if target != int(targets[index]) or count != int(counts[index]):
            raise PackError(f"round trip failed at synapse {index}")
    return counts.astype(np.int32), hexed


def fnv1a32(text: str) -> int:
    value = 0x811C9DC5
    for byte in text.encode("ascii"):
        value = ((value ^ byte) * 0x01000193) & 0xFFFFFFFF
    return value


def statistics(offsets: list[int], targets: np.ndarray, counts: np.ndarray, hexed: str) -> dict:
    out_degree = np.diff(np.asarray(offsets, dtype=np.int64))
    in_degree = np.bincount(targets, minlength=CELLS)
    sources = np.repeat(np.arange(CELLS, dtype=np.int64), out_degree)
    return {
        "cells": CELLS,
        "synapses": len(targets),
        "packed_chars": len(hexed),
        "positive": int((counts > 0).sum()),
        "negative": int((counts < 0).sum()),
        "excitatory": int(counts[counts > 0].sum()),
        "inhibitory": int(-counts[counts < 0].sum()),
        "count_min": int(counts.min()),
        "count_max": int(counts.max()),
        "count_abs_max": int(np.abs(counts).max()),
        "out_degree_min": int(out_degree.min()),
        "out_degree_max": int(out_degree.max()),
        "out_degree_mean": float(out_degree.mean()),
        "in_degree_min": int(in_degree.min()),
        "in_degree_max": int(in_degree.max()),
        "in_degree_mean": float(in_degree.mean()),
        "isolated_cells": int((in_degree == 0).sum() + (out_degree == 0).sum()),
        "self_loops": int((sources == targets).sum()),
        "duplicate_pairs": int(len(targets) - len(set(zip(sources.tolist(), targets.tolist())))),
        "cells_source_only": int(((out_degree > 0) & (in_degree == 0)).sum()),
        "cells_sink_only": int(((out_degree == 0) & (in_degree > 0)).sum()),
        "fnv1a32": fnv1a32(hexed),
        "density": float(len(targets) / (CELLS * CELLS)),
    }


def format_array(name: str, kind: str, values: list[int] | list[str], per_line: int, indent: str = "    ") -> str:
    lines = []
    for start in range(0, len(values), per_line):
        lines.append(indent + ", ".join(values[start:start + per_line]) + ",")
    return f"inline constexpr {kind} {name}[] = {{\n" + "\n".join(lines) + "\n};\n"


def build_graph_block(offsets: list[int], hexed: str, stats: dict) -> str:
    per_line = 12
    hex_lines = []
    for start in range(0, len(hexed), 6 * per_line):
        chunk = hexed[start:start + 6 * per_line]
        pieces = [chunk[i:i + 6] for i in range(0, len(chunk), 6)]
        hex_lines.append('    "' + "".join(pieces) + '"')
    packed = (
        "// Packed synapses, six lowercase hex digits each, {per} per line.\n"
        "//   digits 0-2  postsynaptic cell index, 0..{cellmax}\n"
        "//   digits 3-5  signed synapse count, 12-bit two's complement\n"
        "// Read left to right; this is the concatenation of every entry.\n"
        "inline constexpr char kPackedSynapses[] =\n"
    ).format(per=per_line, cellmax=CELLS - 1)
    packed += "\n".join(hex_lines) + ";\n"

    body = []
    body.append(f"inline constexpr int kCells = {stats['cells']};")
    body.append(f"inline constexpr int kSynapses = {stats['synapses']};")
    body.append(f"inline constexpr float kMvPerSynapse = {QUANTUM}f;")
    body.append("")
    body.append("// Out-degree per cell, in dense index order; the prefix sum is the CSR offset table.")
    body.append(format_array("kOutDegree", "std::uint16_t",
                             [str(value) for value in np.diff(np.asarray(offsets)).tolist()], 16))
    body.append(packed)
    body.append(f"inline constexpr int kPackedLength = int(sizeof(kPackedSynapses) - 1);")
    body.append(f"static_assert(kPackedLength == 6 * kSynapses, \"packed synapse table has the wrong length\");")
    return "\n".join(body)


def build_provenance(stats: dict, probe_rel: str) -> str:
    return f"""// Provenance for the FlyWire movement reservoir in fly.inc.
// Generated by scripts/pack_graph.py; do not edit.
//
// Source graph
//   {probe_rel}
//   FlyWire v783 (Eon release, revision 72b04ce1436cd2a6d864bfac7d278e3a168a6d4a).
//   bench/make_probe.py selects the 512 cells from the published connectome:
//   the 8 source and 8 target neurons of the graph's timing channels, then the
//   496 cells with the strongest incoming synapse from that set. The selection
//   is rederived from the upstream data files and checked in scripts/recover_ids.py,
//   which refuses to emit root IDs unless the regenerated edge list matches the
//   embedded one exactly.
//
// Cell order
//   0-7     channel source neurons (drive cells for the reservoir)
//   8-15    channel target neurons
//   16-511  strongest outgoing neighbours of the sixteen cells above
//
// Weight model
//   Every weight is an integer synapse count times {QUANTUM} mV, the constant the
//   source graph uses. The packed table stores the integer count, so weights are
//   reproduced exactly as float(count) * {QUANTUM}f in float32. No rounding.
//
// Connectivity counts
//   cells                     {stats['cells']}
//   synapses                  {stats['synapses']}
//   excitatory synapses       {stats['positive']}  ({stats['excitatory']} unit counts)
//   inhibitory synapses       {stats['negative']}  ({stats['inhibitory']} unit counts)
//   signed count range        [{stats['count_min']}, {stats['count_max']}]
//   out-degree min/mean/max   {stats['out_degree_min']} / {stats['out_degree_mean']:.3f} / {stats['out_degree_max']}
//   in-degree  min/mean/max   {stats['in_degree_min']} / {stats['in_degree_mean']:.3f} / {stats['in_degree_max']}
//   self loops                {stats['self_loops']}
//   duplicate source-target   {stats['duplicate_pairs']}
//   source-only cells         {stats['cells_source_only']}
//   sink-only cells           {stats['cells_sink_only']}
//   graph density             {stats['density']:.6f}
//   packed table length       {stats['packed_chars']} hex chars
//   packed table FNV-1a 32    {stats['fnv1a32']:#010x}
//
// Integer counts, not float weights, are the stored truth: fly.inc can be
// re-derived from them alone, and the FNV-1a hash above identifies the exact
// table without needing the connectome on disk.
//
// Reservoir wiring added on top of the anatomy (see fly.inc)
//   drive cells 0-7      channel sources, driven directly by x[0..7]
//   projected cells      {32} cells chosen by hashed rank from 16..511, each driven by a
//                        fixed hash-derived mix of all 16 inputs
//   readout              {WIDTH} features: the 16 anatomical cells individually, 62 pooled
//                        means over cells 16..511, and two whole-cell statistics
//   leak                 0.5 per step
//
// FLY_SHUFFLE
//   Define FLY_SHUFFLE to rewire the reservoir as a topology control. The
//   postsynaptic endpoints are permuted across the edge list, which preserves
//   every cell's exact in-degree, every cell's exact out-degree, and the signed
//   count attached to each source slot. Only the source-to-target pairing is
//   destroyed. Compare a game with and without it to separate anatomy from
//   whatever the reservoir adds by being a nonlinear recurrent system at all.

#ifndef FLY_PROVENANCE_H_
#define FLY_PROVENANCE_H_

#include <cstdint>

namespace fly {{

inline constexpr int kProvenanceCells = {stats['cells']};
inline constexpr int kProvenanceSynapses = {stats['synapses']};
inline constexpr int kProvenanceExcitatory = {stats['positive']};
inline constexpr int kProvenanceInhibitory = {stats['negative']};
inline constexpr int kProvenanceSelfLoops = {stats['self_loops']};
inline constexpr int kProvenanceSinkOnlyCells = {stats['cells_sink_only']};
inline constexpr std::uint32_t kProvenancePackedHash = {stats['fnv1a32']:#010x}u;

}}  // namespace fly

// The real FlyWire v783 root ID of every cell, in dense index order.
#include "fly_cells.inc"

#endif  // FLY_PROVENANCE_H_
"""


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="verify only, write nothing")
    args = parser.parse_args()

    try:
        offsets, targets, weights = parse_probe(PROBE)
        counts, hexed = verify_and_encode(offsets, targets, weights)
    except PackError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    stats = statistics(offsets, targets, counts, hexed)
    graph_block = build_graph_block(offsets, hexed, stats)

    template = TEMPLATE.read_text(encoding="utf-8")
    if "// EMBED_GRAPH" not in template:
        print("error: template has no // EMBED_GRAPH marker", file=sys.stderr)
        return 1
    # Literal tokens only: the template is C++, full of braces that .format() would eat.
    for token, value in (
        ("{CELLS}", stats["cells"]),
        ("{SYNAPSES}", stats["synapses"]),
        ("{OTHER}", stats["cells"] - SENSE_CELLS - MOTOR_CELLS),
        ("{QUANTUM}", QUANTUM),
    ):
        template = template.replace(token, str(value))
    source = template.replace("// EMBED_GRAPH", graph_block)

    print(f"cells={stats['cells']} synapses={stats['synapses']} "
          f"excitatory={stats['positive']} inhibitory={stats['negative']}")
    print(f"packed={stats['packed_chars']} hex chars, source={len(source)} chars "
          f"(budget {CHAR_BUDGET})")
    if len(source) > CHAR_BUDGET:
        print(f"error: {len(source)} characters exceeds the {CHAR_BUDGET} budget", file=sys.stderr)
        return 1

    if args.check:
        print("check only: nothing written")
        return 0

    OUT_CIRCUIT.parent.mkdir(parents=True, exist_ok=True)
    OUT_CIRCUIT.write_text(source, encoding="utf-8", newline="\n")
    OUT_PROVENANCE.write_text(
        build_provenance(stats, PROBE.relative_to(ROOT).as_posix()),
        encoding="utf-8", newline="\n",
    )
    print(f"wrote {OUT_CIRCUIT.relative_to(ROOT)} ({len(source)} chars)")
    print(f"wrote {OUT_PROVENANCE.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
