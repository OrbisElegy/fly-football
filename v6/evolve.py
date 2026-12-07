"""Two generations of competition-driven mutation of the FlyWire motor output head."""
from pathlib import Path
import argparse
from dataclasses import dataclass
import hashlib
import itertools
import json
import random
import subprocess
import sys
from pack import ROOT,MODULES,packed

OUT=ROOT/"runs/v6/evolution"
BASE=(100,100)
FEATURES=("cover",)
RNG_SEED=120712

@dataclass(frozen=True)
class League:
    directory: Path
    features: tuple
    adaptive: bool
    incumbent: Path

def fixture_name(path):
    return path.relative_to(ROOT).as_posix() if path.is_relative_to(ROOT) else str(path)

def source(league,genes):
    path=league.directory/f"head-{genes[0]}-{genes[1]}.cpp"
    raw=packed(league.features,genes,adaptive=league.adaptive)
    if path.exists():
        assert path.read_bytes()==raw
    else:
        path.write_bytes(raw)
    return path

def fitness(league,genes,ancestor,generation,start,count):
    path=source(league,genes)
    result=league.directory/f"{generation}-{genes[0]}-{genes[1]}.json"
    rivals=["astra",fixture_name(league.incumbent)]
    rival_files=[ROOT/"meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp",league.incumbent]
    if ancestor is not None:
        past=source(league,ancestor)
        rivals.append(fixture_name(past))
        rival_files.append(past)
    digest=lambda filename:hashlib.sha256(filename.read_bytes()).hexdigest()
    roster={name:[digest(f)]*2 for name,f in zip(rivals,rival_files)}
    expected=set(itertools.product(rivals,range(start,start+count),(0,1)))
    record=json.loads(result.read_text()) if result.exists() else {}
    actual=[(g["rival"],g["seed"],g["side"]) for g in record.get("games",[])]
    if (record.get("candidate_sha256")!=digest(path) or record.get("opponent_sha256")!=roster
            or len(actual)!=len(expected) or set(actual)!=expected):
        subprocess.run([sys.executable,ROOT/"v3/evaluate.py",path,result,str(start),str(count),
                        *rivals,"--workers","5"],cwd=ROOT,check=True)
    games=json.loads(result.read_text())["games"]
    score=margin=faults=0
    for g in games:
        d=g["gf"]-g["ga"]
        score+=2*(d>0)+(d==0)
        margin+=max(-5,min(5,d))
        faults+=g["own"]["faults"]
    return (-faults,score,margin)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--initial-head",nargs=2,type=int,default=BASE)
    parser.add_argument("--rng",type=int,default=RNG_SEED)
    parser.add_argument("--train-first",type=int,default=681410)
    parser.add_argument("--holdout-first",type=int,default=781610)
    parser.add_argument("--run-dir",type=Path,default=OUT)
    parser.add_argument("--features",nargs="+",choices=tuple(MODULES),default=FEATURES)
    parser.add_argument("--adaptive",action="store_true")
    parser.add_argument("--incumbent",type=Path,default=ROOT/"player-v5.cpp")
    args=parser.parse_args()
    directory=args.run_dir.resolve()
    league=League(directory,tuple(args.features),args.adaptive,args.incumbent.resolve())
    if not league.incumbent.is_file():parser.error("incumbent source file is missing")
    base=tuple(args.initial_head)
    if not all(85<=v<=115 for v in base):parser.error("initial head must be between 85 and 115")
    training={args.train_first+j+i for j in (0,10) for i in range(3)}
    if training.intersection(range(args.holdout_first,args.holdout_first+12)):
        parser.error("training and held-out seeds must be disjoint")
    directory.mkdir(exist_ok=True,parents=True)
    rng=random.Random(args.rng)
    parent=base
    history=[]
    for generation,scale in [(1,8),(2,4)]:
        population=[parent]
        neighbors={tuple(max(85,min(115,v+d)) for v,d in zip(parent,offsets))
                   for offsets in itertools.product((-scale,0,scale),repeat=2)}
        while len(population)<min(5,len(neighbors)):
            child=tuple(max(85,min(115,v+rng.choice((-scale,0,scale)))) for v in parent)
            if child not in population:
                population.append(child)
        # Each generation pits its population against the SAME archived opponent.
        archive=parent if generation==2 else None
        start=args.train_first+10*(generation-1)
        table=[(g,fitness(league,g,archive,generation,start,3)) for g in population]
        parent=max(table,key=lambda item:item[1])[0]
        history.append(dict(generation=generation,archive=archive,scores=table,winner=parent))
        print("generation",generation,"winner",parent,"scores",table,flush=True)
    out=dict(rng=args.rng,features=league.features,adaptive=league.adaptive,
             incumbent=fixture_name(league.incumbent),initial=base,train_first=args.train_first,
             holdout_first=args.holdout_first,history=history,winner=parent)
    hold={str(g):fitness(league,g,None,"holdout",args.holdout_first,12) for g in dict.fromkeys((base,parent))}
    out["holdout"]=hold
    out["selected"]=parent if hold[str(parent)]>hold[str(base)] else base
    (directory/"selection.json").write_text(json.dumps(out,indent=2))
    print("held-out",hold,"selected",out["selected"],flush=True)

if __name__=="__main__":main()
