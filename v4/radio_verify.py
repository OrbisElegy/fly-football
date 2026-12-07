"""Run the radio probe in the official local referee; compatible with Linux/WSL and Windows."""
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "kit"))
from play import require_arena, run_match


def main():
    compiler = shutil.which("g++") or str(ROOT / ".tools/w64devkit/bin/g++.exe")
    suffix = ".exe" if os.name == "nt" else ""
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        teams = []
        for name, flags in [("probe", []), ("rival", ["-DRADIO_OPPONENT"])]:
            binary = tmp / (name + suffix)
            subprocess.run([compiler, "-std=c++17", "-O2", "-static", "-I", str(ROOT / "kit"),
                            *flags, str(ROOT / "v4/radio_probe.cpp"), "-o", str(binary)], check=True)
            teams.append((name, binary))
        replay = tmp / "radio.txt"
        result = run_match(require_arena(), *teams, seed=17, steps=26, replay=replay)
        contents = replay.read_text(encoding="utf-8")
        actions = {}
        for line in contents.splitlines():
            if re.match(r"^\d+ \|", line):
                tick, *players = line.split(" | ")
                actions[int(tick)] = [list(map(int, action.split())) for action in players]
        us, rival = result["seats"]
        assert not us["faults"] and not rival["faults"]
        for i, player in enumerate(us["players"]):
            log = player["stderr"]
            for t in range(1, 4):
                assert f"probe t={t} rx={actions[t-1][i^1][4]}\n" in log
            assert "t=3 " in log and "role mode=5 lead=1" in log
            assert "t=19 " in log and "role mode=5 lead=0" in log
            assert "opponent-only diagnostic" not in log
        assert "opponent-only diagnostic" in rival["stderr"]
        assert "opponent-only diagnostic" not in contents and "probe t=" not in contents
        assert [actions[t][i][4] for t, i in [(0,0), (1,1), (2,0)]] == [65,67,69]
        assert actions[2][1][0] == -40 and actions[3][1][0] == 40
        assert actions[8][0][4] == 167 and actions[9][1][4] == 0
        assert actions[11][1][0] == 40
        assert [actions[t][i][4] for t, i in [(16,0), (17,1), (18,0)]] == [64,66,68]
        assert actions[18][1][0] == 40 and actions[19][1][0] == -40
        assert all(actions[t][i][4] == 167 for t in range(20,26) for i in [0,1])
        print(json.dumps({"referee": str(require_arena()), "seed": 17, "ticks": len(actions),
                          "faults": us["faults"], "p0": us["players"][0]["stderr"].splitlines(),
                          "p1": us["players"][1]["stderr"].splitlines()}, indent=2))


if __name__ == "__main__":
    main()
