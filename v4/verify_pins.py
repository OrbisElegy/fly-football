"""Compare recorded and feedback-controlled opponents from fully warmed match states."""
import argparse
import subprocess
from pathlib import Path
root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser()
p.add_argument("source",type=Path)
p.add_argument("traces",nargs="+",type=Path)
a=p.parse_args();out=root/"runs/v4"/("pin-dynamic-"+a.source.stem)
subprocess.run(["g++","-std=c++17","-O2","-I"+str(root/"kit"),
                '-DENTRY="'+str(a.source.resolve())+'"',str(root/"v4/post_dynamic.cpp"),"-o",str(out)],check=True)
for trace in a.traces:
    us=next(int(line.split()[1])//2 for line in trace.read_text(encoding="utf8").splitlines()
            if line.startswith("PLAYER") and not line.endswith("PRTS"))
    result=subprocess.run([out,trace,str(us)],check=True,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True)
    print(trace.stem,result.stdout.strip(),flush=True)
