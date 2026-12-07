"""v3/roster_build.py – Compile a candidate or opponent source with the repo's g++.

Usage:
  python v3/roster_build.py <source.cpp> [-o out.exe]

Uses .tools/w64devkit g++ when available, falls back to PATH.
Official-style flags, workspace soccer.hpp, cached by content hash in v3/_build_cache.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "v3"))
import roster as _roster


def main() -> int:
    ap = argparse.ArgumentParser(description="Compile a player source with official-style flags")
    ap.add_argument("source", type=Path)
    ap.add_argument("-o", "--out", type=Path, default=None)
    ap.add_argument("--hpp", type=Path, default=None,
                    help="soccer.hpp to compile against (default: auto)")
    a = ap.parse_args()

    src = a.source.resolve()
    if not src.is_file():
        print(f"Source not found: {src}", file=sys.stderr)
        return 1

    hpp = a.hpp.resolve() if a.hpp else _roster._soccer_hpp(src)
    if hpp is None or not hpp.is_file():
        print("soccer.hpp not found", file=sys.stderr)
        return 1

    cxx = _roster._compiler()
    flags = _roster._compile_flags()

    cache = ROOT / "v3" / "_build_cache"
    cache.mkdir(parents=True, exist_ok=True)
    key = hashlib.sha256(
        src.read_bytes() + hpp.read_bytes() + " ".join(flags).encode()
    ).hexdigest()[:16]
    suffix = ".exe" if os.name == "nt" else ""
    out = a.out.resolve() if a.out else (cache / f"{src.stem}-{key}{suffix}")

    if out.is_file():
        print(f"cached: {out}")
        return 0

    work = cache / f"_work_{key}"
    work.mkdir(parents=True, exist_ok=True)
    try:
        shutil.copy2(src, work / "player.cpp")
        shutil.copy2(hpp, work / "soccer.hpp")
        env = dict(os.environ)
        env["PATH"] = str(Path(cxx).resolve().parent) + os.pathsep + env.get("PATH", "")
        r = subprocess.run(
            [cxx, *flags, "player.cpp", "-o", f"player{suffix}"],
            cwd=work, capture_output=True, text=True,
            encoding="utf-8", errors="replace", env=env, timeout=300,
        )
        if r.returncode != 0 or not (work / f"player{suffix}").is_file():
            msg = (r.stderr or r.stdout).replace("player.cpp", src.name)
            print(f"compile failed ({src.name}):\n{msg[-3000:]}", file=sys.stderr)
            return 1
        shutil.copy2(work / f"player{suffix}", out)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    print(f"compiled: {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
