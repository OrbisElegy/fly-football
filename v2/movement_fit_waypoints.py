"""Supervise future physical player positions on the local finalist's trajectories."""
import argparse
from pathlib import Path
import json
import numpy as np
import torch
from torch import nn
from torch.nn import functional as F

def load(directory,split):
    a=np.concatenate([np.fromfile(f,dtype="<f4").reshape(-1,120) for f in sorted(directory.glob(split+"-*.demo"))])
    t=torch.from_numpy(a).cuda()
    return t[:,:112],t[:,112:]
def export(net,mu,inv,out):
    # Symmetric int16 per matrix or bias vector. Rebuild float32 once at startup.
    blobs=[]
    for tensor in (mu,inv,*net.parameters()):
        x=tensor.detach().cpu().numpy().flatten()
        scale=max(float(np.abs(x).max())/32767,1e-12)
        vals=np.rint(x/scale).clip(-32767,32767).astype("<i2")
        blobs.append((scale,vals))
    raw=np.concatenate([x.view("<u2") for _,x in blobs])
    bits=used=0;chars=[]
    for v in raw:
        bits|=int(v)<<used;used+=16
        while used>=14:chars.append(chr(0x4e00+(bits&16383)));used-=14;bits>>=14
    if used:chars.append(chr(0x4e00+bits))
    literal="\n".join('u"'+''.join(chars[i:i+100])+'"' for i in range(0,len(chars),100))
    lens=", ".join(str(len(x)) for _,x in blobs);scales=", ".join(f"{s:.12e}f" for s,_ in blobs)
    out.write_text(f"""// Own physical-waypoint forecaster fitted on future positions in local games.
#define FLY_WAYPOINT_FITTED 1
namespace fly_move {{
inline constexpr char16_t waypoint_blob[] =
{literal};
inline const std::array<float,{len(raw)}>& waypoint_parameters() {{
    static const auto weights=[] {{
        std::array<float,{len(raw)}> w{{}};
        constexpr int lengths[]={{{lens}}};
        constexpr float scales[]={{{scales}}};
        const char16_t* p=waypoint_blob;
        std::uint64_t bits=0;unsigned used=0;int n=0;
        for(int block=0;block<{len(blobs)};++block) for(int i=0;i<lengths[block];++i) {{
            while(used<16){{bits|=std::uint64_t(*p++-0x4e00u)<<used;used+=14;}}
            int value=int(bits&65535);bits>>=16;used-=16;
            w[n++]=(value<32768?value:value-65536)*scales[block];
        }}
        return w;
    }}();
    return weights;
}}
template<size_t I,size_t O> inline void waypoint_layer(const std::array<float,I>& x,std::array<float,O>& y,const float*& p,bool last=false) {{
    for(size_t i=0;i<O;++i){{
        float v=p[O*I+i];
        for(size_t j=0;j<I;++j)v+=x[j]*p[i*I+j];
        y[i]=last?v:std::max(v,0.f);
    }}
    p+=O*(I+1);
}}
inline std::array<float,8> waypoint(const WaypointFeatures& obs) {{
    auto* p=waypoint_parameters().data();
    std::array<float,waypoint_inputs> x;
    for(int i=0;i<waypoint_inputs;++i)x[i]=(obs[i]-p[i])*p[waypoint_inputs+i];
    p+=2*waypoint_inputs;
    std::array<float,128> a;std::array<float,96> b;std::array<float,64> c;std::array<float,8> out;
    waypoint_layer(x,a,p);waypoint_layer(a,b,p);waypoint_layer(b,c,p);waypoint_layer(c,out,p,true);
    return out;
}}
}}
""",encoding="utf8",newline="\n")
def main():
    ap=argparse.ArgumentParser();ap.add_argument("--data",type=Path,required=True);ap.add_argument("--out",type=Path,required=True)
    ap.add_argument("--metrics",type=Path,required=True);ap.add_argument("--epochs",type=int,default=72)
    a=ap.parse_args();torch.manual_seed(46179)
    x,y=load(a.data,"train");vx,vy=load(a.data,"val")
    mu=x.mean(0);inv=x.std(0).clamp_min(.045).reciprocal();x=(x-mu)*inv;vx=(vx-mu)*inv
    net=nn.Sequential(nn.Linear(112,128),nn.ReLU(),nn.Linear(128,96),nn.ReLU(),nn.Linear(96,64),nn.ReLU(),nn.Linear(64,8)).cuda()
    opt=torch.optim.AdamW(net.parameters(),lr=.0018,weight_decay=.001)
    sched=torch.optim.lr_scheduler.CosineAnnealingLR(opt,T_max=a.epochs,eta_min=.00011)
    best=100
    for epoch in range(a.epochs):
        for i in torch.randperm(len(x),device="cuda").split(2048):
            pred=net(x[i])
            loss=F.smooth_l1_loss(pred,y[i],beta=.24)
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        sched.step()
        with torch.no_grad():
            p=net(vx);mse=(p-vy).square().mean().item()
            if mse<best:
                best=mse;state={k:v.detach().clone() for k,v in net.state_dict().items()}
                metrics=dict(epoch=epoch+1,rmse=best**.5,
                    cosine=[F.cosine_similarity(p[:,i:i+2],vy[:,i:i+2],dim=1).mean().item() for i in (0,2,4,6)],
                    rows=len(x),valid_rows=len(vx),gpu=torch.cuda.get_device_name(0))
    net.load_state_dict(state);export(net,mu,inv,a.out);a.metrics.write_text(json.dumps(metrics,indent=2),encoding="utf8");print(metrics)
if __name__=="__main__":main()
