"""Pack one fixed perimeter expert with the tournament FlyWire motor."""
import argparse
from pathlib import Path
root=Path(__file__).resolve().parents[1]
ap=argparse.ArgumentParser()
ap.add_argument("header",type=Path)
ap.add_argument("output",type=Path)
ap.add_argument("--sideline",type=int,choices=[-1,0,1],default=0)
ap.add_argument("--push",type=int,default=24)
args=ap.parse_args()
base=(root/"player-v2.cpp").read_text(encoding="utf-8")
header=args.header.read_text(encoding="utf-8").replace("#pragma once","")
if args.sideline or args.push!=24:
    assert "int sideline=0,rail_push=24;" in header
    header=header.replace("int sideline=0,rail_push=24;",f"int sideline={args.sideline},rail_push={args.push};")
prefix=base[:base.index("struct PerimeterPlayer {")]
entry=base[base.index("#include <iostream>",len(prefix)):]
policy="""struct PerimeterPlayer {
    MotorCircuit motor{};
    PerimeterExpert wing{};
    soccer::Action act(const Frame& f){
        if(!f.t){motor.reset();wing={};}
        auto p=plan(f);wing.adjust(f,p);
        std::array<float,MotorCircuit::WIDTH> a{};
        motor.step(motor_sensors(f,p),a);
        auto v=motor_readout(a,false);
        return {v[0],v[1],p.kx,p.ky,p.msg};
    }
};
"""
code=prefix+"\n"+header+"\n"+policy+"\n"+entry
assert len(code)<=262144 and len(code.encode())<=1048576
args.output.write_bytes(code.encode())
