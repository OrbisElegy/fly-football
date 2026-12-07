"""Fit a small additive tree model for action value in shielded endgames."""
from pathlib import Path
import argparse
import json
import numpy as np
from sklearn.ensemble import HistGradientBoostingRegressor
from sklearn.model_selection import GroupKFold
from threadpoolctl import threadpool_limits

ROOT=Path(__file__).resolve().parent

def load(wing=False):
    files=sorted(ROOT.glob("defense_wing_*.bin" if wing else "defense_finish2_*.bin"))
    size=90
    rows=[]
    for file in files:
        v=np.fromfile(file,np.float32)
        if len(v)>=size:
            rows.append(v[:len(v)//size*size].reshape(-1,90))
    return np.concatenate(rows)

def fit(x,y,depth,limit):
    model=HistGradientBoostingRegressor(max_depth=depth, max_leaf_nodes=limit,
        max_iter=90, min_samples_leaf=9, learning_rate=.085,
        l2_regularization=1.,early_stopping=False,random_state=803)
    return model.fit(x,y,sample_weight=np.where(y==1,10,np.where(y==-1,3,1)))

def export(model,wing=False):
    # Store C++ nodes as three 15-bit limbs each, with an implicit left child.
    # Values are quantized once. Inference stores only relative branch offsets.
    nodes=[];tops=[]
    for tree, in model._predictors:
        tops.append(len(nodes)//3)
        for j,n in enumerate(tree.nodes):
            if n["is_leaf"]:
                val=int(np.clip(np.rint(n["value"]*65536),-32767,32767))
                limbs=[127,val%256,val//256%256]
            else:
                feat=int(n["feature_idx"])
                threshold=int(np.clip(np.rint(n["num_threshold"]*8192),-32767,32767))
                right=int(n["right"])-j
                limbs=[feat+128*right,threshold%256,threshold//256%256]
            nodes.extend(limbs)
    # Narrow offsets/bytes are represented with universal character names only
    # when a native source encoding is unavailable; this file is UTF-8.
    chunks=['"'+''.join(chr(0x4e00+v) for v in nodes[i:i+180])+'"' for i in range(0,len(nodes),180)]
    chunks=['u'+s for s in chunks]
    text='''#pragma once
namespace defense_end_model {
constexpr unsigned short root[]={'''+','.join(map(str,tops))+'''};
constexpr double bias='''+str(float(model._baseline_prediction[0,0]))+''';
constexpr char16_t nodes[]=
'''+ '\n'.join(chunks)+''';
template<class F> inline double score(const F& x) {
    double sum=bias;
    for(unsigned j:root) {
        for(;;) {
            const auto* ptr=nodes+3*j;
            int key=ptr[0]-0x4e00;
            int val=(ptr[1]-0x4e00)+256*(ptr[2]-0x4e00);
            if(val>=32768)val-=65536;
            if(key==127){sum+=val/65536.;break;}
            j+=(x[key%128]*8192.<=val?1:key/128);
        }
    }
    return sum;
}
}
'''
    if wing:
        text=text.replace("defense_end_model","defense_wing_model")
    (ROOT/("defense_wing_weights.inc" if wing else "defense_end_weights.inc")).write_text(text,encoding="utf8")

def main():
    parser=argparse.ArgumentParser();parser.add_argument("--depth",type=int,default=4);parser.add_argument("--leaves",type=int,default=12)
    parser.add_argument("--wing",action="store_true")
    args=parser.parse_args()
    rows=load(args.wing);x,y,groups=rows[:,6:],rows[:,5],rows[:,0]
    rank=np.zeros(len(rows))
    for train,test in GroupKFold(4).split(x,y,groups):
        rank[test]=fit(x[train],y[train],args.depth,args.leaves).predict(x[test])
    summary={}
    for threshold in [-1,.2,.5,.7]:
        vals=[]
        for s in np.unique(groups):
            ii=np.flatnonzero(groups==s);v=0
            for tick in np.unique(rows[ii,1]):
                cand=ii[rows[ii,1]==tick];best=cand[np.argmax(rank[cand])]
                if rank[best]>=threshold:
                    v=y[best];break
            vals.append(v)
        summary[str(threshold)]={"win":vals.count(1),"loss":vals.count(-1),"draw":vals.count(0)}
    export(fit(x,y,args.depth,args.leaves),args.wing)
    result={"groups":len(np.unique(groups)),"rows":len(rows),"crossvalidation":summary,"depth":args.depth,"leaves":args.leaves}
    print(result,flush=True);(ROOT/("defense_wing_fit.json" if args.wing else "defense_end_fit.json")).write_text(json.dumps(result,indent=2))

if __name__=="__main__":
    with threadpool_limits(limits=3): main()
