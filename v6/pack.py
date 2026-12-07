"""Compose the selected V6 tactics before the existing upload compressor."""
import argparse
import hashlib
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
sys.path.insert(0,str(ROOT))
from v5.pack import RELEASE_OPTIONS, build, replace_once

MODULES={
    "screen":("screen.hpp","ScreenEscape","route"),
    "opening":("opening_guard.hpp","OpeningChoice","route"),
    "cover":("cover.hpp","RestartCover","route"),
    "finish":("finish.hpp","EndlineFinish","route"),
}
DEFAULT=("screen","cover","opening","finish")
RELEASE_HEAD=(100,104)
RELEASE_ADAPTIVE=True

def packed(features, head=(100,100), compact=True, adaptive=False):
    def transform(src):
        if tuple(head)!=(100,100):
            # Both the forward motor and the four-lane inverse read the same weights.
            anchor="std::memcpy(&value, &word, sizeof(value));\n        }"
            factors=",".join(f"{g/100:.2f}f" for g in head)
            adjust=f"""
        const float gain[2]={{{factors}}};
        auto* output=out.data()+2*width+hidden*width+hidden;
        for(int axis=0;axis<2;++axis){{
            for(int i=0;i<hidden;++i)output[axis*hidden+i]*=gain[axis];
            output[2*hidden+axis]*=gain[axis];
        }}"""
            if adaptive:
                src=replace_once(src,"inline const std::array<float,8130>& weights() {",
                                 "inline bool use_evolved_head=false;\ninline const std::array<float,8130>& weights() {")
                tail=anchor+"\n        return out;\n    }();\n    return values;"
                src=replace_once(src,tail,anchor+"\n        return out;\n    }();\n"+
                                 "    static const auto evolved=[] {auto out=values;"+adjust+
                                 "\n        return out;\n    }();\n    return use_evolved_head?evolved:values;")
                src=replace_once(src,"struct MatchPlayer {",(HERE/"motor_style.hpp").read_text(encoding="utf8")+
                                 "\nstruct MatchPlayer {\n    MotorMatchStyle motor_style{};")
                src=replace_once(src,"soccer::Action act(const Frame& f) {\n        if(!f.t){",
                                 "soccer::Action act(const Frame& f) {\n        motor_weights::use_evolved_head=motor_style.choose(f);\n        if(!f.t){")
            else:src=replace_once(src,anchor,anchor+adjust)
        defs=[];members=[];calls=[];modes=[]
        for name in features:
            filename,kind,method=MODULES[name]
            defs.append((HERE/filename).read_text(encoding="utf8").replace("#pragma once\n",""))
            members.append(f"    {kind} v6_{name}{{}};")
            calls.append(f"        bool used_v6_{name}=v6_{name}.{method}(f,p);")
            modes.insert(0,f"used_v6_{name}?{20+tuple(MODULES).index(name)}:")
        if not defs:return src
        src=replace_once(src,"struct MatchPlayer {","\n".join(defs+["struct MatchPlayer {"]+members))
        return replace_once(src,"        radio.finish(f,p,","\n".join(calls)+"\n        radio.finish(f,p,"+"".join(modes))
    raw=build(**RELEASE_OPTIONS,transform=transform,compact=compact)
    if features or tuple(head)!=(100,100):
        credit,mit,body=raw.split(b"\n",2)
        assert credit.startswith(b"//") and mit.startswith(b"/* ") and mit.endswith(b" */")
        raw=credit+b" | "+mit[3:-3]+b"\n"+body
    return raw

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("output",type=Path)
    p.add_argument("features",nargs="*")
    p.add_argument("--head",type=int,nargs=2,default=RELEASE_HEAD)
    p.add_argument("--adaptive",action=argparse.BooleanOptionalAction,default=RELEASE_ADAPTIVE)
    a=p.parse_args()
    raw=packed(a.features or DEFAULT,a.head,adaptive=a.adaptive)
    a.output.write_bytes(raw)
    print(len(raw.decode()),"characters,",262144-len(raw.decode()),"free,",len(raw),"bytes,",hashlib.sha256(raw).hexdigest())
