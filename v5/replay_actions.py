"""Check every submitted action of a candidate against completed official trial tapes."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("entry", type=Path)
    args = p.parse_args()
    sha = hashlib.sha256(args.entry.read_bytes()).hexdigest()
    dest = ROOT / "runs/v5/parity"
    dest.mkdir(exist_ok=True)
    exe = dest / sha[:12]
    subprocess.run(["g++", "-std=c++17", "-O2", "-I", str(ROOT/"kit"),
                    f'-DENTRY_PATH="{args.entry.resolve()}"', str(ROOT/"v5/replay_actions.cpp"), "-o", exe], check=True)
    fixtures = []
    for trace in sorted((ROOT/"runs/v5/trials").glob("*/*.txt")):
        receipt = json.loads(trace.with_suffix(".json").read_text(encoding="utf8"))
        if receipt["status"] != "done":
            continue
        side = receipt["logs"]["seat"]
        fixtures.append((trace, side, receipt))

    def one(fixture):
        trace, side, receipt = fixture
        result = subprocess.check_output([exe, trace, str(side)], text=True, stderr=subprocess.DEVNULL)
        count, first, movement, kicks, msg = map(int, result.split())
        score = receipt["result"]["score"]
        return dict(id=receipt["test_game_id"], seed=receipt["seed"], side=side,
                    rival=receipt["opponent_name"], rival_version=receipt["opponent_version_id"],
                    recorded_hash_prefix=trace.parent.name, differs=count, first=first, movement=movement,
                    kicks=kicks, msg=msg, score=[score[side], score[1-side]])

    with ThreadPoolExecutor(3) as pool:
        games = list(pool.map(one, fixtures))
    out = dest / (sha[:12] + ".json")
    out.write_text(json.dumps(dict(sha256=sha, games=games), ensure_ascii=False, indent=1), encoding="utf8")
    print(sha[:12], sum(g["differs"] == 0 for g in games), "of", len(games), "tapes exactly matched")
