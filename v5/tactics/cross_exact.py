"""Replay the compiled release header and check all branches against the tuned prototype."""
from pathlib import Path
import subprocess

here = Path(__file__).resolve().parent
root = here.parents[1]
out = root / "runs/v5/tactics/cross"
entry = (out / "entry.cpp").read_text(encoding="utf8")
entry = entry.replace((here / "cross_test.hpp").read_text(), (here / "flank_support.hpp").read_text())
entry = entry.replace("CrossKeeper keep_cross{}", "FlankSupport keep_cross{}")
entry = entry.replace("keep_cross.route(f,option,front_x,spread,rear_x,rear_y)", "keep_cross.route(f,option)")
(out / "release_entry.cpp").write_bytes(entry.encode())
runner = (out / "harness.cpp").read_text().replace('#include "entry.cpp"', '#include "release_entry.cpp"')
source = out / "release.cpp"
source.write_text(runner)
exe = out / "release.exe"
subprocess.run([root / ".tools/w64devkit/bin/g++.exe", "-std=c++17", "-O2",
                "-I" + str(root / "kit"), "-I" + str(out), "-I" + str(root / "v4"),
                source, "-o", exe], check=True)
for group in ("dev", "hold", "v4", "other"):
    observed = subprocess.check_output([exe, out / (group + ".list"), out / "best.cfg"],
                                       cwd=root, stderr=subprocess.DEVNULL).decode().splitlines()
    expected = (out / (group + ".txt")).read_text().splitlines()
    if observed != expected:
        raise RuntimeError(f"{group}: release differs from prototype")
    print(group, len(observed), "identical")
