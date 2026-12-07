"""Build the exact-neural race test and keep seed selection separate from validation."""
import json
from pathlib import Path
import subprocess
import sys
from collections import defaultdict
root=Path(__file__).resolve().parents[2]
here=Path(__file__).parent
out=root/"runs/v5/perf/branch-search"
split=sys.argv[1] if len(sys.argv)>1 else "train"
configs=json.loads((out/"selected.json").read_text())
src=(root/"runs/v5/trials/cea3e8a9755e/player.cpp").read_text(encoding="utf8")
header=(here/"branch_route.hpp").read_text()+(here/"immediate_return.hpp").read_text()
table=json.dumps(configs).replace("[","{").replace("]","}")
header+=f"\nstatic int mode=0;static const int positions[4][2][5]={table};\n"
src=src.replace("struct MatchPlayer {",header+"struct MatchPlayer {ImmediateReturnDefense instant;MarkReturn mark;")
anchor="radio.finish(f,p,"
src=src.replace(anchor,"if(mode==1) instant.route(f,p);if(mode>=2)mark.route(f,p,positions[mode-2][f.idx]);"+anchor)
(out/"entry.cpp").write_bytes(src.encode())
exe=out/"race.exe"
if split=="train":
    subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(root/"v4"),"-I"+str(out),here/"branch_race.cpp","-o",exe],check=True)
with (out/(split+".result")).open("w") as fd:
    subprocess.run([exe,out/(split+".list")],cwd=root,stdout=fd,stderr=subprocess.DEVNULL,check=True)
allrows=defaultdict(dict)
for line in (out/(split+".result")).read_text().splitlines():
    n,m,branch,ok,us,rival,first,miss=line.split()
    allrows[int(m),int(n)][branch]=int(ok)
for m in range(6):
    rows=[r for (mode,j),r in allrows.items() if mode==m]
    families=("train_flat","train_same","train_opposite")
    print(m,"n",len(rows),"actual",sum(r["actual"] for r in rows),"families",[sum(r[k] for r in rows) for k in families],
          "all3",sum(all(r[k] for k in families) for r in rows),"all7",sum(all(v for k,v in r.items() if k.startswith(("unseen","train_"))) for r in rows),
          "off-grid",sum(v for r in rows for k,v in r.items() if k.startswith("unseen")))
