"""Compare behavior-based tactical switching against all selected local opponents."""
from pathlib import Path
import argparse
import concurrent.futures as cf
import json
import subprocess
import sys
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"kit"))
import play
ap=argparse.ArgumentParser()
ap.add_argument("seed",type=int)
ap.add_argument("count",type=int)
ap.add_argument("profiles",nargs="+")
ap.add_argument("--workers",type=int,default=5)
ap.add_argument("--opponents",nargs="+",default=["baseline","midfield","sparring","astra"])
args=ap.parse_args()
cfg=play.load_config();candidates={};rivals={}
for name in args.profiles:
    if name=="v1":source=root/"player.cpp"
    elif name=="base":source=root/"runs/perimeter-base.cpp"
    else:
        source=root/"runs"/f"perimeter-pressure-{name}.cpp"
        subprocess.run([sys.executable,root/"v2/pack_perimeter.py",source,"--pressure",name],check=True)
    candidates[name]=play.resolve_bot(str(source),cfg)
for name in args.opponents:
    if name in ("baseline","midfield","sparring"):rivals[name]=play.resolve_bot(name,cfg)
    else:
        directory="gpt-6.2-astra" if name=="astra" else name
        rivals[name]=play.resolve_bot(str(root/"meow-ai-arena/soccer-train/bots"/directory/"player.cpp"),cfg)
arena=play.require_arena()
def run(item):
    profile,name,seed,side=item;c=candidates[profile];r=rivals[name]
    teams=(c,r) if not side else (r,c)
    m=play.run_match(arena,*teams,seed=seed)
    return dict(profile=profile,opponent=name,seed=seed,side=side,gf=m["score"][side],ga=m["score"][1-side],
                faults=sum(len(p["faults"]) for s in m["seats"] for p in s["players"]),digest=m["digest"])
jobs=[(p,n,s,h) for p in candidates for n in rivals for s in range(args.seed,args.seed+args.count) for h in (0,1)]
with cf.ThreadPoolExecutor(max_workers=args.workers) as pool:rows=list(pool.map(run,jobs))
(root/"runs"/f"pressure-suite-{args.seed}.json").write_text(json.dumps(rows,indent=2))
for p in candidates:
    for n in rivals:
        d=[r["gf"]-r["ga"] for r in rows if r["profile"]==p and r["opponent"]==n]
        print(p,n,[sum(v>0 for v in d),sum(v==0 for v in d),sum(v<0 for v in d)],flush=True)
