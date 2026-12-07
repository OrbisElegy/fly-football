import argparse
import subprocess
from pathlib import Path

root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser()
p.add_argument("source",type=Path);p.add_argument("scenes",type=Path,nargs="+")
a=p.parse_args()
out=root/"runs/v4"/("post-check-"+a.source.stem)
subprocess.run(["g++","-O2","-std=c++17","-I"+str(root/"kit"),
                '-DENTRY="'+str(a.source.resolve())+'"',str(root/"v4/post_verify.cpp"),"-o",out],check=True)
for scene in a.scenes:
    subprocess.run([out,scene],check=True)
