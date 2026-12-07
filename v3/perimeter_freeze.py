"""Freeze the verified board approach with a gentle extra push after a stall."""
from pathlib import Path

here=Path(__file__).parent
frozen=(here/"perimeter_frozen.hpp").read_text(encoding="utf-8").replace("int variant=16;","int variant=32;")
frozen=frozen.replace("double gather_x=0,gather_y=0;", """double gather_x=0,gather_y=0;
    int check_at=-1;
    double check_x=0.,check_y=0.;
    bool stalled=false;""")
frozen=frozen.replace("if(f.t<=gather_until) {","if(start)check_at=-1;\n        if(f.t<=gather_until) {")
frozen=frozen.replace("return wall.adjust(f,p,true,f.left<=8 || (mode&8&&f.bx>11350&&f.my<f.opp));","""bool active=wall.adjust(f,p,true,f.left<=8);
            if(active&&wall.pinned&&f.left>8)drive(f,p);
            return active;""")
frozen=frozen.replace("if(variant>=16 && board(f,p,variant-16))return;","if(board(f,p,0))return;")
live=(here/"perimeter.hpp").read_text(encoding="utf-8")
drive=live[live.index("    void drive("):live.index("        if(variant>=192")]
drive=drive[:drive.index("        if(variant>=768")]+drive[drive.index("        const double gaps"):]
drive+="""        p.tx+=ax*115.;p.ty+=sign*ay*115.;
        if(front||!contact(f,0)||std::hypot(f.bvx,f.bvy)>100.)return;
        p.kx=std::lround(24.*ax+12.*ay);
        p.ky=std::lround(sign*(24.*ay-12.*ax));
    }
"""
frozen=frozen.replace("    void adjust(const Frame&",drive+"    void adjust(const Frame&")
frozen=frozen.replace("gather_until=-1;wall={};","gather_until=-1;check_at=-1;stalled=false;wall={};")
(here/"perimeter_drive.hpp").write_bytes(frozen.encode())
direction=frozen.replace("int variant=32;","int variant=32;\n    int sideline=0,rail_push=24;")
direction=direction.replace("for(int sign:{-1,1}){","for(int sign:{-1,1}){\n                if(sideline && sign!=sideline)continue;")
direction=direction.replace("24.*ax+12.*ay","rail_push*ax+12.*ay")
direction=direction.replace("24.*ay-12.*ax","rail_push*ay-12.*ax")
(here/"perimeter_direction.hpp").write_bytes(direction.encode())
