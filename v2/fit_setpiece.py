"""Smooth paired counterfactual goal outcomes over legal kickoff formations."""
import argparse
import json
from pathlib import Path
import sys
import numpy as np

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"scripts"))
from hanpack import literal

def read():
    rows=[]
    for p in sorted((root/"runs"/"setpiece").glob("*-44.bin")):
        seed=int(p.name[1:].split("-")[0])
        rows.extend((seed+i,r) for i,r in enumerate(np.fromfile(p,"<f4").reshape(-1,173)))
    ids=np.array([s for s,r in rows])
    a=np.stack([r for s,r in rows])
    y=a[:,5:].reshape(-1,84,2)
    return ids,a[:,:3],y[:,:,0],y[:,:,1]

def smooth(query,x,signal,bw):
    out=[]
    for start in range(0,len(query),100):
        delta=query[start:start+100,None,:]-x
        # Left/right kickoffs share geometry, and the front's offset from the ball
        # has a strong effect on the first interception.
        dist=(delta**2).sum(2)+1.5*(delta[:,:,1]-delta[:,:,0])**2+.5*(delta[:,:,2]-delta[:,:,0])**2
        idx=np.argpartition(dist,15,axis=1)[:,:16]
        d=np.take_along_axis(dist,idx,axis=1)
        w=np.exp(-(d-d.min(1,keepdims=True))/(2*bw*bw))
        q=(signal[idx]*w[:,:,None]).sum(1)/w.sum(1,keepdims=True)
        out.append(q.argmax(1))
    return np.concatenate(out)

ap=argparse.ArgumentParser()
ap.add_argument("--bins",type=int,default=35)
args=ap.parse_args()
ids,x,goals,value=read()
train=ids%13!=7
records=[]
for risk in [.5,1.,2.]:
    signal=np.maximum(goals,0)+risk*np.minimum(goals,0)+.10*value
    for bw in [.065,.14,.25,.4]:
        action=smooth(x[~train],x[train],signal[train],bw)
        row=goals[~train][np.arange(len(action)),action]
        records.append(dict(risk=risk,bw=bw,mean=float(row.mean()),
                            score=float((row>0).mean()),concede=float((row<0).mean())))
best=max(records,key=lambda r:r['mean'])
n=args.bins
grid=np.stack(np.meshgrid(*([np.linspace(-1,1,n,dtype=np.float32)]*3),indexing="ij"),-1).reshape(-1,3)
signal=np.maximum(goals,0)+best["risk"]*np.minimum(goals,0)+.10*value
policy=smooth(grid,x,signal,best["bw"])
code=literal(policy.tolist(),7)
(root/"v2"/"setpiece_book.inc").write_text(
    f'namespace setpiece {{\nconstexpr int bins={n};\nconstexpr char16_t book[]=\n{code};\n}}\n',
    encoding="utf-8",newline="\n")
report=dict(total=len(x),development_validation=int((~train).sum()),estimated=best,
            fixed=float(goals[~train,int(goals[train].mean(0).argmax())].mean()),
            oracle=float(goals[~train].max(1).mean()),alternatives=records)
(root/"runs"/"setpiece-fit.json").write_text(json.dumps(report,indent=2))
print({k:v for k,v in report.items() if k!="alternatives"})
