"""Freeze the final-minute layoff without changing the baseline entry."""
from pathlib import Path
import hashlib
import sys
from collect import ROOT,DEST
sys.path.insert(0,str(ROOT/"v4"))
from pack import strip_comments

here=Path(__file__).parent
header=(here/"wall_pass.hpp").read_text(encoding="utf8")
header=header.replace("struct WallPass","struct LateLayoff")
header=header.replace("int sign,int variant)", "int sign)").replace("const Frame& f,Plan& p,int variant)", "const Frame& f,Plan& p)")
header=header.replace("(variant==1?550.:410.)","410.").replace("(variant==2?.65:.78)",".65")
header=header.replace("((variant==3)?2:3)","3").replace("f,rear,side,variant","f,rear,side").replace("delivery(f,side,variant)","delivery(f,side)")
header=header.replace("if(own){began=f.t;stage=1;side=rear.y<f.by?1:-1;}","""if(own && f.t>began){
            if(f.my+1!=f.opp || f.left<22 || f.left>36){stage=0;return false;}
            began=f.t;stage=1;side=rear.y<f.by?1:-1;
        }""")
assert "variant" not in header
(here/"late_layoff.hpp").write_text(header,encoding="utf8",newline="\n")
src=(ROOT/"player-v4.cpp").read_text(encoding="utf8")
src=src.replace("struct MatchPlayer {",strip_comments(header)+"\nstruct MatchPlayer { LateLayoff late{};")
src=src.replace("radio.finish(f,p,slow?","bool late_pass=late.apply(f,p);\n        radio.finish(f,p,late_pass?9:slow?")
assert src.count("bool late_pass=late.apply(f,p);")==1
dst=DEST/"late.cpp"
dst.write_bytes(src.encode())
print(hashlib.sha256(dst.read_bytes()).hexdigest(),len(src),len(src.encode()))
