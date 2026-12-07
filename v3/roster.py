"""v3/roster.py – Canonical opponent roster for local tournament benchmarking.

21 final opponents from soccer-train/results/对阵矩阵.csv:
  - 3 refs (baseline / midfield / sparring)
  - 9 learned bots from soccer-train/bots/
  - 3 handwritten control bots from soccer-train/control/
  - 6 actual EP8 finalist team pairs (two distinct executables per team)

Each entry exposes:
  name        – short key matching 对阵矩阵.csv header
  label       – human-readable display name
  category    – "ref" | "learned" | "handwritten" | "ep8"
  bt_rating   – official BT rating from 榜单.json (float, None if unavailable)
  src_a       – Path to first agent's .cpp  (None for pre-built ref bots)
  src_b       – Path to second agent's .cpp (None when src_a serves both seats)
  pre_exe_a   – Path to pre-built .exe for seat A (refs only)
  pre_exe_b   – Path to pre-built .exe for seat B (refs only, same as pre_exe_a)

For non-EP8, non-ref opponents both seats use the same .cpp (src_a == src_b).
For EP8 teams each seat has its own source file (src_a != src_b).
"""
from __future__ import annotations

import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Optional

ROOT = Path(__file__).resolve().parents[1]
_EP8_BOTS  = ROOT / "meow-ai-arena/soccer/bots/half2"
_ST_BOTS   = ROOT / "meow-ai-arena/soccer-train/bots"
_ST_CTL    = ROOT / "meow-ai-arena/soccer-train/control"
_WS        = ROOT / "meow-ai-arena/soccer-train/workspace"
_KIT       = ROOT / "kit"
_KIT_BUILD = _KIT / "build"

# ---------------------------------------------------------------------------
# BT ratings from 榜单.json (point estimates)
# ---------------------------------------------------------------------------
def _load_ratings() -> dict[str, float]:
    p = ROOT / "meow-ai-arena/soccer-train/results/榜单.json"
    if not p.is_file():
        return {}
    try:
        data = json.loads(p.read_text(encoding="utf-8"))
        return {k: float(v["rating"]) for k, v in data.get("ratings", {}).items()
                if v and v.get("rating") is not None}
    except Exception:
        return {}

_RATINGS: dict[str, float] = _load_ratings()

# ---------------------------------------------------------------------------
# Opponent table (order matches 对阵矩阵.csv header)
# ---------------------------------------------------------------------------
def _ep8(team: str, a: str, b: str) -> dict:
    """Entry for an EP8 finalist team pair."""
    return dict(
        name=f"ep8-{team}",
        label=f"EP8 {team}",
        category="ep8",
        bt_rating=_RATINGS.get(f"ep8-{team}"),
        src_a=_EP8_BOTS / a,
        src_b=_EP8_BOTS / b,
        pre_exe_a=None,
        pre_exe_b=None,
    )

def _learned(name: str, dir_name: str, label: str = "") -> dict:
    return dict(
        name=name,
        label=label or name,
        category="learned",
        bt_rating=_RATINGS.get(name),
        src_a=_ST_BOTS / dir_name / "player.cpp",
        src_b=None,
        pre_exe_a=None,
        pre_exe_b=None,
    )

def _handwritten(name: str, dir_name: str, label: str = "") -> dict:
    return dict(
        name=name,
        label=label or name,
        category="handwritten",
        bt_rating=_RATINGS.get(name),
        src_a=_ST_CTL / dir_name / "player.cpp",
        src_b=None,
        pre_exe_a=None,
        pre_exe_b=None,
    )

def _ref(name: str, bot_key: str, label: str = "") -> dict:
    """Pre-built referee bots (baseline / midfield / sparring)."""
    # workspace bots directory takes precedence; kit build is fallback
    ws_exe  = _WS / "bots" / f"{bot_key}.exe"
    kit_exe = _KIT_BUILD / f"{bot_key}.exe"
    exe = ws_exe if ws_exe.is_file() else kit_exe
    return dict(
        name=f"ref-{name}",
        label=f"ref-{name}",
        category="ref",
        bt_rating=_RATINGS.get(f"ref-{name}"),
        src_a=None,
        src_b=None,
        pre_exe_a=exe,
        pre_exe_b=exe,
    )

