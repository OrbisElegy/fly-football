"""Fit counterfactual movement utility and export the selected GPU checkpoint."""
import argparse
import json
from pathlib import Path
import numpy as np
import torch
from torch import nn

def rows(directory,split,extension,shape):
    arr=[np.fromfile(p,dtype="<f4").reshape(-1,*shape) for p in sorted(directory.glob(f"{split}-*.{extension}"))]
    return torch.as_tensor(np.concatenate(arr),device="cuda")

def export(path,mean,inv,net):
    a=np.concatenate([p.detach().cpu().numpy().ravel() for p in (mean,inv,*net.parameters())]).astype("<f4")
    bits=used=0;out=[]
    for v in a.view("<u4"):
        bits|=int(v)<<used
        used+=32
        while used>=14:
            out.append(chr(0x4e00+(bits&16383)));bits>>=14;used-=14
    if used:out.append(chr(0x4e00+bits))
    literal="\n".join('u"'+''.join(out[i:i+96])+'"' for i in range(0,len(out),96))
    path.write_text(f"""// Own preference model trained from simulated counterfactual target plans.
#define MOVEMENT_LEARNED 1
namespace fly_move {{
inline constexpr char16_t movement_bytes[] =
{literal};
inline std::array<float,options> scores(const std::array<float,inputs>& feature) {{
    static const auto w=[] {{
        std::array<float,{len(a)}> out{{}};
        std::uint64_t bits=0;unsigned used=0;const char16_t* p=movement_bytes;
        for(auto& f:out) {{
            while(used<32) {{bits|=std::uint64_t(*p++-0x4e00u)<<used;used+=14;}}
            const auto word=std::uint32_t(bits);
            std::memcpy(&f,&word,4);bits>>=32;used-=32;
        }}
        return out;
    }}();
    const float* ptr=w.data();
    std::array<float,inputs> x;
    for(int i=0;i<inputs;++i)x[i]=(feature[i]-ptr[i])*ptr[inputs+i];
    ptr+=2*inputs;
    std::array<float,72> a;
    for(int i=0;i<72;++i){{
        float v=ptr[72*inputs+i];
        for(int j=0;j<inputs;++j)v+=x[j]*ptr[i*inputs+j];
        a[i]=std::max(0.f,v);
    }}
    ptr+=72*(inputs+1);
    std::array<float,48> b;
    for(int i=0;i<48;++i){{
        float v=ptr[48*72+i];
        for(int j=0;j<72;++j)v+=a[j]*ptr[i*72+j];
        b[i]=std::max(0.f,v);
    }}
    ptr+=48*(72+1);
    std::array<float,options> y;
    for(int i=0;i<options;++i){{
        float v=ptr[options*48+i];
        for(int j=0;j<48;++j)v+=b[j]*ptr[i*48+j];
        y[i]=v;
    }}
    return y;
}}
inline int choose(const std::array<float,inputs>& x) {{
    auto y=scores(x);
    return int(std::max_element(y.begin(),y.end())-y.begin());
}}
}}
""",encoding="utf8",newline="\n")

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("--data",type=Path,required=True)
    ap.add_argument("--out",type=Path,required=True)
    ap.add_argument("--metrics",type=Path,required=True)
    ap.add_argument("--seed",type=int,default=77561)
    a=ap.parse_args();torch.manual_seed(a.seed)
    train=rows(a.data,"train","tape",(45,));valid=rows(a.data,"val","tape",(45,))
    x=train[:,:44];mu=x.mean(0);inv=x.std(0).clamp_min(.05).reciprocal()
    vx=(valid[:,:44]-mu)*inv;vy=valid[:,44]
    x=(x-mu)*inv;y=train[:,44]
    valnet=nn.Sequential(nn.Linear(44,96),nn.ReLU(),nn.Linear(96,64),nn.ReLU(),nn.Linear(64,1)).cuda()
    opt=torch.optim.AdamW(valnet.parameters(),lr=.0012,weight_decay=.003)
    min_loss=1e9
    for epoch in range(40):
        for i in torch.randperm(len(x),device="cuda").split(1024):
            pred=valnet(x[i]).squeeze(-1)
            loss=(pred-y[i]).square().mean()
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        with torch.no_grad():
            mse=(valnet(vx).squeeze(-1)-vy).square().mean().item()
            if mse<min_loss:
                min_loss=mse;state={k:v.detach().clone() for k,v in valnet.state_dict().items()}
    valnet.load_state_dict(state)
    def fork_data(split):
        v=rows(a.data,split,"fork",(44+11*46,))
        leaves=v[:,44:].reshape(-1,11,46)
        zz=leaves[:,:,:44];g=leaves[:,:,44];dt=leaves[:,:,45]
        with torch.no_grad(): continuation=valnet((zz-mu)*inv).squeeze(-1)
        potential=.88*continuation+.085*zz[:,:,0]+.05*zz[:,:,35].clamp(-1,1)
        utility=g*(1.05-.15*dt)+(1-g.abs())*potential
        return (v[:,:44]-mu)*inv,utility-utility.mean(1,keepdim=True)
    x,y=fork_data("train");vx,vy=fork_data("val")
    net=nn.Sequential(nn.Linear(44,72),nn.ReLU(),nn.Linear(72,48),nn.ReLU(),nn.Linear(48,11)).cuda()
    opt=torch.optim.AdamW(net.parameters(),lr=.0012,weight_decay=.005)
    sched=torch.optim.lr_scheduler.CosineAnnealingLR(opt,T_max=85,eta_min=.00018)
    best=-1e9
    for epoch in range(85):
        for i in torch.randperm(len(x),device="cuda").split(128):
            pred=net(x[i]);pred=pred-pred.mean(1,keepdim=True)
            loss=(pred-y[i]).square().mean()
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        sched.step()
        with torch.no_grad():
            v=net(vx)
            mse=(v-v.mean(1,keepdim=True)-vy).square().mean().item()
            value=vy.gather(1,v.argmax(1)[:,None]).mean().item()
            if value-.4*mse>best:
                best=value-.4*mse;state={k:p.detach().clone() for k,p in net.state_dict().items()}
                metrics=dict(epoch=epoch+1,valid_utility=value,valid_mse=mse,value_mse=min_loss,
                             train_states=len(x),validation=len(vx),baseline=vy[:,0].mean().item(),
                             oracle=vy.max(1).values.mean().item(),gpu=torch.cuda.get_device_name(0))
    net.load_state_dict(state);export(a.out,mu,inv,net)
    a.metrics.write_text(json.dumps(metrics,indent=2),encoding="utf8");print(metrics,flush=True)
if __name__=="__main__":main()
