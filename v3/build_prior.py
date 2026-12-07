"""Repack only the MIT finalist's movement prior for use with our kick experts."""
from pathlib import Path
import argparse
import sys
import numpy as np
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"scripts"))
from hanpack import literal

p=argparse.ArgumentParser();p.add_argument("tensor_file",type=Path);p.add_argument("output",type=Path)
args=p.parse_args()
original=(root/"meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp").read_text(encoding="utf8")
lic=(root/"meow-ai-arena/LICENSE").read_text(encoding="utf8")
prefix=original[:original.index("struct Shot {")].replace("namespace pitch {","namespace running_prior {")
prefix=prefix.replace('#include "soccer.hpp"','')
out=["/* Movement geometry and movement prior adapted from meow-ai-arena/soccer-train/bots/gpt-6.2-astra.\n"+lic+"*/",prefix]
a=np.fromfile(args.tensor_file,dtype="<f4")
off=0
spec=[("w1",192,224),("w2",224,224),("wp",224,36),("wr",224,36),
      ("b1",1,224),("b2",1,224),("bp",1,36),("br",1,36)]
payload=bytearray()
for name,rows,cols in spec:
    values=a[off:off+rows*cols].reshape(rows,cols);off+=rows*cols
    if rows>1:
        scales=np.maximum(np.abs(values).max(1)/127,1e-7).astype("<f4")
        payload+=scales.tobytes()+np.rint(values/scales[:,None]).clip(-127,127).astype("i1").tobytes()
    else:payload+=values.tobytes()
assert off==len(a)
out+=["struct MotionParameters {","static constexpr char16_t payload[] =\n"+literal(payload,8)+";"]
for key,i,o in spec:out.append(f"std::array<float,{i*o}> {key};")
out+=["MotionParameters(){fly::Packed14Reader r{payload};",
      "auto real=[&]{std::uint32_t u=r.read(32);float x;std::memcpy(&x,&u,4);return x;};",
      "auto matrix=[&](auto& out,int rows,int cols){std::array<float,224> scale{};",
      "for(int i=0;i<rows;++i)scale[i]=real();for(int i=0;i<rows;++i)for(int j=0;j<cols;++j){int b=r.read(8);out[i*cols+j]=scale[i]*(b<128?b:b-256);}};"]
for name,i,o in spec:
    out.append(f"matrix({name},{i},{o});" if i>1 else f"for(auto& x:{name})x=real();")
out+=["}};", original[original.index("template<int I,int O>\ninline void dense"):original.index("inline int brain(")]]
out+=["""
V advised(const State& s){
    static const MotionParameters net;
    float x[192],h1[224],h2[224],p[36];
    s.features(x);
    dense<192,224>(x,net.w1.data(),net.b1.data(),h1);
    for(float& v:h1)v=fast_activation(v);
    dense<224,224>(h1,net.w2.data(),net.b2.data(),h2);
    for(float& v:h2)v=fast_activation(v);
    dense<224,36>(h2,net.wp.data(),net.bp.data(),p);
    int m=int(std::max_element(p,p+36)-p);float delta=net.br[m];
    for(int i=0;i<224;++i)delta+=h2[i]*net.wr[i*36+m];
    return s.move(m+36*(385+int(std::lround(256*.95*std::tanh(delta)))));
}
} // namespace running_prior
struct RunningAdviser {
    void adjust(const Frame& f,Plan& p){
        std::int64_t r[30]={};
        r[5]=int(f.bx);r[6]=int(f.by);r[7]=int(f.bvx);r[8]=int(f.bvy);r[29]=f.idx;
        for(int i=0;i<4;++i){const auto& b=f.p[i];auto q=r+9+5*i;
            q[0]=int(b.x);q[1]=int(b.y);q[2]=int(b.vx);q[3]=int(b.vy);q[4]=b.cd;}
        running_prior::State state;state.load(r);state.setup();
        const auto mv=running_prior::advised(state);
        double scale=mv.norm()>=38.?32.:3.75;
        p.tx=f.p[0].x+4*f.p[0].vx+mv.x*scale;
        p.ty=f.p[0].y+4*f.p[0].vy+mv.y*state.flip*scale;
    }
};"""]
code="\n".join(out)
args.output.write_bytes(code.encode())
print(len(code),"characters for optional movement advice")