OPPONENTS: list[dict] = [
    # --- 9 learned bots ---
    _learned("astra",     "gpt-6.2-astra",          "Astra (gpt-6.2)"),
    _learned("neon",      "gemini-4-neon",           "Neon (gemini-4)"),
    _learned("opus",      "claude-opus-5.5",         "Opus (claude-opus-5.5)"),
    _learned("qwen",      "qwen4-max-preview",       "Qwen (qwen4-max)"),
    _learned("minimax",   "minimax-m4",              "MiniMax (m4)"),
    _learned("deepseek",  "deepseek-v4.1-flash",     "DeepSeek (v4.1-flash)"),
    _learned("kimi",      "kimi-k3.1-pro",           "Kimi (k3.1-pro)"),
    _learned("glm",       "glm-5.4",                 "GLM (5.4)"),
    _learned("doubao",    "doubao-seed-evolving",    "Doubao (seed-evolving)"),
    # --- 3 handwritten control bots ---
    _handwritten("ctl-astra",    "gpt-6.2-astra",   "ctl-Astra"),
    _handwritten("ctl-neon",     "gemini-4-neon",    "ctl-Neon"),
    _handwritten("ctl-deepseek", "deepseek-v4.1-flash", "ctl-DeepSeek"),
    # --- 3 refs ---
    _ref("sparring",  "sparring",  "ref-sparring"),
    _ref("midfield",  "midfield",  "ref-midfield"),
    _ref("baseline",  "baseline",  "ref-baseline"),
    # --- 6 EP8 finalist team pairs ---
    # team1: Grok (a) + Hunyuan (b)
    _ep8("team1", "team1_a.cpp", "team1_b.cpp"),
    # team2: Kimi (a) + Step (b)
    _ep8("team2", "team2_a.cpp", "team2_b.cpp"),
    # team3: Gemini (a) + Doubao (b, no partner → uses own player)
    _ep8("team3", "team3_a.cpp", "team3_b.cpp"),
    # team4: Astra (a) + Terra (b)
    _ep8("team4", "team4_a.cpp", "team4_b.cpp"),
    # team5: Opus (a, no partner → uses own) + GLM (b)
    _ep8("team5", "team5_a.cpp", "team5_b.cpp"),
    # team6: DeepSeek (a) + Haiku (b)
    _ep8("team6", "team6_a.cpp", "team6_b.cpp"),
]

# Fast lookup by name
OPPONENT_BY_NAME: dict[str, dict] = {o["name"]: o for o in OPPONENTS}


# ---------------------------------------------------------------------------
# Arena executable resolution
# ---------------------------------------------------------------------------
def arena_exe() -> Path:
    """Return the arena executable to use, preferring the workspace build."""
    ws_arena = _WS / "arena.exe"
    kit_arena = _KIT_BUILD / "arena_soccer.exe"
    if ws_arena.is_file():
        return ws_arena
    if kit_arena.is_file():
        return kit_arena
    raise FileNotFoundError(
        f"arena executable not found at {ws_arena} or {kit_arena}.\n"
        "Run:  python meow-ai-arena/soccer-train/workspace/build.py player.cpp\n"
        "  or:  cd kit && python build.py --init"
    )


