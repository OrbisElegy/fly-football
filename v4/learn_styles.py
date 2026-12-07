"""Calibrate the incumbent opening against observed defensive movement.

Seed-group validation keeps both seats from a game on the same side of the split.
"""
from pathlib import Path
import json
import sys
import numpy as np
import torch
from torch import nn

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"v3"))
from fit_gate import style


def inputs(states,side):
    a=np.array(style(states,side,2),dtype="float32")
    if a[0]>0:a[[6,7,32,33]]=0
    return a


def replay(path,side):
    rows=[]
    for line in path.open(encoding="utf8"):
        if line.startswith("SEED "):seed=int(line.split()[1])
        if line.startswith("S "):
            rows.append(list(map(int,line.split()[1:])))
            if len(rows)==3:return seed,inputs(rows,side)


def main():
    d=ROOT/"runs/v4";rows=[]
    for line in (ROOT/"runs/v3/stylistic-probe.jsonl").open():
        name,seed,side,states=json.loads(line)
        rows.append((seed,inputs(states,side),1.,name))
    for r in json.loads((d/"league-scout/index.json").read_bytes()):
        seed,x=replay(d/"league-scout"/(r["id"]+".txt"),r["seat"])
        rows.append((seed,x,0.,r["name"]))
    for r in (d/"reference").glob("*.txt"):
        head=r.read_text(encoding="utf8").splitlines()[:9]
        us=1-next(int(l.split()[1])//2 for l in head if l.startswith("PLAYER") and l.endswith("PRTS"))
        seed,x=replay(r,us);rows.append((seed,x,0.,"PRTS"))
    for r in d.glob("b_*eeef*.txt"):
        us=int(r.stem[-1]);seed,x=replay(r,us);rows.append((seed,x,0.,"private"))
    # Repeated states from paired experiments count only once.
    rows=list({(r[0],r[1].tobytes(),r[2]):r for r in rows}.values())
    torch.manual_seed(515);torch.set_num_threads(2)
    device=torch.device("cuda" if torch.cuda.is_available() else "cpu")
    x=torch.tensor(np.array([r[1] for r in rows]),device=device)
    y=torch.tensor([r[2] for r in rows],device=device)
    train=torch.tensor([i for i,r in enumerate(rows) if r[0]%5],device=device)
    val=torch.tensor([i for i,r in enumerate(rows) if not r[0]%5],device=device)
    net=nn.Sequential(nn.Linear(52,40),nn.ReLU(),nn.Linear(40,20),nn.ReLU(),nn.Linear(20,1)).to(device)
    opt=torch.optim.AdamW(net.parameters(),lr=.002,weight_decay=.001)
    neg=train[y[train]==0];positive=train[y[train]>0]
    for it in range(520):
        ii=torch.cat((positive[torch.randint(len(positive),(200,),device=device)],
                      neg[torch.randint(len(neg),(95,),device=device)]))
        loss=nn.functional.binary_cross_entropy_with_logits(net(x[ii])[:,0],y[ii])
        opt.zero_grad();loss.backward();opt.step()
    with torch.no_grad():
        pred=(net(x)[:,0]>.0).cpu().numpy()
    for name in ("astra","ctl-astra","neon","ctl-neon","Lite0812","DSN90","yfc7878","PRTS","private"):
        ids=[i for i in val.tolist() if rows[i][3]==name]
        print(name,"incumbent",sum(pred[i] for i in ids),"/",len(ids))
    content=["namespace incumbent_weights {"]
    for i,v in enumerate(net.parameters()):
        raw=v.detach().cpu().numpy().flatten();sc=max(abs(raw))/126.
        content.append("static constexpr signed char w%d[]={%s};"%(i,",".join(map(str,np.rint(raw/sc).astype(int)))))
        content.append("static constexpr float s%d=%.9gf;"%(i,sc))
    content.append("}")
    (ROOT/"v4/style_weights.inc").write_text("\n".join(content)+"\n",encoding="utf8")


if __name__=="__main__":main()
