"""Produce the single-file arena entry, retaining both upstream notices."""
import argparse
import hashlib
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CREDIT = ("// FlyWire Consortium, Dorkenwald et al. & Schlegel et al., FAFB v783 connectome "
          "(https://flywire.ai/guidelines; https://doi.org/10.1038/s41586-024-07558-y; "
          "https://doi.org/10.1038/s41586-024-07686-5), CC BY-NC 4.0 "
          "(https://creativecommons.org/licenses/by-nc/4.0/); Eon Systems snapshot "
          "https://github.com/eonsystemspbc/fly-brain/tree/72b04ce1436cd2a6d864bfac7d278e3a168a6d4a; "
          "adapted into a weighted 512-neuron, 12,824-edge subgraph and football motor controller.")
LEX = re.compile(
    r'(?P<raw>(?:u8|[LuU])?R"(?P<delimiter>[^ ()\\\t\r\n]{0,16})\(.*?\)(?P=delimiter)")'
    r'|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\''
    r'|(?P<comment>//(?:\\\n|[^\n])*|/\*.*?\*/)', re.DOTALL)


def strip_comments(src):
    def replace(m):
        if m.group("comment") is None:
            return m[0]
        return " " + "\n" * m[0].count("\n")
    return LEX.sub(replace, src)


def pack(controller, extra=""):
    src = (ROOT / "player-v3.cpp").read_text(encoding="utf8")
    v3 = (ROOT / "v3/final_match.hpp").read_text(encoding="utf8").strip()
    assert src.count(v3) == 1
    src = src.replace(v3, extra + "\n" + controller)
    license_text = (ROOT / "meow-ai-arena/LICENSE").read_text(encoding="utf8").strip()
    notice = ('[[maybe_unused]] static constexpr char meow_release_planner_license[] = '
              'R"MIT(' + license_text + ')MIT";\n')
    result = CREDIT + "\n" + notice + strip_comments(src)
    comments = [m for m in LEX.finditer(result) if m.group("comment") is not None]
    assert len(comments) == 1 and comments[0][0] == CREDIT
    raw = result.encode("utf8")
    assert len(result) <= 262144 and len(raw) <= 1048576
    return raw


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    parser.add_argument("--controller", type=Path, default=ROOT / "v4/match.hpp")
    parser.add_argument("--extra", type=Path, nargs="*", default=[ROOT/"v4"/n for n in (
        "radio.hpp","rail_weights.inc","style_weights.inc","learned_motion.hpp","rail.hpp","rail_tap_guard.hpp","possession.hpp",
        "restart.hpp","league_counter.hpp","own_restart.hpp","slow_counter.hpp")])
    args = parser.parse_args()
    raw = pack(args.controller.read_text(encoding="utf8"),
               "\n".join(p.read_text(encoding="utf8") for p in args.extra))
    args.output.write_bytes(raw)
    print(len(raw.decode()), "characters,", len(raw), "bytes,", hashlib.sha256(raw).hexdigest())
