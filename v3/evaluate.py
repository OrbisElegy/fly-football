"""Head-to-head, paired-seed evaluation under the unmodified Linux kit referee."""
from pathlib import Path
import argparse
import concurrent.futures
import hashlib
import json
import subprocess
import tempfile
from train_router import root,play,rival_path

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    p=argparse.ArgumentParser()
    p.add_argument("source",type=Path);p.add_argument("output",type=Path)
    p.add_argument("first",type=int);p.add_argument("count",type=int)
    p.add_argument("rivals",nargs="*",default=[])
    p.add_argument("--workers",type=int,default=5)
    p.add_argument("--openings",action="store_true")
    args=p.parse_args()
    names=args.rivals or ("astra ctl-astra ctl-neon opus neon ep8-team4 qwen minimax ep8-team5 ep8-team3 sparring deepseek kimi ctl-deepseek midfield glm baseline ep8-team2 ep8-team1 ep8-team6 doubao".split())
    cfg=play.load_config();arena=play.require_arena()
    mine=play.resolve_bot(str(args.source.resolve()),cfg)[1]
    source_hash=digest(args.source)
    rivals={};hashes={}
    for name in names:
        if name.startswith("ep8-"):
            prefix=name.removeprefix("ep8-")
            pair=[root/"meow-ai-arena/soccer/bots/half2"/f"{prefix}_{p}.cpp" for p in "ab"]
        else:pair=[name if Path(name).is_file() else rival_path(name)]*2
        rivals[name]=[play.resolve_bot(str(spec),cfg)[1] for spec in pair]
        hashes[name]=[digest(Path(spec) if Path(spec).is_file() else exe) for spec,exe in zip(pair,rivals[name])]
    def run(job):
        name,seed,side=job
        ours=[mine,mine]
        seats=(rivals[name]+ours) if side else (ours+rivals[name])
        command=[str(arena),"--seed",str(seed),"--first-kick","0","--steps","1200","--step-ms","10","--first-ms","1000"]
        for j,binary in enumerate(seats):
            command+=["--bot",str(binary),"--name",f"p{j}"]
        segments=[]
        if args.openings:
            with tempfile.TemporaryDirectory() as folder:
                replay=Path(folder)/"match"
                g=json.loads(subprocess.check_output(command+["--replay",str(replay)]))
                current=None;first=[]
                with replay.open() as stream:
                    for line in stream:
                        if not line.startswith("S "):continue
                        z=list(map(int,line.split()[1:]));tick=z[0];scores=z[1:3]
                        if tick<3:first.append(z)
                        x=z[7+side*10];own_x=12000-x if side else x
                        reset=z[3]==6000 and z[5:7]==[0,0] and own_x==5500 and z[9+side*10:11+side*10]==[0,0]
                        if current and scores!=current["score"]:
                            current["outcome"]=1 if scores[side]>current["score"][side] else -1
                            current["end"]=tick;current=None
                        if reset and (not segments or segments[-1]["score"]!=scores):
                            current=dict(start=tick,score=scores,positions=z,outcome=0,end=1200)
                            segments.append(current)
                if current and current["score"]!=g["score"]:
                    current["outcome"]=1 if g["score"][side]>current["score"][side] else -1
        else:g=json.loads(subprocess.check_output(command))
        assert g["end_reason"]=="time_up" and g["steps"]==1200
        def metrics(team):
            players=g["seats"][team]["players"]
            return dict(faults=sum(len(p["faults"]) for p in players),retired=sum(p["retired"] for p in players),
                        peak_ms=max(p["max_step_ms"] for p in players))
        result=dict(rival=name,seed=seed,side=side,gf=g["score"][side],ga=g["score"][1-side],own=metrics(side),
                    opponent=metrics(1-side),digest=g["digest"])
        if args.openings:result.update(opening=first,possessions=segments)
        return result
    jobs=[(name,seed,h) for seed in range(args.first,args.first+args.count) for name in names for h in (0,1)]
    with concurrent.futures.ThreadPoolExecutor(args.workers) as pool:games=list(pool.map(run,jobs))
    report=dict(candidate_sha256=source_hash,opponent_sha256=hashes,games=games)
    args.output.write_text(json.dumps(report,indent=1))
    for name in names:
        rows=[g for g in games if g["rival"]==name]
        margins=[g["gf"]-g["ga"] for g in rows]
        print(name,"W/D/L",sum(v>0 for v in margins),sum(v==0 for v in margins),sum(v<0 for v in margins),
              "GD",sum(margins),"faults",sum(g["own"]["faults"] for g in rows))

if __name__=="__main__":main()
