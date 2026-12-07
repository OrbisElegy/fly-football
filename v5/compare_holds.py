"""Check whether a real trial broke a hold after the stationary-pin trigger fired."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "v5/scout"))
from pin_triggers import triggers


def review(path, seat):
    frames = {}
    kicks = []
    holding = longest = 0
    for line in path.read_text(encoding="utf8").splitlines():
        vals = line.split()
        if vals[0] == "S":
            tick, a, b, x, y, vx, vy, *players = map(int, vals[1:])
            foe = 10 * (1 - seat)
            reach = max(math.hypot(players[j] - x, players[j+1] - y) for j in (foe, foe + 5))
            holding = holding + 1 if min(y, 8000-y) <= 390 and reach <= 650 and math.hypot(vx, vy) <= 150 else 0
            longest = max(longest, holding)
            frames[tick] = (a, b, y)
        elif vals[:1] == ["EV"] and vals[2] == "kick" and int(vals[3]) // 2 == seat:
            kicks.append(int(vals[1]))
    windows = []
    for start, end in triggers(path, seat):
        release = None
        for kick in (t for t in kicks if start <= t <= end):
            for t in range(kick+1, min(kick+9, 1201)):
                a, b, y = frames[t]
                if (a, b) != frames[kick][:2]:
                    break
                if min(y, 8000-y) > 1150:
                    release = dict(kick=kick, cleared=t)
                    break
            if release:
                break
        windows.append(dict(start=start, end=end, release=release))
    return dict(longest_hold=longest, windows=windows)


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("entry", type=Path)
    args = p.parse_args()
    sha = hashlib.sha256(args.entry.read_bytes()).hexdigest()
    folder = ROOT / "runs/v5/trials" / sha[:12]
    games = {}
    for table in folder.glob("pairs-*.json"):
        for row in json.loads(table.read_text(encoding="utf8")):
            if row["opponent"] not in ("弱陪练", "PRTS"):
                continue
            actual = folder / Path(row["file"]).with_suffix(".txt")
            previous = ROOT / "runs/v5/scout/replays" / (row["ranked_id"] + ".txt")
            if previous.exists():
                games[row["trial_id"]] = dict(seed=row["seed"],side=row["side"],name=row["opponent"],
                                               v4=review(previous,row["side"]),v5=review(actual,row["side"]))
    (folder/"holds.json").write_text(json.dumps(games,ensure_ascii=False,indent=1),encoding="utf8")
    print(len(games),"paired tapes")
