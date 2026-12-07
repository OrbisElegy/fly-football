"""Verify release bytes, comment count, both kit limits and compiled object equivalence."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
from pack import ROOT,DEFAULT,RELEASE_HEAD,RELEASE_ADAPTIVE,packed
from kit.build import check_source_limits,load_config,effective_flags
from v4.pack import CREDIT,LEX

def verify(path,features,head,objects=False,adaptive=False):
    raw=path.read_bytes()
    assert raw==packed(features,head,adaptive=adaptive)
    config=load_config()
    check_source_limits(path,config)
    src=raw.decode("utf8")
    notice=" ".join((ROOT/"meow-ai-arena/LICENSE").read_text(encoding="utf8").split())
    comments=[m[0] for m in LEX.finditer(src) if m.group("comment") is not None]
    assert comments==[CREDIT+" | "+notice]
    report=dict(sha256=hashlib.sha256(raw).hexdigest(),chars=len(src),bytes=len(raw),
                remaining_chars=262144-len(src),comments=len(comments))
    if objects:
        with tempfile.TemporaryDirectory() as folder:
            base=Path(folder);obj=base/"player.o";entry=base/"player.cpp"
            def compile_object(data):
                entry.write_bytes(data)
                subprocess.run(["g++",*effective_flags(config),"-I",str(ROOT/"kit"),"-c",
                                entry.name,"-o",obj.name],cwd=base,check=True)
                return hashlib.sha256(obj.read_bytes()).hexdigest()
            report["object_raw"]=compile_object(packed(features,head,compact=False,adaptive=adaptive))
            report["object_packed"]=compile_object(raw)
            assert report["object_raw"]==report["object_packed"],report
    return report

if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("source",type=Path)
    p.add_argument("features",nargs="*");p.add_argument("--head",nargs=2,type=int,default=RELEASE_HEAD)
    p.add_argument("--adaptive",action=argparse.BooleanOptionalAction,default=RELEASE_ADAPTIVE)
    p.add_argument("--objects",action="store_true");a=p.parse_args()
    print(json.dumps(verify(a.source,a.features or DEFAULT,a.head,a.objects,a.adaptive),indent=1))
