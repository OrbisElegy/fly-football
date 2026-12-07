"""Build, compile, validate, and report ScreenEscape against real V5 ranked replays and full matches."""
import json
import os
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCOUT = ROOT / "runs/v6/scout"
OUT = ROOT / "runs/v6/block"
OUT.mkdir(parents=True, exist_ok=True)
COMPILER = str(ROOT / ".tools/w64devkit/bin/g++.exe") if os.name == "nt" else "g++"


def compiler_env():
    tmp_dir = OUT / "tmp"
    tmp_dir.mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    env["TMP"] = str(tmp_dir)
    env["TEMP"] = str(tmp_dir)
    env["TMPDIR"] = str(tmp_dir)
    return env


def check_standalone_header():
    """Compile v6/block_escape.hpp strictly with -Wall -Wextra -Wpedantic -Werror."""
    test_cpp = OUT / "check_header.cpp"
    test_cpp.write_text(
        "#include <array>\n"
        "struct Body { double x, y, vx, vy; int cd; };\n"
        "struct Frame { int idx, t, left, my, opp, msg; double bx, by, bvx, bvy; std::array<Body, 4> p; };\n"
        "struct Plan { double tx, ty; int kx, ky, msg; };\n"
        "#include \"block_escape.hpp\"\n"
        "int main() {\n"
        "    ScreenEscape esc{};\n"
        "    Frame f{}; Plan p{8000., 4000., 0, 0, 0};\n"
        "    f.t = 5; f.bx = 9000.; f.by = 4000.;\n"
        "    f.p[0] = {2000., 4000., 0., 0., 0};\n"
        "    f.p[2] = {2600., 4000., 0., 0., 0};\n"
        "    f.p[3] = {9000., 4000., 0., 0., 0};\n"
        "    return esc.route(f, p) ? 0 : 1;\n"
        "}\n",
        encoding="utf8",
    )
    test_exe = OUT / ("check_header.exe" if os.name == "nt" else "check_header")
    cmd = [
        COMPILER, "-O2", "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
        "-I" + str(ROOT / "v6"), str(test_cpp), "-o", str(test_exe),
    ]
    subprocess.run(cmd, check=True, env=compiler_env())
    subprocess.run([str(test_exe)], check=True)
    header_text = (ROOT / "v6/block_escape.hpp").read_text(encoding="utf8")
    print(f"Standalone header check PASSED (-Wall -Wextra -Wpedantic -Werror): "
          f"{len(header_text)} chars, {len(header_text.encode('utf8'))} bytes")


def build_harness():
    v5_src = (SCOUT / "active-v5.cpp").read_text(encoding="utf8")
    esc_src = (ROOT / "v6/block_escape.hpp").read_text(encoding="utf8").replace("#pragma once\n", "")

    globals_decl = "static bool g_screen_escape_enabled = true; static bool g_last_screen_used = false;\n"
    anchor1 = "struct MatchPlayer {"
    assert v5_src.count(anchor1) == 1
    body = v5_src.replace(anchor1, globals_decl + esc_src + "\n" + anchor1 + "ScreenEscape screen_escape{};")

    anchor2 = "radio.finish(f,p,used_pin_release?15:"
    assert body.count(anchor2) == 1
    hook = (
        "bool used_screen_escape = false;\n"
        "if (g_screen_escape_enabled) { used_screen_escape = screen_escape.route(f, p); }\n"
        "g_last_screen_used = used_screen_escape;\n"
        "radio.finish(f,p,used_screen_escape?18:used_pin_release?15:"
    )
    body = body.replace(anchor2, hook)
    entry = OUT / "entry.cpp"
    entry.write_text(body, encoding="utf8")

    exe = OUT / ("block_verify.exe" if os.name == "nt" else "block_verify")
    cmd = [
        COMPILER, "-O2", "-std=c++17", "-Wall", "-Wextra",
        "-Wno-unused-function", "-Wno-sign-compare", "-Wno-misleading-indentation",
        "-I" + str(OUT), "-I" + str(ROOT / "kit"),
        str(ROOT / "v6/block_verify.cpp"), "-o", str(exe),
    ]
    print("Compiling harness:", " ".join(cmd))
    subprocess.run(cmd, check=True, env=compiler_env())
    return exe


def write_episode_list():
    catalog = json.loads((OUT / "catalog.json").read_text(encoding="utf8"))
    index = {r["id"]: r for r in json.loads((SCOUT / "index.json").read_text(encoding="utf8"))}
    cats = {"KEEPER_SCREEN", "CHASER_SCREEN", "OPEN_BODY_BLOCK"}
    eps = [e for e in catalog if e["cat"] in cats]
    eps.sort(key=lambda e: (e["match_id"], e["t0"]))
    lines = []
    for e in eps:
        r = index[e["match_id"]]
        gt = e["goal_after"][0] if e["goal_after"] else -1
        gs = (1 if e["goal_after"][1] == "THEM" else 0) if e["goal_after"] else -1
        lines.append(
            f"{e['match_id']} {e['bot_id']} {e['cat']} {r['path']} {e['seat']} "
            f"{e['ui']} {e['oi']} {e['t0']} {e['t1']} {gt} {gs}"
        )
    ep_file = OUT / "episodes.list"
    ep_file.write_text("\n".join(lines) + "\n", encoding="utf8")
    return ep_file, len(lines)


