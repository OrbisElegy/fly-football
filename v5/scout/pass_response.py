"""Challenge the layoff against opponents that react to its current ball position."""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import subprocess
from collect import DEST,ROOT,read,save

src=(ROOT/"runs/v4/own-kick/adapt/response.cpp").read_text()
src=src.replace('"runtime.cpp"','"pass-entry.cpp"').replace('"../../../../v4/league_verify.cpp"','"league_verify.cpp"')
src=src.replace('for(int opt:{0,1}){own_policy=opt;','for(int opt:{0,1,2,3}){option=opt;')
(DEST/"pass-response.cpp").write_text(src)
exe=DEST/"pass-response"
subprocess.run(["g++","-O2","-std=c++17","-I",str(ROOT/"v4"),"-I",str(ROOT/"kit"),str(DEST/"pass-response.cpp"),"-o",exe],check=True)
rows=[r for r in read(DEST/"episodes.json") if r["name"] in ("弱陪练","MegumiSFC","Phase","豆包不是区")]
def play(row):
    ref=DEST/(row["id"]+"-training.txt")
    ref.write_text("".join(f"{ROOT/r['path']} {1-r['seat']}\n" for r in rows if r["name"]==row["name"] and r["seed"]!=row["seed"]))
    out=subprocess.run([exe,ref,ROOT/row["path"],str(row["seat"])],text=True,capture_output=True,check=True)
    return [dict(name=row["name"],seed=row["seed"],match=row["id"],seat=row["seat"],
                 mode=m,start=t,age=dt,winner=w,kick=k)
            for m,t,dt,w,k in (map(int,l.split(',')) for l in out.stdout.splitlines())]
with ThreadPoolExecutor(3) as pool:
    data=[r for part in pool.map(play,rows) for r in part]
save(DEST/"pass-responding.json",data)
for n in dict.fromkeys(r["name"] for r in rows):
    print(n,[(m,Counter("scored" if x["winner"]==x["seat"] else ("conceded" if x["winner"]>=0 else "open") for x in data if x["name"]==n and x["mode"]==m)) for m in range(4)],flush=True)
