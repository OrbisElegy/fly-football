import re, math, sys
rows = []
for l in open(sys.argv[1], encoding='utf-8', errors='replace'):
    m = re.search(r't(\d+) i(\d) b\((-?\d+),(-?\d+)\).*ours (-?\d+),(-?\d+) (-?[\d.]+) \| v1 (-?\d+),(-?\d+) (-?[\d.]+)', l)
    if m:
        rows.append(tuple(map(float, m.groups())))
print('kicks', len(rows))
for lo, hi in [(0, 4000), (4000, 8000), (8000, 12001)]:
    z = [r for r in rows if lo <= r[2] < hi]
    if not z: continue
    sp = lambda a, b: math.hypot(a, b)
    print((lo, hi), len(z), 'idx1', sum(r[1] == 1 for r in z),
          'back o/v', sum(r[4] < 0 for r in z), sum(r[7] < 0 for r in z),
          'soft o/v', sum(sp(r[4], r[5]) < 500 for r in z), sum(sp(r[7], r[8]) < 500 for r in z),
          'mean speed o/v', round(sum(sp(r[4], r[5]) for r in z) / len(z)), round(sum(sp(r[7], r[8]) for r in z) / len(z)),
          'mean kx o/v', round(sum(r[4] for r in z) / len(z)), round(sum(r[7] for r in z) / len(z)))
