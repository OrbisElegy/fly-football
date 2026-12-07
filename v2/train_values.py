"""Fit action values to black-box counterfactual outcomes from local games."""
import argparse
import json
from pathlib import Path
import sys

import numpy as np
import torch
from torch import nn
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"scripts"))
from hanpack import literal

def load(files, dense):
    a=np.concatenate([np.fromfile(f,dtype="<f4").reshape(-1,87) for f in files])
    if len(a)%16: raise ValueError("Incomplete group")
    a=torch.from_numpy(a).to("cuda")
    scored=a[:,84].abs()
    y=a[:,84]+(1-scored)*dense*(.55*a[:,85]+.45*a[:,86])
    return a[:,:84],y

def export(model,m,scale,path):
    values=[m,scale,*model.parameters()]
    w=np.concatenate([v.detach().cpu().numpy().ravel() for v in values]).astype("<f4")
    payload=literal(w.view("<u4").tolist(),32)
    path.write_text(f'''// Original fit to simulated next-goal and field-position returns.
namespace kick_model {{
constexpr std::size_t count={len(w)};
constexpr char16_t data[] =
{payload};
inline const std::array<float,count>& weights() {{
    static const auto w=[] {{
        std::array<float,count> out{{}};
        unsigned available=0; std::uint64_t bits=0;
        const char16_t* p=data;
        for(auto& a:out) {{
            while(available<32) {{
                bits|=std::uint64_t(*p++-0x4e00u)<<available;
                available+=14;
            }}
            std::uint32_t word=std::uint32_t(bits);
            std::memcpy(&a,&word,4);
            bits>>=32;available-=32;
        }}
        return out;
    }}();
    return w;
}}
}}
''',encoding="utf-8",newline="\n")

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("--data",type=Path,required=True)
    ap.add_argument("--out",type=Path,required=True)
    ap.add_argument("--metrics",type=Path,required=True)
    ap.add_argument("--dense",type=float,default=.48)
    ap.add_argument("--seed",type=int,default=1059)
    a=ap.parse_args()
    torch.manual_seed(a.seed)
    x,y=load(sorted(a.data.glob("train-*.f32")),a.dense)
    vx,vy=load(sorted(a.data.glob("val-*.f32")),a.dense)
    m=x.mean(0);inv=x.std(0).clamp_min(.04).reciprocal()
    x=((x-m)*inv).reshape(-1,16,84);y=y.reshape(-1,16)
    vx=((vx-m)*inv).reshape(-1,16,84);vy=vy.reshape(-1,16)
    net=nn.Sequential(nn.Linear(84,64),nn.ReLU(),nn.Linear(64,32),nn.ReLU(),nn.Linear(32,1)).cuda()
    opt=torch.optim.AdamW(net.parameters(),lr=.002,weight_decay=.001)
    sched=torch.optim.lr_scheduler.CosineAnnealingLR(opt,100,eta_min=.0002)
    best=-100
    for epoch in range(100):
        for idx in torch.randperm(len(x),device="cuda").split(64):
            pred=net(x[idx]).squeeze(-1);error=pred-y[idx]
            loss=error.square().mean()+2*(error-error.mean(1,keepdim=True)).square().mean()
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        sched.step()
        with torch.no_grad():
            pred=net(vx).squeeze(-1)
            utility=vy.gather(1,pred.argmax(1)[:,None]).mean().item()
            mse=(pred-vy).square().mean().item()
            selection=utility-.25*mse
            if selection>best:
                best=selection;selected=epoch+1
                state={k:v.detach().clone() for k,v in net.state_dict().items()}
                metrics=dict(group_best=utility,mse=mse,baseline=vy[:,0].mean().item(),oracle=vy.max(1).values.mean().item())
    net.load_state_dict(state);export(net,m,inv,a.out)
    metrics.update(train_states=len(x),valid_states=len(vx),options=16,epoch=selected,dense=a.dense,gpu=torch.cuda.get_device_name(0))
    a.metrics.write_text(json.dumps(metrics,indent=2),encoding="utf-8")
    print(metrics,flush=True)
if __name__=="__main__":
    main()
