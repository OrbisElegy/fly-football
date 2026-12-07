"""Fit a small movement policy on public diagonal-restart possessions, split by seed."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import numpy as np
import torch
from torch import nn

ROOT=Path(__file__).resolve().parents[1]


def samples(path,defend=False):
    rows=[]; episode=[]; seed=None; team=None; age=10000; sign=1; state=[]
    for line in path.read_text(encoding="utf8").splitlines():
        a=line.split()
        if not a:continue
        if a[0]=="SEED":seed=int(a[1])
        elif a[0]=="PLAYER" and a[4]=="PRTS":team=int(a[1])//2
        elif a[0]=="EV" and a[2]=="kickoff":age=10000;episode=[]
        elif a[0]=="EV" and a[2]=="kick" and team is not None and int(a[3])//2!=team:
            if defend and age<220:
                rows.extend(episode)
            age=10000;episode=[]
        elif a[0]=="S":state=list(map(int,a[1:]))
        elif "|" in line and team is not None:
            acts=[list(map(int,p.split())) for p in line.split("|")[1:]]
            seat=1-team if defend else team
            dx=1-2*seat
            t,sa,sb,x,y,vx,vy,*bs=state
            x=12000-x if seat else x
            players=[bs[j:j+5] for j in range(0,20,5)]
            players=players[2:]+players[:2] if seat else players
            actions=acts[seat*2:seat*2+2]
            carry_actions=acts[team*2:team*2+2]
            kx,ky=carry_actions[0][2:4]
            if x==6000 and not vx and not vy and -315<=kx<=-205 and 190<=abs(ky)<=365:
                age=0;sign=1 if ky<0 else -1;episode=[]
            if age>1200:continue
            d=y if sign==1 else 8000-y
            cx=12000-x if defend else x
            if age>26 and min(d-150,(11000-cx+d)*.7071-150,11850-cx)>550:
                age=10000;continue
            if age>28 and max(abs(carry_actions[j][k]) for j in (0,1) for k in (2,3))>320:
                age=10000;continue
            for idx in (0,1):
                p=[players[idx],players[idx^1],players[2],players[3]]
                v=[min(age,32)/32,x/6000-1,(d-150)/2300,vx*dx/300,vy*sign/300,float(idx)]
                for px,py,pvx,pvy,cd in p:
                    rx=(12000-px if seat else px)-x;ry=(py-y)*sign
                    v.extend([np.clip(rx/1300,-4.,4.),np.clip(ry/1300,-4.,4.),
                              pvx*dx/350,pvy*sign/350,cd/5])
                ax,ay,kx,ky,_=actions[idx]
                weight=1. if age<30 or x<11400 else .14
                (episode if defend else rows).append((v,[ax/40,ay*sign/40],weight))
            age+=1
    return seed,rows


def main():
    p=argparse.ArgumentParser()
    p.add_argument("--reference",type=Path,default=ROOT/"runs/v4/reference")
    p.add_argument("--output",type=Path)
    p.add_argument("--defend",action="store_true")
    args=p.parse_args()
    if args.output is None:
        args.output=ROOT/"v4"/("press_weights.inc" if args.defend else "rail_weights.inc")
    train=[];test=[]; seeds=set()
    for f in sorted(args.reference.glob("*.txt")):
        seed,rows=samples(f,args.defend)
        (test if seed%5==0 else train).extend(rows)
        seeds.add(seed)
    device=torch.device("cuda" if torch.cuda.is_available() else "cpu")
    torch.manual_seed(42);torch.set_num_threads(2)
    def unpack(rows):
        return [torch.tensor(np.array(x),dtype=torch.float32,device=device) for x in zip(*rows)]
    a,b,w=unpack(train);vx,vy,vw=unpack(test)
    net=nn.Sequential(nn.Linear(26,56),nn.ReLU(),nn.Linear(56,40),nn.ReLU(),nn.Linear(40,2)).to(device)
    opt=torch.optim.AdamW(net.parameters(),lr=.002,weight_decay=.0004)
    best=1e9; params=None
    for epoch in range(120):
        for batch in torch.randperm(len(a),device=device).split(768):
            err=(net(a[batch])-b[batch]).square().mean(1)
            loss=(err*w[batch]).sum()/w[batch].sum()
            opt.zero_grad();loss.backward();opt.step()
        with torch.no_grad():
            val=(((net(vx)-vy).square().mean(1)*vw).sum()/vw.sum()).item()
            if val<best:best=val;params=[t.detach().cpu().numpy().copy() for t in net.parameters()]
    blocks=[]
    for i,v in enumerate(params):
        scale=max(abs(v.flatten()))/126
        bs=np.rint(v.flatten()/scale).astype(int)
        blocks.append("static constexpr signed char w%d[]={%s};"%(i,",".join(map(str,bs))))
        blocks.append("static constexpr float s%d=%.9gf;"%(i,scale))
    name="press_weights" if args.defend else "rail_weights"
    args.output.write_text("namespace "+name+" {\n"+"\n".join(blocks)+"\n}\n",encoding="utf8")
    print(json.dumps(dict(device=str(device),gpu=torch.cuda.get_device_name() if device.type=="cuda" else None,
        seeds=len(seeds),train=len(a),validation=len(vx),rmse_accel=40*math.sqrt(best),
        sha256=hashlib.sha256(args.output.read_bytes()).hexdigest())))


if __name__=="__main__":main()
