"""Instrument the frozen C++ with a read-only strategy counter and replay it."""
from pathlib import Path
import argparse
import json
import subprocess
root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument("source",type=Path);p.add_argument("output",type=Path);p.add_argument("replays",nargs="+",type=Path)
a=p.parse_args()
code=a.source.read_text(encoding="utf8")
keys={"struct MatchPlayer {":"struct MatchPlayer {\n    int route_observed=4;",
      "        if(!planned){":"        route_observed=f.t<FLY_SCOUT_TICKS?4:(planned?active:2);\n        if(!planned){"}
for x,y in keys.items():
    if code.count(x)!=1:raise ValueError(x)
    code=code.replace(x,y)
tmp=root/"runs/v3";(tmp/"audit_player.inc").write_text(code,encoding="utf8")
exe=tmp/"check_replay"
subprocess.run(["g++","-std=c++17","-O2","-I",str(tmp),"-I",str(root/"kit"),str(root/"v3/verify_match.cpp"),"-o",str(exe)],check=True)
data={}
for replay in a.replays:
    side=replay.stem.rsplit("-",1)[-1]
    if side not in ("A","B"):raise ValueError(f"Expected A or B suffix: {replay}")
    result=subprocess.run([str(exe),str(replay),str(int(side=="B"))],capture_output=True,text=True)
    print(replay.name,result.stdout.strip(),flush=True)
    result.check_returncode();data[replay.name]=json.loads(result.stdout)
a.output.write_text(json.dumps(data,indent=2)+"\n")
