"""Preselected private paired games. Completed receipts are reused on resume."""
from pathlib import Path
import argparse
import hashlib
import subprocess
import sys

root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument("--candidate",type=Path,default=root/"runs/v4/competitive.cpp")
parser.add_argument("--suite",choices=("four","bank","release"),default="four")
parser.add_argument("--pairs",type=int,help="Only run the first N seed/opponent pairs")
args=parser.parse_args()
data=args.candidate.read_bytes()
digest=hashlib.sha256(data).hexdigest()
archive=root/"runs/v4/trial-sources"
archive.mkdir(exist_ok=True)
final=archive/(digest+".cpp")
if not final.exists():
    final.write_bytes(data)
if final.read_bytes()!=data:
    raise RuntimeError("Trial source archive differs from requested file")
old=root/"player-v3.cpp"
prts="b_065ba3f17bb3"
jobs=[]
fixtures=((prts,602712),("b_95e61454960e",415891139),(prts,603165),
          ("b_51294b768dd5",338623345),("b_33c6296f5415",1171003498))
if args.suite=="bank":
    fixtures=(("b_95e61454960e",415891139),("b_95e61454960e",198681342),
              (prts,602712),("b_33c6296f5415",1171003498),("b_51294b768dd5",338623345))
elif args.suite=="release":
    fixtures=(("b_95e61454960e",415891139),(prts,925031),
              ("b_33c6296f5415",602398762),("b_51294b768dd5",223602057))
for opponent,seed in fixtures[:args.pairs]:
    jobs.extend((final,seed,side,opponent) for side in (0,1))
if args.suite=="four" and args.pairs is None:
    for source in (old,final):
        jobs.extend((source,925031,side,prts) for side in (0,1))
for src,seed,side,opp in jobs:
    subprocess.run([sys.executable,root/"v4/trial.py",src,str(seed),str(side),opp,"--wait-quota"],check=True)
