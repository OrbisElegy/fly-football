"""Package the FlyWire motor, switchable playbooks and learned match gate."""
import argparse
import hashlib
from pathlib import Path

root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser()
p.add_argument("output",type=Path)
g=p.add_mutually_exclusive_group(required=True)
g.add_argument("--model",type=Path);g.add_argument("--open-only",action="store_true")
args=p.parse_args()
if args.output.resolve() in {root/name for name in ("player.cpp","player-packed.cpp","player-v2.cpp")}:
    raise ValueError("Select a new submission filename.")
def read(path):
    return (root/path).read_text(encoding="utf8")
def local(path):
    return "\n".join(line for line in read(path).splitlines() if not line.startswith("#pragma once"))
v2=read("player-v2.cpp")
begin=v2.index("struct PerimeterPlayer {")
entry=v2[v2.index("#include <iostream>",begin):].replace("PerimeterPlayer player{}","MatchPlayer player{}")
carry=local("v3/match.hpp").split("struct MatchPlayer {")[0]
values=args.model.read_text(encoding="utf8") if args.model else "ExpertValues competition_values(const KickoffStyle&){return {-1.,-1.,1.,-1.};}"
source="\n".join((v2[:begin],carry,local("v3/perimeter_direction.hpp"),local("v3/attacking_expert.hpp"),
    "#define FLY_SCOUT_TICKS 2",local("v3/team_gate.hpp"),values,
    local("v3/final_match.hpp"),entry))
raw=source.encode()
if len(source)>262144 or len(raw)>1048576:raise ValueError("Source exceeds kit limits")
args.output.write_bytes(raw)
print(len(source),"characters",len(raw),"bytes",hashlib.sha256(raw).hexdigest())
