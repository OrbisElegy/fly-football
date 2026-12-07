from pathlib import Path
import subprocess
from concurrent.futures import ThreadPoolExecutor
here=Path(__file__).resolve().parent;root=here.parents[1]
def compile_run(out,src,groups,tail):
    file=out/(tail+".cpp");file.write_text(src);exe=out/(tail+".exe")
    subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(out),"-I"+str(root/"kit"),"-I"+str(root/"v4"),file,"-o",exe],check=True)
    def run(group):
        with (out/(group+"-"+tail+".txt")).open("w") as dst:
            subprocess.run([exe,out/(group+".list"),out/"best.cfg"],cwd=root,stdout=dst,stderr=subprocess.DEVNULL,check=True)
    with ThreadPoolExecutor(2) as pool:list(pool.map(run,groups))
bank=root/"runs/v5/tactics/prts-bank"
src=(bank/"runner.cpp").read_text().replace("for(int f:{0,1,2})","for(int f:{3,4,5,6})")
src=src.replace("if(feedback==2 &&","if(feedback>=2 &&")
src=src.replace("if(feedback){","""if(slot==1 && j>=t+7 && j<=t+15 && !g.cd[player] &&
            (a[player].kx || a[player].ky) && std::hypot(g.px[player]-g.bx,g.py[player]-g.by)<=500.){
                if(feedback==3)a[player].ky=-a[player].ky;
                if(feedback>=4){
                    double dx=(us?12000.:0.)-g.bx,dy=(feedback==4?4000.:feedback==5?3200.:4800.)-g.by;
                    double n=std::hypot(dx,dy);a[player].kx=std::lround(dir*799.*dx/n);a[player].ky=std::lround(799.*dy/n);
                }
            }
            if(feedback){""")
compile_run(bank,src,["dev","hold","other"],"stress")
