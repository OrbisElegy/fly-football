"""Fit expected game utility of each tactic from the first simultaneous move."""
from pathlib import Path
import argparse
import collections
import json
import math
import sys
import struct
import torch
from torch import nn
from torch.nn import functional as F

def style(states,side,ticks):
    start=states[0]
    def sector(a,b):
        return observed(start,a,b,side)
    return sum((sector(states[t],states[t+1]) for t in range(ticks)),[])

def observed(start,a,b,side):
    s=-1 if start[4]>4000 else 1
    sign=1-2*side
    def body(row,seat):
        x,y,vx,vy,cd=row[7+5*seat:12+5*seat]
        return (12000-x if side else x),y
    team=2*side;front=2-team
    bx=12000-a[3] if side else a[3];by=a[4]
    features=[1 if body(start,team)[0]==5500 else -1,s,(start[4]-4000)*s/600,(body(start,team+1)[1]-4000)*s/600,
              (body(start,front)[1]-4000)*s/600,(body(start,front+1)[1]-4000)*s/600,
              (b[3]-a[3])*sign/800,(b[4]-a[4])*s/800]
    for p in (front,front+1):
        x,y=body(a,p);nx,ny=body(b,p);vx,vy=nx-x-sign*a[9+5*p],ny-y-a[10+5*p]
        features.extend((vx/40,vy*s/40,math.hypot(vx,vy)/40))
        for tx,ty in ((bx,by),(12000,4000),(0,4000)):
            dx,dy=tx-x,ty-y;d=max(1,math.hypot(dx,dy))*40
            features.extend(((dx*vx+dy*vy)/d,s*(dx*vy-dy*vx)/d))
    assert len(features)==26
    return features

def pack_weights(data):
    bits=0;used=0;chars=[]
    for byte in data:
        bits|=int(byte)<<used;used+=8
        while used>=14:chars.append(chr(0x4e00+(bits&16383)));bits>>=14;used-=14
    if used:chars.append(chr(0x4e00+bits))
    return "\n".join('u"'+''.join(chars[i:i+140])+'"' for i in range(0,len(chars),140))

def main():
    p=argparse.ArgumentParser()
    p.add_argument("probes",type=Path);p.add_argument("output",type=Path);p.add_argument("reports",type=Path,nargs=4)
    p.add_argument("--seed",type=int,default=843);p.add_argument("--epochs",type=int,default=180)
    p.add_argument("--ticks",type=int,choices=[1,2],default=1)
    p.add_argument("--focus",type=float,default=1.)
    args=p.parse_args();torch.manual_seed(args.seed)
    payoff=collections.defaultdict(lambda:[[],[],[],[]])
    for e,path in enumerate(args.reports):
        for g in json.loads(path.read_text())["games"]:
            if g["own"]["faults"] or g["opponent"]["faults"]:continue
            d=g["gf"]-g["ga"]
            payoff[g["rival"],g["side"]][e].append(.9*((d>0)-(d<0))+.1*math.tanh(d/4))
    y={k:[sum(v)/(len(v)+1.) for v in scores] for k,scores in payoff.items() if all(scores)}
    rows=[]
    for line in args.probes.open():
        r,seed,side,observations=json.loads(line)
        if (r,side) in y:rows.append((style(observations,side,args.ticks),y[r,side],seed,r))
    assert len(rows)>100
    dev=torch.device("cuda" if torch.cuda.is_available() else "cpu")
    torch.set_num_threads(2)
    x=torch.tensor([r[0] for r in rows],device=dev,dtype=torch.float32)
    target=torch.tensor([r[1] for r in rows],device=dev,dtype=torch.float32)
    weight=torch.tensor([args.focus if r[3] in ("astra","ctl-astra","ctl-neon") else 1. for r in rows],device=dev)
    train=torch.tensor([i for i,r in enumerate(rows) if r[2]%6],device=dev)
    val=torch.tensor([i for i,r in enumerate(rows) if not r[2]%6],device=dev)
    mu=x[train].mean(0);inv=x[train].std(0).clamp_min(.08).reciprocal();x=(x-mu)*inv
    dim=26*args.ticks
    net=nn.Sequential(nn.Linear(dim,96),nn.SiLU(),nn.Linear(96,64),nn.SiLU(),nn.Linear(64,4)).to(dev)
    opt=torch.optim.AdamW(net.parameters(),lr=.0024,weight_decay=.004)
    lr=torch.optim.lr_scheduler.CosineAnnealingLR(opt,args.epochs,eta_min=.00015)
    best=None;besterr=float("inf")
    for epoch in range(args.epochs):
        for idx in train[torch.randperm(len(train),device=dev)].split(256):
            pred=net(x[idx])
            losses=(pred-target[idx]).square().mean(1)+.04*F.cross_entropy(pred*5,torch.softmax(target[idx]*5,1),reduction="none")
            loss=(losses*weight[idx]).sum()/weight[idx].sum()
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        lr.step()
        with torch.no_grad():
            z=net(x[val]);vals=target[val].gather(1,z.argmax(1,keepdim=True)).flatten()
            value=(vals*weight[val]).sum().item()/weight[val].sum().item()
            regret=((target[val].max(1).values-vals)*weight[val]).sum().item()/weight[val].sum().item()
            err=.5*F.mse_loss(z,target[val]).item()+regret
            if err<besterr:
                besterr=err;best=[v.detach().cpu().float().flatten().tolist() for v in net.parameters()]
                metrics=dict(epoch=epoch+1,regret=regret,value=value,mean_squared_error=F.mse_loss(z,target[val]).item())
    arrays=[mu.cpu().tolist(),inv.cpu().tolist(),*best];payload=bytearray()
    for arr in arrays:payload+=struct.pack("<"+str(len(arr))+"e",*arr)
    text="""ExpertValues competition_values(const KickoffStyle& raw) {
    static constexpr char16_t payload[] =
"""+pack_weights(payload)+""";
    static const auto parameters=[]{
        std::array<float,@COUNT@> v{};fly::Packed14Reader reader{payload};
        for(auto& x:v){unsigned h=reader.read(16), exp=(h>>10)&31u, mant=h&1023u;
            x=exp?std::ldexp(float(1024+mant),int(exp)-25):std::ldexp(float(mant),-24);
            if(h&32768)x=-x;}
        return v;
    }();
    auto w=parameters.data();KickoffStyle x{};
    for(size_t i=0;i<x.size();++i)x[i]=(raw[i]-w[i])*w[x.size()+i];w+=2*x.size();
    auto layer=[&](const auto& in,auto& out,bool hidden){
        const auto bias=w+in.size()*out.size();
        for(size_t j=0;j<out.size();++j){float v=bias[j];for(auto z:in)v+=z*(*w++);out[j]=hidden?v/(1.f+std::exp(-v)):v;}
        w=bias+out.size();};
    std::array<float,96>a{};std::array<float,64>b{};ExpertValues result{};
    layer(x,a,true);layer(a,b,true);layer(b,result,false);return result;
}"""
    args.output.write_text(text.replace("@COUNT@",str(len(payload)//2)),encoding="utf8")
    metrics.update(observations=len(rows),train=len(train),held_out=len(val),device=str(dev),
                   gpu=torch.cuda.get_device_name() if dev.type=="cuda" else None,
                   payoff={r+"/"+str(side):v for (r,side),v in y.items()})
    args.output.with_suffix(".json").write_text(json.dumps(metrics,indent=2))
    print({k:v for k,v in metrics.items() if k!="payoff"},flush=True)

if __name__=="__main__":main()
