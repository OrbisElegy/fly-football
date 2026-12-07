"""Build a timing probe from the induced graph of the strongest neighbors of the 16 I/O cells."""
import sys
from pathlib import Path

import numpy as np

root = Path(sys.argv[1]).resolve()
sys.path.insert(0, str(root))
from flyarcaea.brain import load_brain

brain = load_brain(root / "data/flywire")
cells = list(map(int, [*brain._input_indices, *brain._output_indices]))
neighbors = {}
for cell in cells:
    start, end = brain._source_starts[cell:cell + 2]
    for target, weight in zip(brain._targets[start:end], brain._weights_mv[start:end]):
        if target not in cells:
            neighbors[target] = max(neighbors.get(target, 0), abs(weight))
cells.extend(sorted(neighbors, key=lambda i: (-float(neighbors[i]), int(i)))[:512-len(cells)])
index = {cell: i for i, cell in enumerate(cells)}
edges = []
offsets = [0]
for cell in cells:
    start, end = brain._source_starts[cell:cell + 2]
    for target, weight in zip(brain._targets[start:end], brain._weights_mv[start:end]):
        if target in index:
            edges.append(f"{{{index[target]},{str(np.float32(weight))}f}}")
    offsets.append(len(edges))

here = Path(__file__).resolve().parent
data = (f"constexpr int cell_count = {len(cells)};\n"
        + "constexpr int offsets[] = {" + ",".join(map(str, offsets)) + "};\n"
        + "struct Edge { int target; float weight; };\nconstexpr Edge edges[] = {\n"
        + ",\n".join(",".join(edges[i:i+12]) for i in range(0,len(edges),12)) + "\n};\n")
source = (here / "probe_template.cpp").read_text().replace("// EMBED_GRAPH", data)
print(f"cells={len(cells)} edges={len(edges)} chars={len(source)}")
if len(source) > 262144:
    raise ValueError("Source exceeds the arena limit")
(here / "flywire_probe.cpp").write_text(source, encoding="utf-8", newline="\n")
