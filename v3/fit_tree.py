"""Small tree-ensemble gate for a second estimate of the four experts' payoff."""
from pathlib import Path
import argparse
from collections import defaultdict
import json
import math
import struct
import numpy as np
from sklearn.ensemble import ExtraTreesRegressor
from fit_gate import style,pack_weights

p=argparse.ArgumentParser()
p.add_argument("observations",type=Path);p.add_argument("output",type=Path);p.add_argument("reports",nargs=4,type=Path)
p.add_argument("--ticks",default=2,type=int);p.add_argument("--focus",default=5.,type=float)
a=p.parse_args()
labels=defaultdict(lambda:[[],[],[],[]])
for e,file in enumerate(a.reports):
    for g in json.loads(file.read_text())["games"]:
        if g["own"]["faults"] or g["opponent"]["faults"]:continue
        d=g["gf"]-g["ga"]
        labels[g["rival"],g["side"]][e].append(.9*((d>0)-(d<0))+.1*math.tanh(d/4))
rows=[]
for line in a.observations.open():
    r,seed,h,states=json.loads(line)
    ys=labels[r,h]
    if all(ys):rows.append((style(states,h,a.ticks),[sum(y)/(len(y)+1) for y in ys],seed,r,h))
x=np.array([v[0] for v in rows]);y=np.array([v[1] for v in rows]);seeds=np.array([v[2] for v in rows])
w=np.array([a.focus if v[3] in ("astra","ctl-astra","ctl-neon") else 1. for v in rows]);train=seeds%6!=0
def build(train):
    model=ExtraTreesRegressor(n_estimators=16,max_depth=10,min_samples_leaf=3,max_features=.8,n_jobs=4,random_state=870)
    return model.fit(x[train],y[train],sample_weight=w[train])
model=build(train)
pred=model.predict(x[~train]);chosen=pred.argmax(1)
regret=y[~train].max(1)-y[~train][np.arange(sum(~train)),chosen]
print("held-out regret",np.average(regret,weights=w[~train]))
for rival in ("astra","ctl-astra","ctl-neon","opus"):
    sel=np.array([v[3]==rival for v in rows])[~train]
    print(rival,"regret",regret[sel].mean(),"expert choices",np.bincount(chosen[sel],minlength=4))
model=build(np.ones(len(x),dtype=bool))
data=bytearray();offsets=[];size=0
for estimator in model.estimators_:
    t=estimator.tree_;offsets.append(size)
    for n in range(t.node_count):
        if t.children_left[n]<0:
            data+=struct.pack("<BHhhhh",255,0,*(int(round(c*8192)) for c in t.value[n,:,0]))
        else:
            # One fixed-size record per node, exact float32 threshold.
            data+=struct.pack("<BHfHH",int(t.feature[n]),int(t.children_left[n]),float(t.threshold[n]),int(t.children_right[n]),0)
    size+=t.node_count
out="""ExpertValues competition_values(const KickoffStyle& x) {
    static constexpr char16_t encoded[] =
"""+pack_weights(data)+""";
    static const auto data=[]{
        std::array<unsigned char,@BYTES@> b{};fly::Packed14Reader read{encoded};for(auto& v:b)v=read.read(8);return b;}();
    static constexpr int offsets[]={@OFFSETS@};
    ExpertValues y{};
    for(int start:offsets){
        const auto base=data.data()+start*11;auto p=base;
        auto word=[](const unsigned char* v){return unsigned(v[0])+256u*v[1];};
        while(*p!=255){float split;std::memcpy(&split,p+3,4);p=base+11*(x[*p]<=split?word(p+1):word(p+7));}
        for(int i=0;i<4;++i){int v=word(p+3+2*i);y[i]+=(v<32768?v:v-65536)/(8192.*16.);}
    }
    return y;
}"""
a.output.write_text(out.replace("@BYTES@",str(len(data))).replace("@OFFSETS@",",".join(map(str,offsets))),encoding="utf8")
print("nodes",size,"bytes",len(data))
