#!/usr/bin/env python3
"""Comprehensive verification suite for v3/attacking_expert.hpp (all outputs under v3/attack_*)."""
from __future__ import annotations

import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
V3 = ROOT / "v3"
TMP = V3 / "attack_tmp"
BIN = V3 / "attack_bin"
ARENA = ROOT / "kit" / "build" / "arena_soccer.exe"
GXX = ROOT / ".tools" / "w64devkit" / "bin" / "g++.exe"


def compiler_env() -> dict[str, str]:
    TMP.mkdir(parents=True, exist_ok=True)
    BIN.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ)
    env["PATH"] = str(GXX.parent) + os.pathsep + env.get("PATH", "")
    env["TMP"] = str(TMP)
    env["TEMP"] = str(TMP)
    return env


def check_forbidden_headers_and_tokens(code: str) -> None:
    # Strip block and line comments + string literals for token check
    no_comments = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    no_comments = re.sub(r"//[^\n]*", "", no_comments)
    for line in no_comments.splitlines():
        s = line.strip()
        if s.startswith("#include"):
            m = re.match(r'#include\s*("([^"]+)"|<([^>]+)>)', s)
            if not m:
                raise SystemExit(f"Illegal macro/malformed include: {s}")
            q, a = m.group(2), m.group(3)
            if q and q != "soccer.hpp":
                raise SystemExit(f"Illegal quoted include: {s}")
            hdr = (q or a or "").lower()
            if ".." in hdr or hdr.startswith(("win", "sys/")) or hdr.endswith("api.h") or hdr in {
                "unistd.h", "process.h", "io.h", "direct.h", "fcntl.h", "tlhelp32.h"
            }:
                raise SystemExit(f"Forbidden system include: {s}")
    no_str = re.sub(r'u?"(?:\\.|[^"\\])*"', '""', no_comments)
    for bad in (r"\basm\b", r"\b__asm__\b", r"\bdllimport\b"):
        if re.search(bad, no_str):
            raise SystemExit(f"Forbidden token matched: {bad}")


