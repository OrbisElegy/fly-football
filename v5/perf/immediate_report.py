"""Verify the standalone immediate response and summarize all fixed comparison arms."""
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess

root=Path(__file__).resolve().parents[2]
out=root/"runs/v5/perf/opponent-review"
games=json.loads((out/"index.json").read_text(encoding="utf8"))
scout=json.loads((root/"runs/v5/scout/index.json").read_text(encoding="utf8"))
names={Path(row["path"]).stem:row["name"] for row in scout}
names.update({row["id"]:"低调的黑客" for row in games})

def verify():
    entry=(out/"entry.cpp").read_text(encoding="utf8")
    header=(Path(__file__).parent/"immediate_return.hpp").read_text(encoding="utf8")
    entry=entry.replace("struct MatchPlayer {ImmediateTest route{};",header+"\nstruct MatchPlayer {ImmediateReturnDefense route{};")
    entry=entry.replace("route.route(f,alt,fx[k],fy[k],rx[k],ry[k],0)","route.route(f,alt)")
    (out/"fixed-entry.cpp").write_bytes(entry.encode())
    code=(out/"immediate.cpp").read_text().replace('"entry.cpp"','"fixed-entry.cpp"')
    code=code.replace("for(int enabled=0;enabled<=5;++enabled)","for(int enabled=2;enabled<=2;++enabled)")
    (out/"fixed.cpp").write_text(code)
    exe=out/"fixed.exe"
    subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(root/"v4"),out/"fixed.cpp","-o",exe],check=True)
    def one(path):
        actual=subprocess.check_output([exe,path.with_suffix(".list")],stderr=subprocess.DEVNULL,text=True,cwd=root).splitlines()
        expected=[line for line in path.read_text().splitlines() if line.split()[6]=="2"]
        assert actual==expected,path.name
        return len(actual)
    files=list(out.glob("*.result"))
    with ThreadPoolExecutor(3) as pool:return sum(pool.map(one,files))

def summary():
    results=defaultdict(list)
    for path in out.glob("*.result"):
        for line in path.read_text().splitlines():
            _,seed,seat,t,rec,feed,on,w,age,touch,clean,used,sw=line.split()
            seat,feed,on,w,h,c=map(int,(seat,feed,on,w,touch,clean))
            results[names[path.stem],feed,on].append((int(w==seat),int(w==1-seat),int(h>=0),c))
    def counts(key):
        rows=results[key];return dict(n=len(rows),gf=sum(x[0] for x in rows),ga=sum(x[1] for x in rows),touch=sum(x[2] for x in rows),clean=sum(x[3] for x in rows))
    return [dict(opponent=name,feedback=feed,arm=on,**counts((name,feed,on))) for name,feed,on in sorted(results)]

if __name__=="__main__":
    fixed=verify()
    rows=summary()
    (out/"summary.json").write_text(json.dumps(dict(standalone_branches_verified=fixed,rows=rows),ensure_ascii=False,indent=1),encoding="utf8")
    print("Matched standalone branches:",fixed,"summary rows:",len(rows))
