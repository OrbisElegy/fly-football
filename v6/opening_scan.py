import json,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"v5"))
from restarts import episodes
OUT=ROOT/"runs/v6/open"
def scan(r):
    data=subprocess.check_output([OUT/"scan.exe",ROOT/r["path"],str(r["seat"])],text=True)
    ep={e["t"]:e for e in episodes(r)}
    return [dict(match=r["id"],name=r["name"],us=r["seat"],tick=t,role=q,opening=start,owner=owner,
                 x=x,kx=kx,ky=ky,finish=finish,scorer=w,original=ep[start]["goal"],end=ep[start]["end"])
            for l in data.splitlines() for t,q,start,owner,x,kx,ky,finish,w in [map(int,l.split())]]
if __name__=="__main__":
    matches=json.loads((ROOT/"runs/v6/scout/ranked.json").read_text(encoding="utf8"))
    rows=[dict(id=g["match_id"],seat=s["seat"],name=g["seats"][1-s["seat"]]["name"],path=f"runs/v6/scout/replays/{g['match_id']}.txt")
          for g in matches for s in g["seats"] if s["version_id"]=="v_ec45f966c4b6"
          and (ROOT/"runs/v6/scout/replays"/(g["match_id"]+".txt")).exists()]
    with ThreadPoolExecutor(4) as pool: res=[x for part in pool.map(scan,rows) for x in part]
    (OUT/"snapshot-shots.json").write_text(json.dumps(res,ensure_ascii=False),encoding="utf8")
    keys={}
    for r in res:keys.setdefault((r["match"],r["opening"]),r)
    print("all",len(res),"direct goals",sum(r["scorer"]==r["us"] for r in res),"segments",len(keys))
    for n in sorted(set(r["name"] for r in res)):
        print(n,dict(Counter((r["original"],r["scorer"]==r["us"]) for r in keys.values() if r["name"]==n)))
