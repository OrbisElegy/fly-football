"""Build the standalone V5 from the submitted V4 and the selected changes."""
import argparse
import hashlib
import re
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
sys.path.insert(0,str(ROOT))
from v4.pack import CREDIT, LEX, strip_comments
from v5.perf.optimize import optimize
from v5.source_codec import pack_logic, pack_tables

RELEASE_OPTIONS = dict(pin=True, late=True, flank=True, support=True, guarded=True)

def replace_once(source,old,new):
    if source.count(old)!=1:
        raise ValueError(f"Expected one source anchor: {old[:72]}")
    return source.replace(old,new)


def compact_code(source):
    # Hide literals before processing physical lines, including multiline model data.
    literals = []
    def protect(match):
        literals.append(match[0])
        return f"@L{len(literals)-1}@"
    assert "@L" not in source and "\\\n" not in source
    masked = LEX.sub(protect, source)
    lines = []
    for line in masked.split("\n"):
        line = line.strip(" \t")
        if not line:
            continue
        if (lines and not line.startswith("#") and not lines[-1].startswith("#")
                and lines[-1].endswith((";", "{", "}")) and len(lines[-1]) < 240):
            lines[-1] += line
        else:
            lines.append(line)
    return re.sub(r"@L(\d+)@", lambda m: literals[int(m[1])], "\n".join(lines)) + "\n"


def build(performance=True, short=True, memory=False, flank=False, delayed=True, layoff=False, immediate=False,
          late=False, pin=False, support=False, moving=False, guarded=False, transform=None, compact=True):
    if moving and guarded:
        raise ValueError("Choose one moving-rail variant")
    if late and layoff:
        raise ValueError("Choose one layoff trigger")
    raw=(ROOT/"player-v4.cpp").read_bytes()
    assert hashlib.sha256(raw).hexdigest()=="650b0c804877fcdc1e2abfa76a097408fe5f976ecfd934d4a7ad655b390a57a4"
    source=raw.decode("utf8")
    source=replace_once(source,'R"MIT(MIT License','R"MIT(SPDX-License-Identifier: MIT')
    if performance:source=optimize(source)
    definitions=[]
    members=[]
    steps=[]
    labels=[]
    for enabled,path,kind,variable,method,mode in [
        (short,"tactics/short_return.hpp","ShortReturnDefense","short_return","route",9),
        (delayed,"tactics/delayed_return.hpp","DelayedReturnDefense","delayed_return","route",10),
        (flank,"flank.hpp","FlankDefense","flank","route",12),
        (support,"tactics/flank_support.hpp","FlankSupport","flank_support","route",16),
        (immediate,"perf/immediate_return.hpp","ImmediateReturnDefense","immediate_return","route",14),
        (memory,"opening_memory.hpp","OpeningMemory","open_memory","adjust",11),
        (layoff,"scout/conservative_layoff.hpp","ConservativeLayoff","layoff","apply",13),
        (late,"scout/late_layoff.hpp","LateLayoff","late_layoff","apply",13),
        (moving,"tactics/moving_rail.hpp","MovingRailDefense","moving_rail","route",17),
        (guarded,"tactics/moving_rail_guarded.hpp","MovingRailDefense","moving_rail","route",17),
        (pin,"scout/pin_release.hpp","PinRelease","pin_release","route",15),
    ]:
        if not enabled:continue
        definitions.append((HERE/path).read_text(encoding="utf8"))
        members.append(f"    {kind} {variable}{{}};")
        steps.append(f"        bool used_{variable}={variable}.{method}(f,p);")
        labels.insert(0,f"used_{variable}?{mode}:")
    source=replace_once(source,"struct MatchPlayer {","\n".join(definitions+["struct MatchPlayer {"]+members))
    source=replace_once(source,"        radio.finish(f,p,slow?", "\n".join(steps)+
                        "\n        radio.finish(f,p,"+"".join(labels)+"slow?")
    if transform is not None:
        source=transform(source)
    first,source=source.split("\n",1)
    assert first==CREDIT
    notice=(ROOT/"meow-ai-arena/LICENSE").read_text(encoding="utf8").strip()
    old_notice=notice.replace("MIT License","SPDX-License-Identifier: MIT",1)
    license_line=" ".join(notice.split())
    declaration='[[maybe_unused]] static constexpr char meow_release_planner_license[] = R"MIT('+old_notice+')MIT";'
    source=replace_once(strip_comments(source),declaration,"")
    body=pack_logic(pack_tables(compact_code(source))) if compact else source
    source=first+"\n/* "+license_line+" */\n"+body
    raw=source.encode("utf8")
    if compact:assert len(source)<=262144 and len(raw)<=1048576
    return raw


def build_release():
    return build(**RELEASE_OPTIONS)


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("output",type=Path)
    p.add_argument("--baseline",action="store_true",help="Build the two-return baseline, with any explicit experimental changes")
    for flag in ("perf","short","delayed","memory","flank","layoff","immediate","late","pin","support","moving","guarded"):
        p.add_argument("--"+flag,action=argparse.BooleanOptionalAction,default=None)
    a=p.parse_args()
    changes = {key: value for key,value in vars(a).items() if key not in ("output","baseline") and value is not None}
    if "perf" in changes:
        changes["performance"]=changes.pop("perf")
    raw=build(**changes) if changes or a.baseline else build_release()
    a.output.write_bytes(raw)
    print(len(raw.decode()),"characters",len(raw),"bytes",hashlib.sha256(raw).hexdigest())
