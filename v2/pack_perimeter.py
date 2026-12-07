"""Freeze the FlyWire graph, learned motor readout and selected match strategy."""
from pathlib import Path
import argparse
import re

root=Path(__file__).resolve().parents[1]
ap=argparse.ArgumentParser()
ap.add_argument("output",type=Path)
ap.add_argument("--pressure",type=int,choices=range(8))
args=ap.parse_args()
if args.output.resolve() in [(root/"player.cpp").resolve(),(root/"player-packed.cpp").resolve()]:
    raise ValueError("Keep the submitted V1 source frozen")
frozen=(root/"player-packed.cpp").read_text(encoding="utf8")
core=frozen[:frozen.index("struct Controller {")]
frame=(root/"v2/controller.hpp").read_text(encoding="utf8")
frame=frame[frame.index("inline Frame to_frame"):frame.index("\n#if",frame.index("inline Frame to_frame"))]
perimeter=(root/"v2/defense_perimeter.hpp").read_text(encoding="utf8").replace("#pragma once","")
# The frozen policy waits for its scheduled finish. The early-shot diagnostic
# is used only by later experiments and has no caller in this package.
perimeter=re.sub(r"^    static bool immediate_goal\(const Frame& f\) \{.*?^    \}\n","",perimeter,flags=re.M|re.S)
policy=(root/"src/perimeter_match.hpp").read_text(encoding="utf8")
policy=re.sub(r'^#.*$',"",policy,flags=re.M)
if args.pressure is not None:
    response=(root/"src/pressure_response.hpp").read_text(encoding="utf8").replace("#pragma once","")
    policy=response+"\n"+policy
    policy=policy.replace("    MotorCircuit motor{};","    PressureResponse response{};\n    MotorCircuit motor{};")
    policy=policy.replace("        if(f.my>=f.opp) {",
        f"        if(response.update(f,{args.pressure})) {{\n            rebuilding=false;\n        }} else if(f.my>=f.opp) {{")
entry=frozen[frozen.index("#include <iostream>\n",frozen.index("struct Controller {")):]
entry=entry.replace("Controller player{};","PerimeterPlayer player{};").replace("player.act(o, index, 0)","player.act(to_frame(o))")
code="\n".join((core,frame,perimeter,policy,entry))
if len(code)>262144 or len(code.encode())>1048576:raise ValueError("Source limits exceeded")
args.output.write_bytes(code.encode())
print(len(code),"characters",len(code.encode()),"bytes")
