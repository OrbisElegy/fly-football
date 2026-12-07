"""Check decoded data and both players' full action streams against the V1 binary."""
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
from experiment import ROOT,KIT,RUN,SUFFIX


def decoded_digest(source, folder):
    unit=folder/"dump.cpp"
    exe=folder/("dump"+SUFFIX)
    unit.write_text('''#define main entrant_main
#include "'''+source.as_posix()+'''"
#undef main
#include <iomanip>
int main() {
    const auto& g=fly::graph();
    for (auto x:g.offset) std::cout << x << ' ';
    for (auto edge:g.synapse) std::cout << edge.target << ' ' << edge.count << ' ';
    for (float w:motor_weights::weights()) {
        std::uint32_t bits;
        std::memcpy(&bits, &w, sizeof(bits));
        std::cout << bits << ' ';
    }
}
''',encoding="utf-8")
    subprocess.run(["g++","-O2","-std=c++17","-I"+str(KIT),str(unit),"-o",str(exe)],check=True)
    return hashlib.sha256(subprocess.check_output([exe])).hexdigest()


def run():
    lines=(RUN/"online-leader-replay.txt").read_text(encoding="utf-8").splitlines()
    states={int(l.split()[1]):list(map(int,l.split()[2:])) for l in lines if l.startswith("S ")}
    actions={int(l.split("|")[0]):[list(map(int,a.split())) for a in l.split("|")[1:]] for l in lines if "|" in l and l[0].isdigit()}
    sources=[ROOT/"player.cpp",ROOT/"player-packed.cpp"]
    with tempfile.TemporaryDirectory() as folder:
        digests=[decoded_digest(src,Path(folder)) for src in sources]
    assert len(set(digests))==1, "Decoded edges or float bits differ"
    checks=[]
    for idx in (0,1):
        header="SOCCER2V2 1\n12000 8000 2000 1000 300 150\n40 9 10 97 100\n800 500 5\n4 5 1 2 1 2\n1200 300 255\n"
        rows=[header+f"{idx} 10 1000"]
        for t in range(1200):
            s=states[t]
            msg=actions[t-1][1-idx][4] if t else 0
            rows.append(f"{t} {1200-t} {s[0]} {s[1]} {msg}")
            rows.append(" ".join(map(str,s[2:6])))
            for slot in (idx,1-idx,2,3):
                rows.append(" ".join(map(str,s[6+5*slot:11+5*slot])))
        tape=("\n".join(rows)+"\n").encode("ascii")
        outputs=[subprocess.check_output([KIT/"build"/(src.stem+SUFFIX)],input=tape).splitlines() for src in sources]
        if outputs[0]!=outputs[1] or len(outputs[0])!=1200:
            raise ValueError(f"Seat {idx}: V1 and packed actions differ")
        server=sum(list(map(int,l.split()))==actions[t][idx] for t,l in enumerate(outputs[0]))
        checks.append(dict(seat=idx,identical_to_v1=1200,identical_to_server_actions=server))
    report=dict(decoded_sha256=digests[0],replay_seats=checks,
                source=[dict(file=p.name,characters=len(p.read_text(encoding="utf-8")),bytes=p.stat().st_size) for p in sources])
    print(json.dumps(report))
    (RUN/"pack-check.json").write_text(json.dumps(report,indent=2)+"\n",encoding="utf-8")

if __name__=="__main__":
    run()