# ---------------------------------------------------------------------------
# Source hashing
# ---------------------------------------------------------------------------
def sha256_file(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


# ---------------------------------------------------------------------------
# Compilation cache
# ---------------------------------------------------------------------------
_BUILD_CACHE = ROOT / "v3" / "_build_cache"

def _compiler() -> str:
    cxx = os.environ.get("CXX")
    if cxx and (shutil.which(cxx) or Path(cxx).is_file()):
        return cxx
    for name in ("g++", "clang++"):
        p = shutil.which(name)
        if p:
            return p
    for base in [ROOT, ROOT.parent]:
        guess = base / ".tools/w64devkit/bin/g++.exe"
        if guess.is_file():
            return str(guess)
    for guess in (
        Path("C:/w64devkit/bin/g++.exe"),
        Path("C:/msys64/ucrt64/bin/g++.exe"),
        Path("C:/msys64/mingw64/bin/g++.exe"),
    ):
        if guess.is_file():
            return str(guess)
    raise RuntimeError("No C++ compiler found. Set CXX or add g++ to PATH.")


_COMPILE_FLAGS_WIN = ["-std=c++17", "-O2", "-static", "-Wl,--stack,67108864"]
_COMPILE_FLAGS_LIN = ["-std=c++17", "-O2", "-pthread", "-Wl,-z,stack-size=67108864"]

def _compile_flags() -> list[str]:
    return _COMPILE_FLAGS_WIN if os.name == "nt" else _COMPILE_FLAGS_LIN


def _soccer_hpp(src: Path) -> Optional[Path]:
    """Find the soccer.hpp appropriate for a source file."""
    # workspace sources → workspace soccer.hpp; kit or v3 sources → kit soccer.hpp
    ws_hpp = _WS / "soccer.hpp"
    kit_hpp = _KIT / "soccer.hpp"
    if str(src).startswith(str(_WS)) or str(src).startswith(str(_EP8_BOTS)):
        return ws_hpp if ws_hpp.is_file() else kit_hpp
    return kit_hpp if kit_hpp.is_file() else (ws_hpp if ws_hpp.is_file() else None)


def compile_source(src: Path, *, quiet: bool = False) -> Path:
    """Compile a .cpp file and return the exe path; result is cached by content hash."""
    _BUILD_CACHE.mkdir(parents=True, exist_ok=True)
    hpp = _soccer_hpp(src)
    hpp_bytes = hpp.read_bytes() if hpp else b""
    src_bytes = src.read_bytes()
    flags = _compile_flags()
    cache_key = hashlib.sha256(
        src_bytes + hpp_bytes + " ".join(flags).encode()
    ).hexdigest()[:16]
    suffix = ".exe" if os.name == "nt" else ""
    cached = _BUILD_CACHE / f"{src.stem}-{cache_key}{suffix}"
    if cached.is_file():
        return cached
    cxx = _compiler()
    work = _BUILD_CACHE / f"_work_{cache_key}"
    work.mkdir(parents=True, exist_ok=True)
    try:
        (work / "player.cpp").write_bytes(src_bytes)
        if hpp:
            (work / "soccer.hpp").write_bytes(hpp_bytes)
        env = dict(os.environ)
        env["PATH"] = str(Path(cxx).resolve().parent) + os.pathsep + env.get("PATH", "")
        r = subprocess.run(
            [cxx, *flags, "player.cpp", f"-o", f"player{suffix}"],
            cwd=work, capture_output=True, text=True, encoding="utf-8",
            errors="replace", env=env, timeout=180,
        )
        if r.returncode != 0 or not (work / f"player{suffix}").is_file():
            msg = (r.stderr or r.stdout).replace("player.cpp", str(src))
            raise RuntimeError(f"Compile failed ({src.name}):\n{msg[-3000:]}")
        shutil.copy2(work / f"player{suffix}", cached)
        if not quiet:
            print(f"  compiled {src.name} → {cached.name}", flush=True)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return cached


# ---------------------------------------------------------------------------
# Resolve an opponent entry to (exe_a, exe_b) pair
# ---------------------------------------------------------------------------
def resolve_opponent(opp: dict) -> tuple[Path, Path]:
    """Return (exe_A_seat, exe_B_seat) for an opponent entry."""
    if opp["category"] == "ref":
        exe = opp["pre_exe_a"]
        if not exe or not exe.is_file():
            raise FileNotFoundError(
                f"Pre-built bot not found: {exe}\n"
                "Run: python meow-ai-arena/soccer-train/build_engine.py  "
                "(or kit/build.py --init)"
            )
        return exe, exe
    src_a: Path = opp["src_a"]
    if not src_a.is_file():
        raise FileNotFoundError(f"Source not found: {src_a}")
    exe_a = compile_source(src_a)
    if opp["src_b"] is None:
        return exe_a, exe_a
    src_b: Path = opp["src_b"]
    if not src_b.is_file():
        raise FileNotFoundError(f"Source not found: {src_b}")
    exe_b = compile_source(src_b)
    return exe_a, exe_b


# ---------------------------------------------------------------------------
# CLI helper: list opponents
# ---------------------------------------------------------------------------
if __name__ == "__main__":
    ratings = _load_ratings()
    print(f"{'#':<3} {'name':<20} {'category':<12} {'bt_rating':>9}  src_a")
    for i, o in enumerate(OPPONENTS, 1):
        rt = f"{o['bt_rating']:+.0f}" if o["bt_rating"] is not None else "   n/a"
        sa = str(o["src_a"].relative_to(ROOT)) if o["src_a"] else f"<pre-built> {o['pre_exe_a'].name if o['pre_exe_a'] else '?'}"
        print(f"{i:<3} {o['name']:<20} {o['category']:<12} {rt:>9}  {sa}")
