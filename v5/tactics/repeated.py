"""Use the same neural branch harness, carrying the rival's observed history into each window."""
from pathlib import Path

here=Path(__file__).resolve().parent
src=(here/"delayed.py").read_text()
src=src.replace('tactics/delayed','tactics/repeated').replace('delayed_test.hpp','repeat_test.hpp').replace('DelayedFastPress','RepeatFastPress')
src=src.replace('if r["seed"]==1633980456 and not r["seat"]','if not r["seat"]').replace('"MegumiSFC":"train"','"Neon-High 继续工程师":"train"')
src=src.replace('runner=runner.replace("t+12","t+6")',
'''runner=runner.replace("t+2;k<std::min(1200,t+12)", "t+1;k<std::min(1200,t+2)")
runner=runner.replace("if(hit){int end=", "auto f=to_frame(replay[t+1].g.observe(2*us)); if(hit && team[0].bank.losses && std::abs(int(f.bvx)-team[0].bank.last_x)<=1 && std::abs(int(f.bvy)-team[0].bank.last_y)<=1){int end=")
runner=runner.replace("RepeatFastPress route[2];","RepeatFastPress route[]={team[0].bank,team[1].bank};")
runner=runner.replace("unused_marker","unused_marker")''')
exec(compile(src,str(here/"delayed.py"),"exec"))
