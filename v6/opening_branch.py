"""Compare own kickoffs in the referee with warm incumbent motors."""
import json,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from collections import Counter,defaultdict
R=Path(__file__).resolve().parents[1];D=R/'runs/v6/open';D.mkdir(exist_ok=True)
def build(header):
    hdr=header.read_text().replace('if(own && request)','if(own && (request||forced))')
    old=(R/'runs/v5/guarded.cpp').read_text(encoding='utf8')
    old=old.replace('struct MatchPlayer {','static bool use_flank=false,forced=false;\n'+hdr+'\nstruct MatchPlayer { OpeningChoice open;bool active_flank=false;\n')
    old=old.replace('    radio.finish(f,p,','    Plan alt=p; active_flank=open.route(f,alt);if(active_flank && use_flank)p=alt;\n    radio.finish(f,p,')
    (D/'entry.cpp').write_text(old,encoding='utf8')
    h=(R/'v5/tactics/flank_full.cpp').read_text()
    h=h.replace('int main(int argc', 'int main(int argc')
    h=h.replace('if(argc<2)return 2;','if(argc<3)return 2;forced=std::stoi(argv[2]);')
    h=h.replace('r[t].kickoff==1-us','r[t].kickoff==us')
    h=h.replace('if(first.p[2].cd==5 && first.bvx>=-45 && first.bvx<=65 && std::abs(first.bvy)>=115 && std::abs(first.bvy)<=235)','if(true)')
    h=h.replace('j<t+70','j<t+100').replace('t+70','t+100')
    h=h.replace('for(int f:{0,1,2})','for(int f:{0,2})')
    (D/'branch.cpp').write_text(h)
    subprocess.run([R/'.tools/w64devkit/bin/g++.exe','-std=c++17','-O2','-w','-I'+str(R/'kit'),'-I'+str(R/'v4'),D/'branch.cpp','-o',D/'branch.exe'],check=True)
def run(row):
    i,id,path,seed,us,forced=row
    ls=D/f'branch-{id}-{seed}-{us}-{forced}.lst';ls.write_text(f'{id} {path.as_posix()} {seed} {us}\n')
    try:return subprocess.check_output([D/'branch.exe',ls,str(forced)],text=True,stderr=subprocess.DEVNULL)
    finally:ls.unlink(missing_ok=True)
def main():
    guard='guard' in sys.argv
    if 'build' in sys.argv:build(R/'v6'/('opening_guard.hpp' if guard else 'opening.hpp'))
    matches=[];forced=int('all' in sys.argv)
    if 'rank' in sys.argv:
        for row in json.loads((R/'runs/v6/scout/index.json').read_text(encoding='utf8')):
            if not (R/row['path']).exists():continue
            id=row['id'];matches.append((len(matches),id,R/row['path'],row['seed'],row['seat'],forced))
    else:
        for p in sorted((R/'runs/v6/trials/2c884ca9d96c').glob('*.txt')):
            bot,seed,us=p.stem.split('-');matches.append((len(matches),bot,p,seed,us,forced))
    with ThreadPoolExecutor(3) as pool: result=''.join(pool.map(run,matches))
    (D/('branch-'+('rank' if 'rank' in sys.argv else 'top26')+('-guard' if guard else '')+('-all' if forced else '-trigger')+'.txt')).write_text(result)
    m=defaultdict(dict)
    for row in result.splitlines():
        bot,seed,us,t,goal,fb,en,nxt,age,touch,clean,used,react=row.split()
        m[(bot,seed,int(us),int(t),int(fb))][int(en)]=(int(nxt),int(used),int(goal))
    stat=defaultdict(Counter)
    for (bot,seed,us,t,fb),d in m.items():
        if not d[1][1]:continue
        def lab(s):return 'D' if s<0 else ('W' if s==us else 'L')
        for k,v in d.items():stat[(fb,k)][lab(v[0])]+=1
        stat[(fb,'matrix')][lab(d[0][0])+lab(d[1][0])]+=1
        stat[(fb,'tape')][lab(d[0][0])+lab(d[0][2])]+=1
    print(dict(stat),flush=True)
if __name__=='__main__':main()