def parse_episodes(raw_path: Path):
    rows = []
    for line in raw_path.read_text(encoding="utf8").splitlines():
        p = line.split()
        if len(p) < 22:
            continue
        rows.append({
            "id": p[0], "bot": p[1], "cat": p[2], "seat": int(p[3]),
            "t0": int(p[4]), "t1": int(p[5]), "mode": int(p[6]),
            "off_w": p[7], "on_w": p[8],
            "off_c": int(p[9]), "on_c": int(p[10]),
            "off_p": int(p[11]), "on_p": int(p[12]),
            "off_k": int(p[13]), "on_k": int(p[14]),
            "off_clr": int(p[15]), "on_clr": int(p[16]),
            "off_db": int(p[17]), "on_db": int(p[18]),
            "off_spd": int(p[19]), "on_spd": int(p[20]),
            "used": int(p[21]),
        })
    return rows


def summarize_split(rows, index, mode):
    """Split by seat (seat=0 vs seat=1) and by opponent to verify generalization without overfitting."""
    sub = [r for r in rows if r["mode"] == mode]
    for label, flt in [
        ("ALL", lambda r: True),
        ("SEAT_0", lambda r: r["seat"] == 0),
        ("SEAT_1", lambda r: r["seat"] == 1),
        ("LEADER (b_262ff161443b)", lambda r: r["bot"] == "b_262ff161443b"),
        ("WEAK (b_4629e826dce4)", lambda r: r["bot"] == "b_4629e826dce4"),
        ("OTHER_13_OPPS", lambda r: r["bot"] not in ("b_262ff161443b", "b_4629e826dce4")),
    ]:
        s = [r for r in sub if flt(r)]
        ot = sum(r["off_w"] == "THEM" for r in s)
        nt = sum(r["on_w"] == "THEM" for r in s)
        ou = sum(r["off_w"] == "US" for r in s)
        nu = sum(r["on_w"] == "US" for r in s)
        oc = sum(r["off_c"] for r in s)
        nc = sum(r["on_c"] for r in s)
        op_ = sum(r["off_p"] for r in s)
        np_ = sum(r["on_p"] for r in s)
        sv = sum(r["off_w"] == "THEM" and r["on_w"] != "THEM" for r in s)
        rg = sum(r["off_w"] != "THEM" and r["on_w"] == "THEM" for r in s)
        print(f"  {label:24s} n={len(s):3d} | THEM:{ot:2d}->{nt:2d} (sv={sv:2d},rg={rg:1d}) | "
              f"US:{ou:2d}->{nu:2d} | cont:{oc:4d}->{nc:4d} | push:{op_:4d}->{np_:4d}")


def main():
    check_standalone_header()
    exe = build_harness()
    if len(sys.argv) >= 2 and sys.argv[1] == "--trace":
        subprocess.run([str(exe), "--trace", str(OUT / "episodes.list"), *sys.argv[2:]],
                       cwd=ROOT, stderr=subprocess.DEVNULL, check=True)
        return

    print("\n--- 1. Exact V5 baseline reproduction checks ---")
    exact_out = []
    for rp, seat in [
        ("runs/v6/scout/replays/m_d975dbf19573f830.txt", "1"),
        ("runs/v6/scout/replays/m_56ff90915f2ea5b0.txt", "0"),
        ("runs/v6/scout/replays/m_d361644e5add8857.txt", "0"),
        ("runs/v6/scout/replays/m_f70f4d814e5df600.txt", "0"),
    ]:
        res = subprocess.run([str(exe), "--exact", rp, seat], cwd=ROOT, capture_output=True, text=True, check=True)
        print(" ", res.stdout.strip())
        exact_out.append(res.stdout.strip())

    print("\n--- 2. Episode replay evaluation (143 screening episodes x 4 opponent models) ---")
    ep_file, n_eps = write_episode_list()
    res_path = OUT / "episodes_results.txt"
    with res_path.open("w", encoding="utf8") as f:
        subprocess.run([str(exe), "--episodes", str(ep_file)], cwd=ROOT, stdout=f, stderr=subprocess.DEVNULL, check=True)
    rows = parse_episodes(res_path)
    index = {r["id"]: r for r in json.loads((SCOUT / "index.json").read_text(encoding="utf8"))}
    for m, title in [
        (0, "MODE 0: Fixed Replay (exact recorded opponent)"),
        (3, "MODE 3: Replay-Relative Active Screener (exact baseline + live full-accel tracking)"),
        (1, "MODE 1: Synthetic Reactive Screener"),
        (2, "MODE 2: Synthetic Lead-4 Predictive Screener"),
    ]:
        print(f"\n=== {title} ===")
        summarize_split(rows, index, m)

    print("\n--- 3. Full 1200-step paired-seed matches vs Live Active-Screening Opponent (32 games) ---")
    sm = subprocess.run([str(exe), "--screen-match", "16"], cwd=ROOT, capture_output=True, text=True, check=True)
    print(sm.stdout.strip())

    print("\n--- 4. Full 1200-step paired-seed Self-Play regression & CPU benchmark (64 games) ---")
    sp = subprocess.run([str(exe), "--selfplay", "32"], cwd=ROOT, capture_output=True, text=True, check=True)
    print(sp.stdout.strip())

    # Save structured metrics JSON
    summary = {
        "exact_checks": exact_out,
        "screen_match": sm.stdout.strip().splitlines(),
        "selfplay": sp.stdout.strip().splitlines(),
    }
    (OUT / "validation_summary.json").write_text(json.dumps(summary, ensure_ascii=False, indent=2), encoding="utf8")


if __name__ == "__main__":
    main()
