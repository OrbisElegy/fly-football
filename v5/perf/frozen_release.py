"""Profile a release on the original 47 histories, preserving frame-level data."""
import csv
import gzip
import hashlib
import io
import json
import statistics
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

root=Path(__file__).resolve().parents[2]
perf=root/"runs/v5/perf"
source=Path(sys.argv[1]).resolve()
raw=source.read_bytes()
sha=hashlib.sha256(raw).hexdigest()
out=perf/("release-"+sha[:12])
out.mkdir(exist_ok=True)
history=json.loads((perf/"perf-ranked.json").read_text())["history"]
assert sum(r["repeat"]==0 for r in history)==47
focus="m_443721726e2ed878"
replays=root/"runs/v5/scout/replays"
ref=perf/"v4-profile"

def compile_profile():
    cpp=raw.decode("utf8")
    for key,num in (("inline Plan plan(const Frame& f) {",0),("void apply(const Frame& f, V acc_des, Plan& out) {",1),
                    ("        brain.decide(f, acc, kick, msg);",2),("bool board(const Frame& f,Plan& p,int mode){",3),
                    ("inline Option kick(const Frame& f,const ReachTable& tab) {",4)):
        assert key in cpp,key
        cpp=cpp.replace(key,key+" Scope time_"+str(num)+"("+str(num)+");" if num!=2 else "{Scope time_brain(2);"+key+"}")
    entry=out/"entry.cpp"
    entry.write_text(cpp,encoding="utf8")
    exe=out/"profile"
    subprocess.run(["g++","-std=c++17","-O2","-I"+str(root/"kit"),'-DENTRY="'+str(entry)+'"',root/"v5/perf/profile.cpp","-o",exe],check=True)
    return exe

keys=("ax","ay","kx","ky","msg")
def compare(job):
    name=job["id"];rep=job["repeat"]; tags=("v4","release"); frames={}
    for tag in tags if rep%2==0 else reversed(tags):
        exe=ref if tag=="v4" else candidate
        data=subprocess.check_output([exe,replays/(name+".txt"),str(job["seat"])],stderr=subprocess.DEVNULL)
        with gzip.open(out/(name+"-"+str(rep)+"-"+tag+".csv.gz"),"wb") as stream:stream.write(data)
        frames[tag]=list(csv.DictReader(io.StringIO(data.decode("ascii"))))
    differences={k:0 for k in ("all","regular","movement","kick","message","movement_or_kick")}
    times={tag:[] for tag in tags};peaks={tag:(-1,-1,-1) for tag in tags}
    target={tag:[] for tag in tags}
    for v4,new in zip(frames["v4"],frames["release"],strict=True):
        tick=int(new["tick"]);slot=int(new["slot"])
        assert (v4["tick"],v4["slot"])==(new["tick"],new["slot"])
        d=[new[k]!=v4[k] for k in keys];differences["all"]+=any(d)
        if tick:
            differences["regular"]+=any(d)
            for tag,row in zip(tags,(v4,new)):
                cpu=int(row["total"]);times[tag].append(cpu)
                if cpu>peaks[tag][0]:peaks[tag]=(cpu,tick,slot)
        differences["movement"]+=any(d[:2]);differences["kick"]+=any(d[2:4]);differences["message"]+=d[4]
        differences["movement_or_kick"]+=any(d[:4])
        if tick==1047 and name==focus:
            for tag,row in zip(tags,(v4,new)):target[tag].append(int(row["total"])/1e6)
    assert len(frames["release"])==2400 and len(times["release"])==2398
    return dict(id=name,seat=job["seat"],repeat=rep,differences=differences,peaks_ns=peaks,focus_ms=target),times

if __name__=="__main__":
    candidate=compile_profile()
    rows=[];timings={"v4":[],"release":[]}
    with ThreadPoolExecutor(2) as pool:
        for item,times in pool.map(compare,history):
            rows.append(item)
            if not item["repeat"]:
                for tag in timings:timings[tag].extend(times[tag])
    unique=[r for r in rows if not r["repeat"]]
    counts={k:sum(r["differences"][k] for r in unique) for k in unique[0]["differences"]}
    rates={}
    for tag,times in timings.items():
        times.sort()
        rates[tag]=[times[min(len(times)-1,int(len(times)*q))]/1e6 for q in (.5,.95,.99,.999,1)]
    focus_results={tag:[statistics.median(r["focus_ms"][tag][slot] for r in rows if r["id"]==focus) for slot in range(2)] for tag in timings}
    peak={tag:max((dict(cpu_ms=r["peaks_ns"][tag][0]/1e6,id=r["id"],tick=r["peaks_ns"][tag][1],slot=r["peaks_ns"][tag][2]) for r in unique),key=lambda r:r["cpu_ms"]) for tag in timings}
    summary=dict(sha256=sha,source=str(source.relative_to(root)),matches=len(unique),actions=2400*len(unique),
                 regular=len(timings["release"]),different=counts,rates_ms=rates,focus_ms=focus_results,peak=peak)
    assert summary["regular"]==112706
    (out/"results.json").write_text(json.dumps({**summary,"history":rows},indent=1))
    print(json.dumps(summary))
