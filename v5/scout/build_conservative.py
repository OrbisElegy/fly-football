"""Generate the limited layoff candidate. The selected input stays untouched."""
import argparse
import hashlib
from pathlib import Path
import sys
from collect import ROOT,DEST
sys.path.insert(0,str(ROOT/"v4"))
from pack import strip_comments
here=Path(__file__).parent
p=argparse.ArgumentParser()
p.add_argument("--input",type=Path,default=ROOT/"player-v4.cpp")
p.add_argument("--output",type=Path,default=DEST/"conservative.cpp")
a=p.parse_args()
header=(here/"late_layoff.hpp").read_text(encoding="utf8").replace("struct LateLayoff","struct ConservativeLayoff")
needle="    static bool near("
header=header.replace(needle,(here/"conservative_state.inc").read_text()+"\n"+needle)
before="""if(own && f.t>began){
            if(f.my+1!=f.opp || f.left<22 || f.left>36){stage=0;return false;}
            began=f.t;stage=1;side=rear.y<f.by?1:-1;
        }"""
after="""bool reset=!f.bvx && !f.bvy && f.bx==6000. && (own || front.x==4500.);
        if(reset && begin(f,own)){
            began=f.t;stage=1;side=rear.y<f.by?1:-1;
        }"""
assert header.count(before)==1
header=header.replace(before,after)
(here/"conservative_layoff.hpp").write_text(header,encoding="utf8",newline="\n")
src=a.input.read_text(encoding="utf8")
assert src.count("struct MatchPlayer {")==1 and src.count("        radio.finish(f,p,")==1
src=src.replace("struct MatchPlayer {",strip_comments(header)+"\nstruct MatchPlayer { ConservativeLayoff layoff{};")
src=src.replace("        radio.finish(f,p,","        bool used_layoff=layoff.apply(f,p);\n        radio.finish(f,p,used_layoff?12:")
assert len(src)<=262144 and len(src.encode())<=1048576
a.output.write_bytes(src.encode())
print(hashlib.sha256(a.output.read_bytes()).hexdigest(),len(src),len(src.encode()),"module",len(header))
