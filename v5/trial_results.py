"""Write a paired trial table for one exact submission."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def record(games, key):
    scores = [g[key] for g in games]
    wins = sum(a > b for a, b in scores)
    draws = sum(a == b for a, b in scores)
    return f"{wins}/{draws}/{len(scores) - wins - draws}"


def report(entry):
    raw = entry.read_bytes()
    sha = hashlib.sha256(raw).hexdigest()
    archive = ROOT / "runs/v5/trials" / sha[:12]
    assert (archive / "player.cpp").read_bytes() == raw
    by_game = {}
    for table in sorted(archive.glob("pairs-*.json")):
        for game in json.loads(table.read_text(encoding="utf8")):
            by_game[game["trial_id"]] = game
    assert by_game, "No completed paired trials"
    groups = defaultdict(list)
    for game in by_game.values():
        groups[game["opponent"], game["same_version"]].append(game)
    lines = ["# 官方不计分试打", "", f"参赛文件 SHA-256 为 `{sha}`。胜平负和比分均以果蝇为主队。",
             "每个种子固定先开方并交换席位。对手换版的场次单列。", "",
             "| 对手 | 对手版本一致 | 场数 | V4 排位 胜/平/负 | 候选试打 胜/平/负 | 最慢常规步 ms | 我方故障 |",
             "|---|---|---:|---:|---:|---:|---:|"]
    for (opponent, same), games in sorted(groups.items()):
        before = record(games, "v4") if same else "—"
        lines.append(f"| {opponent} | {'是' if same else '否'} | {len(games)} | {before} | "
                     f"{record(games, 'v5')} | {max(g['peak'] for g in games):.3f} | {sum(g['faults'] for g in games)} |")
    lines.extend(["", "| 对手 | 种子 | 席位 | V4 | 候选 | 官方试打记录 |",
                  "|---|---:|---:|---:|---:|---|"])
    for game in sorted(by_game.values(), key=lambda g: (g["opponent"], g["seed"], g["side"])):
        scores = ["–".join(map(str, game[k])) for k in ("v4", "v5")]
        lines.append(f"| {game['opponent']} | {game['seed']} | {game['side']} | {scores[0]} | {scores[1]} "
                     f"| [{game['trial_id']}]({game['file']}) |")
    target = archive / "RESULTS.md"
    target.write_text("\n".join(lines) + "\n", encoding="utf8")
    return target


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("entry", type=Path)
    print(report(parser.parse_args().entry))