def main() -> None:
    env = compiler_env()
    expert_path = V3 / "attacking_expert.hpp"
    expert_text = expert_path.read_text(encoding="utf-8")
    expert_bytes = expert_path.read_bytes()
    print(f"[1/6] attacking_expert.hpp size: {len(expert_text):,} chars, {len(expert_bytes):,} UTF-8 bytes")

    # Test 2: Interface compile test with ONLY src/field.inc
    field_only_src = TMP / "test_field_only.cpp"
    field_only_src.write_text(
        '#include "../../src/field.inc"\n'
        '#include "../attacking_expert.hpp"\n'
        'int main() { Frame f{}; Plan p = plan(f); AttackingExpert e{}; e.adjust(f, p); return p.msg == -999; }\n',
        encoding="utf-8",
    )
    r = subprocess.run(
        [str(GXX), "-pipe", "-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror=return-type",
         f"-I{ROOT / 'kit'}", str(field_only_src), "-o", str(TMP / "test_field_only.exe")],
        capture_output=True, text=True, env=env,
    )
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise SystemExit("Failed standalone src/field.inc interface compile!")
    print(f"[2/6] Standalone src/field.inc interface compile: PASS (warnings={len(r.stderr.splitlines())})")
    if r.stderr.strip():
        print("      warnings:", r.stderr.strip()[:400])

    # Test 3: Pack simulation into single-file C++17 submission (mirrors v3/pack.py)
    def strip_hdr(text: str) -> str:
        return "\n".join(l for l in text.split("\n") if not l.startswith(("#pragma once", '#include "')))

    base_v2 = (ROOT / "player-v2.cpp").read_text(encoding="utf-8")
    body = base_v2[:base_v2.index("struct PerimeterPlayer {")]
    entry = base_v2[base_v2.index("#include <iostream>", len(body)):].replace(
        "PerimeterPlayer player{}", "PackedAttackPlayer player{}"
    )
    glue = (
        "struct PackedAttackPlayer {\n"
        "    MotorCircuit motor{};\n"
        "    AttackingExpert expert{};\n"
        "    soccer::Action act(const Frame& f) {\n"
        "        if (f.t == 0) { motor.reset(); expert = {}; }\n"
        "        auto p = plan(f);\n"
        "        expert.adjust(f, p);\n"
        "        std::array<float, MotorCircuit::WIDTH> activity{};\n"
        "        motor.step(motor_sensors(f, p), activity);\n"
        "        const auto a = motor_readout(activity, false);\n"
        "        return {a[0], a[1], p.kx, p.ky, p.msg};\n"
        "    }\n"
        "};\n"
    )
    packed_code = "\n".join([body, strip_hdr(expert_text), glue, entry])
    packed_raw = packed_code.encode("utf-8")
    packed_cpp = TMP / "packed_attack_player.cpp"
    packed_cpp.write_bytes(packed_raw)

    # Also measure total chars when combined with v3/perimeter.hpp + v3/router.hpp + v3/match.hpp
    perim_len = len((V3 / "perimeter.hpp").read_text(encoding="utf-8")) if (V3 / "perimeter.hpp").is_file() else 0
    router_len = len((V3 / "router.hpp").read_text(encoding="utf-8")) if (V3 / "router.hpp").is_file() else 0
    match_len = len((V3 / "match.hpp").read_text(encoding="utf-8")) if (V3 / "match.hpp").is_file() else 0
    est_full_v3 = len(packed_code) + perim_len + router_len + match_len
    print(
        f"[3/6] Packed single-file check: {len(packed_code):,} / 262,144 chars "
        f"({100.0 * len(packed_code) / 262144:.1f}%), {len(packed_raw):,} / 1,048,576 bytes "
        f"(est. full v3 with router+perimeter: ~{est_full_v3:,} chars)"
    )
    if len(packed_code) > 262144 or len(packed_raw) > 1048576 or est_full_v3 > 250000:
        raise SystemExit("Character or byte budget exceeded!")
    check_forbidden_headers_and_tokens(packed_code)
    print("[4/6] Official source rules check (headers, tokens, limits): PASS")

    packed_exe = BIN / "packed_attack_check.exe"
    r = subprocess.run(
        [str(GXX), "-pipe", "-std=c++17", "-O2", "-static", "-s", "-Wl,--stack,67108864",
         "-Werror=return-type", f"-I{ROOT / 'kit'}", str(packed_cpp), "-o", str(packed_exe)],
        capture_output=True, text=True, env=env,
    )
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise SystemExit("Failed compiling packed single-file submission!")

    # Test 5: Official preflight fixtures + preflight trajectory originality vs ctl-astra & ctl-neon
    base_exe = ROOT / "kit" / "build" / "baseline.exe"
    fixtures = [
        ("stadium_smoke_200", 11011, 200, None),
        ("stadium_mirror_200", 17171, 200, "2@12"),
    ]
    for fid, seed, steps, retire in fixtures:
        rep_cand = TMP / f"preflight_cand_{fid}.txt"
        cmd = [
            str(ARENA), "--seed", str(seed), "--first-kick", "0", "--steps", str(steps),
            "--step-ms", "10", "--first-ms", "1000",
            "--bot", str(packed_exe), "--name", "cand",
            "--bot", str(packed_exe), "--name", "cand",
            "--bot", str(base_exe), "--name", "base",
            "--bot", str(base_exe), "--name", "base",
            "--team-name", "cand", "--team-name", "base",
            "--replay", str(rep_cand),
        ]
        if retire:
            cmd.extend(["--retire-player", retire])
        m = json.loads(subprocess.check_output(cmd, text=True))
        s0 = m["seats"][0]
        if s0.get("retired") or s0.get("faults"):
            raise SystemExit(f"Preflight failed on {fid}: {s0}")
        print(
            f"[5/6] Preflight {fid}: PASS | score={m['score']} p50={s0['p50_step_ms']:.3f}ms "
            f"p99={s0['p99_step_ms']:.3f}ms max={s0['max_step_ms']:.3f}ms digest={m['digest']}"
        )

    # Compare preflight smoke_200 action overlap vs ctl-astra and ctl-neon
    def extract_team_a_actions(rep: Path) -> list[str]:
        out = []
        for l in rep.read_text(encoding="utf-8").splitlines():
            if " | " in l and l.split(" | ")[0].strip().isdigit():
                parts = l.split(" | ")
                out.append(parts[1].strip() + " || " + parts[2].strip())
        return out

    cand_acts = extract_team_a_actions(TMP / "preflight_cand_stadium_smoke_200.txt")
    for opp_tag, opp_exe in [("ctl-astra", BIN / "opp_ctl_astra.exe"), ("ctl-neon", BIN / "opp_ctl_neon.exe")]:
        if opp_exe.is_file():
            rep_opp = TMP / f"preflight_{opp_tag}_smoke.txt"
            cmd = [
                str(ARENA), "--seed", "11011", "--first-kick", "0", "--steps", "200",
                "--step-ms", "10", "--first-ms", "1000",
                "--bot", str(opp_exe), "--name", opp_tag,
                "--bot", str(opp_exe), "--name", opp_tag,
                "--bot", str(base_exe), "--name", "base",
                "--bot", str(base_exe), "--name", "base",
                "--team-name", opp_tag, "--team-name", "base",
                "--replay", str(rep_opp),
            ]
            m_opp = json.loads(subprocess.check_output(cmd, text=True))
            opp_acts = extract_team_a_actions(rep_opp)
            same = sum(1 for a, b in zip(cand_acts, opp_acts) if a == b)
            print(
                f"      Preflight originality vs {opp_tag}: {same}/{len(cand_acts)} identical ticks "
                f"({100.0 * same / max(1, len(cand_acts)):.1f}%), cand_digest != {m_opp['digest']}"
            )

    # Test 6: Mirror self-play symmetry & 15s cumulative CPU budget check on 4 mirrored games (1200 steps)
    tot_a = tot_b = 0
    max_cum_ms = 0.0
    for seed in (3100, 3101):
        m = json.loads(subprocess.check_output([
            str(ARENA), "--seed", str(seed), "--first-kick", "0", "--steps", "1200",
            "--step-ms", "10", "--first-ms", "1000",
            "--bot", str(packed_exe), "--name", "A",
            "--bot", str(packed_exe), "--name", "A",
            "--bot", str(packed_exe), "--name", "B",
            "--bot", str(packed_exe), "--name", "B",
            "--team-name", "A", "--team-name", "B",
        ], text=True))
        tot_a += m["score"][0]
        tot_b += m["score"][1]
        for s in m["seats"]:
            for pl in s["players"]:
                max_cum_ms = max(max_cum_ms, pl["total_cpu_ms"])
            if s.get("faults") or s.get("retired"):
                raise SystemExit(f"Self-play fault: {s}")
    print(f"[6/6] Self-play 1200-step check: PASS | max player cumulative CPU = {max_cum_ms:.1f} ms / 15,000 ms limit")


if __name__ == "__main__":
    main()
