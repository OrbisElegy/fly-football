"""Sample legal kickoff observations under a shared first action, on both sides."""
import argparse
import concurrent.futures
import json
from pathlib import Path
import subprocess
import tempfile
from train_router import root,play,rival_path

def run(args):
    rivals={}
    cfg=play.load_config();mine=play.resolve_bot(str(root/"player-v2.cpp"),cfg)[1]
    arena=play.require_arena()
    if not args.full:
        # Preserve the 1200-step protocol header, score, physics and budgets.
        # Only the training logger exits after the third complete state.
        src=(root/"kit/arena_soccer.cpp").read_text(encoding="utf-8")
        anchor="while (!g.over) {\n        const i64 step_t = g.t;"
        assert src.count(anchor)==1
        code=src.replace(anchor,anchor.replace("!g.over","!g.over && g.t<3"))
        cache=root/"runs/v3";cache.mkdir(parents=True,exist_ok=True)
        arena=cache/"probe_arena"
        cached=cache/"probe_arena.cpp"
        if not arena.is_file() or not cached.is_file() or cached.read_text(encoding="utf8")!=code:
            cached.write_text(code,encoding="utf8")
            subprocess.run(["g++","-std=c++17","-O2","-I",str(root/"kit"),str(cached),"-o",str(arena)],check=True)
    for name in args.rivals:
        if name.startswith("ep8-"):
            pair=[root/"meow-ai-arena/soccer/bots/half2"/f"{name[4:]}_{x}.cpp" for x in "ab"]
        else:pair=[rival_path(name)]*2
        rivals[name]=[play.resolve_bot(str(x),cfg)[1] for x in pair]
    def one(job):
        name,seed,side=job
        teams=([mine,mine]+rivals[name]) if not side else (rivals[name]+[mine,mine])
        with tempfile.TemporaryDirectory() as d:
            replay=Path(d)/"probe"
            cmd=[str(arena),"--seed",str(seed),"--steps","1200","--first-kick","0","--replay",str(replay)]
            # All players receive the full match length, which is an input to
            # several rivals. The judge ordinarily writes the replay at the end.
            for i,t in enumerate(teams):cmd+=["--bot",str(t),"--name",str(i)]
            result=json.loads(subprocess.check_output(cmd))
            if any(p["faults"] for t in result["seats"] for p in t["players"]):return None
            states=[]
            with replay.open() as trace:
                for line in trace:
                    if not line.startswith("S "):continue
                    states.append(list(map(int,line.split()[1:])))
                    if len(states)==3:break
            return [name,seed,side,states]
    with concurrent.futures.ThreadPoolExecutor(args.workers) as pool,args.output.open("w") as out:
        jobs=((r,s,h) for s in range(args.first,args.first+args.count) for r in rivals for h in (0,1))
        for row in pool.map(one,jobs):
            if row is not None:out.write(json.dumps(row,separators=(",",":"))+"\n")

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("output",type=Path);p.add_argument("first",type=int);p.add_argument("count",type=int)
    p.add_argument("rivals",nargs="+");p.add_argument("--workers",type=int,default=6);p.add_argument("--full",action="store_true")
    run(p.parse_args())
