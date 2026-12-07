"""Collect paired expert counterfactuals with the official referee and fit a gate."""
from pathlib import Path
import argparse
import concurrent.futures
import hashlib
import json
import math
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"kit"))
import play

def rival_path(name):
    configs={"astra":"gpt-6.2-astra","neon":"gemini-4-neon","opus":"claude-opus-5.5",
             "deepseek":"deepseek-v4.1-flash","qwen":"qwen4-max-preview","minimax":"minimax-m4",
             "glm":"glm-5.4","doubao":"doubao-seed-evolving","kimi":"kimi-k3.1-pro"}
    if name in ("baseline","midfield","sparring"):return name
    control=name.startswith("ctl-")
    parent="control" if control else "bots"
    return str(root/"meow-ai-arena/soccer-train"/parent/configs[name.removeprefix("ctl-")]/"player.cpp")

def opening(path,side):
    total=[0.]*8
    seen=0
    with path.open() as src:
        for line in src:
            if not line.startswith("S "):continue
            t,_,_,bx,by,bvx,bvy,*data=map(int,line.split()[1:])
            if t>=24:break
            rivals=[data[n*5:n*5+5] for n in ((2,3) if side==0 else (0,1))]
            if side:
                bx=12000-bx
                for p in rivals:p[0],p[2]=12000-p[0],-p[2]
            def distance(p):return math.hypot(p[0]-bx,p[1]-by)
            a,b=sorted(rivals,key=distance)
            def approaching(p):return (p[2]*(bx-p[0])+p[3]*(by-p[1]))/(320*max(1,distance(p)))
            x=(min(distance(a)/4000,1.5),min(distance(b)/6000,1.5),(a[0]-bx)/5000,(b[0]-bx)/6000,
               approaching(a),approaching(b),abs(a[1]-b[1])/4500,math.hypot(bvx,bvy)/800)
            for i,v in enumerate(x):total[i]+=v/24
            seen+=1
    assert seen==24
    return total

def collect(args):
    config=play.load_config()
    rivals={s:play.resolve_bot(rival_path(s),config) for s in args.rivals}
    arena=play.require_arena()
    out=args.dir.resolve()
    out.mkdir(parents=True,exist_ok=True)
    profiles={}
    for index in args.experts:
        src=out/f"fixed{index}.cpp"
        subprocess.run([sys.executable,root/"v3/pack.py",src,"--expert",str(index)],check=True)
        profiles[index]=(play.resolve_bot(str(src),config),hashlib.sha256(src.read_bytes()).hexdigest())
    with tempfile.TemporaryDirectory() as temp:
        def run(job):
            r,e,seed,side=job
            record=out/f"{r}_{e}_{seed}_{side}.json"
            (bot,digest),rival=profiles[e],rivals[r]
            if record.exists() and json.loads(record.read_text())["candidate"]==digest:return
            teams=(rival,bot) if side else (bot,rival)
            trace=Path(temp)/record.with_suffix(".txt").name
            game=play.run_match(arena,*teams,seed=seed,replay=trace)
            assert game["steps"]==1200 and game["end_reason"]=="time_up"
            context=opening(trace,side)
            trace.unlink()
            faults=[sum(len(p["faults"]) for p in s["players"]) for s in game["seats"]]
            obj=dict(rival=r,expert=e,seed=seed,side=side,gf=game["score"][side],ga=game["score"][1-side],
                     candidate=digest,context=context,faults=faults[side],opponent_faults=faults[1-side])
            record.write_text(json.dumps(obj))
        jobs=[(r,e,s,h) for s in range(args.first,args.first+args.count) for r in rivals for e in profiles for h in (0,1)]
        with concurrent.futures.ThreadPoolExecutor(args.workers) as pool:
            for _ in pool.map(run,jobs):pass

def fit(args):
    import numpy as np
    from collections import defaultdict
    data=defaultdict(dict)
    for path in args.dir.glob("*.json"):
        d=json.loads(path.read_text())
        if d["faults"] or d["opponent_faults"]:continue
        data[d["rival"],d["seed"],d["side"]][d["expert"]]=d
    rows=[]
    for (name,seed,side),bundle in data.items():
        if set(bundle)!=set(range(3)):continue
        ctx=np.array([bundle[e]["context"] for e in range(3)])
        if not np.allclose(ctx,ctx[0],atol=1e-8):continue
        margin=np.array([bundle[e]["gf"]-bundle[e]["ga"] for e in range(3)])
        value=.78*np.sign(margin)+.22*np.tanh(margin/3.)
        rows.append((side,ctx[0],value))
    if not rows:raise ValueError("No complete fault-free counterfactuals")
    scale=np.maximum(np.std([r[1] for r in rows],axis=0),.05)
    def fmt(a):return "{"+",".join(f"{v:.7f}" for v in a)+"}"
    output=["std::array<double,3> StyleGate::predict(const Context& x,bool own) {",
            "struct Example {bool own;Context x;std::array<double,3> v;};",
            f"static constexpr Context scale={fmt(scale)};","static constexpr Example table[]={"]
    for side,x,v in sorted(rows,key=lambda r:(r[0],*r[1])):
        output.append("{"+("true" if side==0 else "false")+","+fmt(x)+","+fmt(v)+"},")
    output.extend(["};","std::array<double,3> v{};double mass=0.;",
        "for(const auto& row:table){if(row.own!=own)continue;double distance=0.;",
        "for(int i=0;i<features;++i){double delta=(x[i]-row.x[i])/scale[i];distance+=delta*delta;}",
        "double w=1./(.012+distance);w*=w;mass+=w;for(int e=0;e<experts;++e)v[e]+=w*row.v[e];}",
        "for(auto& p:v)p/=std::max(mass,1e-12);return v;}"])
    args.output.write_text("\n".join(output)+"\n")
    print(len(rows),"complete paired expert contexts")

if __name__=="__main__":
    p=argparse.ArgumentParser();s=p.add_subparsers(dest="op",required=True)
    c=s.add_parser("collect");c.add_argument("dir",type=Path);c.add_argument("first",type=int);c.add_argument("count",type=int)
    c.add_argument("rivals",nargs="+");c.add_argument("--experts",nargs="+",type=int,default=[0,1,2]);c.add_argument("--workers",type=int,default=4)
    f=s.add_parser("fit");f.add_argument("dir",type=Path);f.add_argument("output",type=Path)
    a=p.parse_args();(collect if a.op=="collect" else fit)(a)
