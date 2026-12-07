"""Build a self-contained C++17 submission from a selected, fixed tactical profile."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
ap=argparse.ArgumentParser()
ap.add_argument("--mask",required=True,type=int)
ap.add_argument("--output",type=Path,required=True)
ap.add_argument("--defense",default="900,.18,1,.55,.45,1,4,9,0,0")
ap.add_argument("--movement",type=int)
args=ap.parse_args()
if args.output.resolve() in [(root/"player.cpp").resolve(),(root/"player-packed.cpp").resolve()]:
    raise ValueError("Choose a distinct v2 output file")
if not re.fullmatch(r"[-\d., ]+",args.defense):raise ValueError("Invalid defense parameters")
has=args.mask|(1536 if args.mask&131072 else 0)
if has&64:has|=32|8
if has&32:has|=8
packed=(root/"player-packed.cpp").read_text(encoding="utf-8")
core=packed[:packed.index("struct Controller {")]
entry=packed[packed.index("#include <iostream>\n",packed.index("struct Controller {")):]
entry=entry.replace("Controller player{};","Candidate player{};").replace("player.act(o, index, 0)",f"player.act(o, {args.mask})")
header_names=[]
def prepare(s):
    def header(m):
        token=m.group(1)
        if token not in header_names:header_names.append(token)
        return f"FLY_SYSTEM_HEADER_{header_names.index(token)}"
    return re.sub(r'^\s*#include\s*(<[^>]+>|"soccer\.hpp")\s*$',header,s,flags=re.M)

with tempfile.TemporaryDirectory() as temp:
    stage=Path(temp)
    (stage/"src").mkdir()
    (stage/"v2").mkdir()
    (stage/"src/controller.hpp").write_text(prepare(core),encoding="utf-8")
    for pattern in ("*.hpp","*.inc"):
        for src in (root/"v2").glob(pattern):
            (stage/"v2"/src.name).write_text(prepare(src.read_text(encoding="utf-8")),encoding="utf-8")
    body=f"#define V2_COMPONENT_MASK {has}\n#define DEFENSE_SETTINGS {{{args.defense}}}\n"
    if args.movement is not None:body+=f"#define MOVEMENT_WAYPOINT_HORIZON {args.movement}\n"
    body+='#include "v2/controller.hpp"\n'+prepare(entry)
    (stage/"entry.cpp").write_text(body,encoding="utf-8")
    compiler=root/".tools/w64devkit/bin/g++.exe"
    raw=subprocess.check_output([compiler,"-std=c++17","-E","-P","-undef","-nostdinc","entry.cpp"],cwd=stage).decode("utf-8")
seen=set()
def restore(m):
    i=int(m.group(1))
    if i in seen:return ""
    seen.add(i)
    return "#include "+header_names[i]
code=re.sub(r'^[ \t]*FLY_SYSTEM_HEADER_(\d+)[ \t\r]*$',restore,raw,flags=re.M)
if has&1024:
    lic=(root/"meow-ai-arena/LICENSE").read_text(encoding="utf-8").strip()
    code="/* Ball-release search adapted from the handwritten gpt-6.2-astra control in meow-ai-arena.\n"+lic+"\n*/\n"+code
if "FLY_SYSTEM_HEADER_" in code:
    raise ValueError([s[:160] for s in code.splitlines() if "FLY_SYSTEM_HEADER_" in s][:3])
if len(code)>262144 or len(code.encode())>1048576:
    raise ValueError(f"Invalid or oversized package: {len(code)} characters, {len(code.encode())} bytes")
args.output.write_bytes(code.encode())
print(f"{args.output}: {len(code)} characters, {len(code.encode())} bytes")
