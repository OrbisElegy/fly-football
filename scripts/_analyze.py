import re
from pathlib import Path
import numpy as np

src = Path("bench/flywire_probe.cpp").read_text()
offs = [int(v) for v in re.search(r'constexpr int offsets\[\] = \{([^}]*)\}', src).group(1).split(',')]
edge_src = src[src.index('constexpr Edge edges'):]
pairs = [(int(t), w) for t, w in re.findall(r'\{(\d+),(-?[\d.]+)f\}', edge_src)]
W = np.array([p[1] for p in pairs], dtype=np.float32)
T = np.array([p[0] for p in pairs])
print("edges:", len(pairs), "target range:", T.min(), T.max())
print("weight min/max:", float(W.min()), float(W.max()))

# find the quantum: gcd of values scaled
from math import gcd
scaled = [round(float(v)*1000) for v in W]
g = 0
for s in scaled: g = gcd(g, abs(int(s)))
print("gcd of value*1000 (milli-units):", g, "=> quantum", g/1000.0)

q = np.float32(g/1000.0)
units = np.rint(W.astype(np.float64)/(g/1000.0))
print("units range:", int(units.min()), int(units.max()))
recon = (units.astype(np.float32)*q).astype(np.float32)
bad = np.nonzero(recon.view(np.int32) != W.view(np.int32))[0]
print("float32 mul roundtrip mismatches:", len(bad), "of", len(W))
print("max abs err:", float(np.abs(recon.astype(np.float64)-W.astype(np.float64)).max()))
# alternative exact reconstruction: units * quantum via double then cast
recon2 = (units.astype(np.float64)*(g/1000.0)).astype(np.float32)
bad2 = np.nonzero(recon2.view(np.int32) != W.view(np.int32))[0]
print("double-mul roundtrip mismatches:", len(bad2))
print("sign: pos", int((W>0).sum()), "neg", int((W<0).sum()))
