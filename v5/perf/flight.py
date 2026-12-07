"""Evaluate a second optimization which fills collision-free flight segments from integer tables."""
from pathlib import Path
import sys

src=Path(sys.argv[1]).read_text(encoding="utf8")
before="struct StaticTables {"
src=src.replace(before,'''struct Flight8 {
    short dx[8]{},v[8]{};
};
'''+before+'\n    Flight8 flight[2049]{};')
src=src.replace("    StaticTables() {","""    StaticTables() {
        for(int initial=-1024;initial<=1024;++initial){
            auto& axis=flight[1024+initial];
            int speed=initial,delta=0;
            for(int i=0;i<8;++i){
                delta+=speed;
                speed=speed*97/100;
                axis.dx[i]=short(delta);
                axis.v[i]=short(speed);
            }
        }""")
start=src.index('        for (int t = 1; t <= HORIZON; ++t) {', src.index('    void outgoing_route('))
end=src.index('\n    }',start)
src=src[:start]+'''        b.x+=b.vx;b.y+=b.vy;first_touch(b,shooter,run);
        path.goal=ball_walls_and_friction(b);
        path.state[1]=b;
        if(path.goal){path.end=1;return;}
        const auto& table=tab();
        int t=2;
        while(t<=HORIZON){
            int n=std::min(HORIZON-t+1,8);
            if(std::abs(b.vx)<=1024 && std::abs(b.vy)<=1024){
                const auto& xs=table.flight[1024+b.vx];
                const auto& ys=table.flight[1024+b.vy];
                int x2=b.x+xs.dx[n-1],y2=b.y+ys.dx[n-1];
                int wall_x=std::min(std::min(b.x,x2),W-std::max(b.x,x2));
                int wall_y=std::min(std::min(b.y,y2),H-std::max(b.y,y2));
                if(wall_x>=150 && wall_y>=150 && wall_x+wall_y>=1212){
                    for(int i=0;i<n;++i)
                        path.state[t+i]={b.x+xs.dx[i],b.y+ys.dx[i],xs.v[i],ys.v[i]};
                    t+=n;b=path.state[t-1];
                    continue;
                }
            }
            b.x+=b.vx;b.y+=b.vy;path.goal=ball_walls_and_friction(b);
            path.state[t]=b;
            if(path.goal){path.end=t;return;}
            ++t;
        }'''+src[end:]
Path(sys.argv[2]).write_bytes(src.encode())
