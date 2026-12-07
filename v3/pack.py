"""Assemble the self-contained match player and count Unicode source limits."""
from pathlib import Path
import argparse

root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser()
parser.add_argument("output",type=Path)
parser.add_argument("--expert",type=int,choices=[-1,0,1,2],default=-1)
parser.add_argument("--model",type=Path)
parser.add_argument("--standalone",choices=["board","attacking","motion-pass","motion-field","motion-release","motion-contest"])
parser.add_argument("--board-module",choices=["perimeter_frozen.hpp","perimeter_drive.hpp","perimeter_direction.hpp"],default="perimeter_frozen.hpp")
parser.add_argument("--side",type=int,choices=[-1,0,1],default=0)
parser.add_argument("--push",type=int,choices=[24,50,75],default=24)
parser.add_argument("--split-lanes",action="store_true")
parser.add_argument("--adapt-lanes",action="store_true")
parser.add_argument("--team-role",type=int,choices=[-1,0,1,2,3])
parser.add_argument("--ticks",type=int,choices=[1,2],default=1)
args=parser.parse_args()
if args.output.resolve() in {root/p for p in ("player.cpp","player-packed.cpp","player-v2.cpp")}:
    raise ValueError("Choose a new source name")
def read(name):
    return (root/name).read_text(encoding="utf-8")
def header(name):
    return "\n".join(l for l in read(name).split("\n") if not l.startswith(("#pragma once","#include \"")))
base=read("player-v2.cpp")
body=base[:base.index("struct PerimeterPlayer {")]
entry=base[base.index("#include <iostream>",len(body)):].replace("PerimeterPlayer player{}","MatchPlayer player{}")
model=(args.model.read_text(encoding="utf-8") if args.model else
       "std::array<double,3> StyleGate::predict(const Context&,bool){return {.55,.45,.30};}")
if args.team_role is not None:
    carry=header("v3/match.hpp").split("struct MatchPlayer {")[0]
    model=(args.model.read_text(encoding="utf8") if args.model else
           "ExpertValues competition_values(const KickoffStyle&){return {.1,0.,.3,.2};}")
    policy=header("v3/team_match.hpp")
    if args.adapt_lanes:
        if not args.split_lanes:raise ValueError("adaptive lanes require distinct upper and lower experts")
        policy=policy.replace("    Frame start{},first{};","    LaneHistory lane{};\n    Frame start{},first{};")
        policy=policy.replace("        last_my=f.my;last_opp=f.opp;","        lane.update(f,opening,role);\n        last_my=f.my;last_opp=f.opp;")
        policy=header("v3/lane_history.hpp")+"\n"+policy
    if args.board_module=="perimeter_direction.hpp":
        if args.split_lanes:
            policy=policy.replace("if(role==1){wing.adjust(f,p);return p;}","")
            policy=policy.replace("if(role==3 && wing.board","if((role==1||role==3) && wing.board")
            policy=policy.replace("bool launch=","wing.sideline=role==1?1:-1;wing.rail_push=role==1?24:75;\n        bool launch=")
        else:
            policy=policy.replace("bool launch=",f"wing.sideline=role==3?{args.side}:0;wing.rail_push=role==3?{args.push}:24;\n        bool launch=")
    code="\n".join([body,carry,header("v3/"+args.board_module),read("v3/running_prior.inc"),
                   header("v2/pass_search.inc"),header("v2/pass_module.hpp"),
                   f"#define FLY_SCOUT_TICKS {args.ticks}",header("v3/team_gate.hpp"),model,f"#define FLY_TEAM_ROLE {args.team_role}",policy,entry])
elif args.standalone:
    board=args.standalone=="board"
    with_pass=args.standalone in ("motion-pass","motion-contest")
    with_release=args.standalone=="motion-release"
    contest=args.standalone=="motion-contest"
    attacking=args.standalone=="attacking"
    modules=[header("v3/"+args.board_module)] if board else ([header("v3/attacking_expert.hpp")] if attacking else [read("v3/running_prior.inc")])
    if with_pass:modules.extend([header("v2/pass_search.inc"),header("v2/pass_module.hpp")])
    if with_release:modules.extend(header("v2/"+file) for file in ("shots.hpp","release.hpp","release_weights.inc","distilled.hpp"))
    if contest:modules.append(header("v3/contest.hpp"))
    expert="PerimeterExpert" if board else ("AttackingExpert" if attacking else "RunningAdviser")
    leaf=f"""
struct MatchPlayer {{
    MotorCircuit motor{{}};{expert} adviser{{}};
    {"PassModule pass{};" if with_pass else ""}
    {"Distilled release{};" if with_release else ""}
    {"ContestPlanner crowd{};" if contest else ""}
    soccer::Action act(const Frame& f){{
        if(!f.t)motor.reset();
        auto p=plan(f);adviser.adjust(f,p);
        {"pass.adjust(f,p);" if with_pass else ""}
        {"release.adjust(f,p,4);" if with_release else ""}
        {"crowd.adjust(f,p);" if contest else ""}
        std::array<float,MotorCircuit::WIDTH> z{{}};
        motor.step(motor_sensors(f,p),z);auto a=motor_readout(z,false);
        return {{a[0],a[1],p.kx,p.ky,p.msg}};
    }}
}};"""
    code="\n".join([body,*modules,leaf,entry])
else:
    code="\n".join([body,header("v2/pass_search.inc"),header("v2/pass_module.hpp"),header("v3/router.hpp"),
                   model,f"#define FLY_FIXED_EXPERT {args.expert}",header("v3/match.hpp"),entry])
raw=code.encode()
if len(code)>262144 or len(raw)>1048576:
    raise ValueError((len(code),len(raw)))
args.output.write_bytes(raw)
print(f"{args.output}: {len(code)} characters, {len(raw)} UTF-8 bytes")
