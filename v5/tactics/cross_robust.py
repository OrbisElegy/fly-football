from pathlib import Path
import subprocess
here=Path(__file__).resolve().parent;root=here.parents[1];out=root/"runs/v5/tactics/cross"
src=(out/"harness.cpp").read_text()
src=src.replace("for(int f:{0,1,2})","for(int f:{3,4,5,6})")
src=src.replace("if(feedback==2 &&","if(feedback>=2 &&")
anchor="if(feedback){"
src=src.replace(anchor,"""if(slot==0 && j>=t+5 && j<=t+9 && !g.cd[player] &&
                   (a[player].kx || a[player].ky) && std::hypot(g.px[player]-g.bx,g.py[player]-g.by)<=500.){
                if(feedback==3)a[player].ky=-a[player].ky;
                if(feedback>=4){
                    double dx=(us?12000.:0.)-g.bx,dy=(feedback==4?4000.:feedback==5?3200.:4800.)-g.by;
                    double n=std::hypot(dx,dy);a[player].kx=std::lround(dir*799.*dx/n);a[player].ky=std::lround(799.*dy/n);
                }
            }
            """+anchor)
(out/"stress.cpp").write_text(src)
exe=out/"stress.exe"
subprocess.run([root/".tools/w64devkit/bin/g++.exe","-std=c++17","-O2","-I"+str(root/"kit"),"-I"+str(out),"-I"+str(root/"v4"),out/"stress.cpp","-o",exe],check=True)
for n in ("dev","hold","other"):
    with (out/(n+"-stress.txt")).open("w") as dest:subprocess.run([exe,out/(n+".list"),out/"best.cfg"],stdout=dest,stderr=subprocess.DEVNULL,cwd=root,check=True)
