"""Fit the one-shot goal probability on counterfactual high-possession releases."""
import argparse
import json
from pathlib import Path
import numpy as np
import torch
from torch import nn
from torch.nn import functional as F

ap=argparse.ArgumentParser();ap.add_argument("--dir",type=Path,required=True);ap.add_argument("--out",type=Path,required=True)
a=ap.parse_args();torch.manual_seed(9027)
def load(split):
    files=sorted(a.dir.glob(f"{split}-*.bin"))
    data=np.concatenate([np.fromfile(p,dtype='<f4').reshape(-1,53) for p in files])
    return torch.from_numpy(data).cuda()
train,val=load("train"),load("val")
x,y=train[:,:52],train[:,52];vx,vy=val[:,:52],val[:,52]
mu=x.mean(0);inv=x.std(0).clamp_min(.05).reciprocal();x=(x-mu)*inv;vx=(vx-mu)*inv
net=nn.Sequential(nn.Linear(52,96),nn.ReLU(),nn.Linear(96,64),nn.ReLU(),nn.Linear(64,24),nn.ReLU(),nn.Linear(24,1)).cuda()
optim=torch.optim.AdamW(net.parameters(),lr=.002,weight_decay=.001)
sched=torch.optim.lr_scheduler.CosineAnnealingLR(optim,T_max=72,eta_min=.00009);best=10
for ep in range(72):
    for i in torch.randperm(len(x),device="cuda").split(2048):
        out=net(x[i]).flatten();loss=F.binary_cross_entropy_with_logits(out,y[i])
        optim.zero_grad(set_to_none=True);loss.backward();optim.step()
    sched.step()
    with torch.no_grad():
        p=net(vx).flatten();bce=F.binary_cross_entropy_with_logits(p,vy).item()
        if bce<best:
            best=bce;state={k:v.clone() for k,v in net.state_dict().items()}
            sorted_y=vy[p.argsort()];ranks=torch.arange(1,len(vy)+1,device="cuda")
            npos=vy.sum();auc=((sorted_y*ranks).sum()-npos*(npos+1)/2)/(npos*(len(vy)-npos))
            metrics=dict(epoch=ep+1,bce=bce,auc=auc.item(),train=len(x),valid=len(vx),base=vy.mean().item(),
                         top5=vy[p>=p.quantile(.95)].mean().item(),gpu=torch.cuda.get_device_name())
net.load_state_dict(state)
with torch.no_grad():
    probabilities=net(vx).flatten().sigmoid().cpu().numpy()
raw_valid=val.detach().cpu().numpy()
fixed=raw_valid[:,[0,1,6,7,8,9,10,11,19,20,21,22,30,31,32,33,41,42,43,44]]
starts=np.r_[0,1+np.where(np.any(fixed[1:]!=fixed[:-1],axis=1))[0],len(fixed)]
groups=[]
for l,r in zip(starts,starts[1:]):
    if r-l<=1:continue
    q=probabilities[l:r];hits=raw_valid[l:r,52];best_idx=int(q.argmax())
    geometric=np.minimum(raw_valid[l:r,35],raw_valid[l:r,46])
    groups.append([float(hits[best_idx]),float(hits[geometric.argmax()]),float(hits.max()),float(q[best_idx])])
grouped=np.array(groups)
metrics.update(grouped_states=len(groups),model_top=grouped[:,0].mean(),geometric_top=grouped[:,1].mean(),
               oracle=grouped[:,2].mean(),likely_finish=float(grouped[grouped[:,3]>.45,0].mean()))
arrs=[a.detach().cpu().numpy().flatten() for a in (mu,inv,*net.parameters())]
scales=[max(abs(v).max()/32767,1e-12) for v in arrs]
raw=np.concatenate([np.rint(v/s).clip(-32767,32767).astype('<i2').view('<u2') for v,s in zip(arrs,scales)])
bits=used=0;chars=[]
for w in raw:
    bits|=int(w)<<used;used+=16
    while used>=14:chars.append(chr(0x4e00+(bits&16383)));bits>>=14;used-=14
if used:chars.append(chr(0x4e00+bits))
literal="\n".join('u"'+''.join(chars[i:i+108])+'"' for i in range(0,len(chars),108))
lengths=', '.join(str(len(v)) for v in arrs);fac=', '.join(f"{s:.12e}f" for s in scales)
a.out.write_text(f"""// Counterfactual direct-finishing probabilities in our own carry positions.
#define FLY_CARRIAGE_SCORER 1
namespace carriage_scoring {{
inline constexpr char16_t encoded[] =
{literal};
inline const std::array<float,{len(raw)}>& params() {{
    static const auto decoded=[] {{
        std::array<float,{len(raw)}> data{{}};
        const char16_t* p=encoded;std::uint64_t bits=0;int n=0,used=0;
        constexpr int lens[]={{{lengths}}};constexpr float factors[]={{{fac}}};
        for(int j=0;j<{len(arrs)};++j)for(int i=0;i<lens[j];++i){{
            while(used<16){{bits|=std::uint64_t(*p++-0x4e00u)<<used;used+=14;}}
            int v=int(bits&65535);bits>>=16;used-=16;data[n++]=(v<32768?v:v-65536)*factors[j];
        }}
        return data;
    }}();return decoded;
}}
template<size_t I,size_t O> inline void linear(const std::array<float,I>& in,std::array<float,O>& out,const float*& p,bool relu=true) {{
    for(size_t i=0;i<O;++i){{float z=p[I*O+i];for(size_t k=0;k<I;++k)z+=in[k]*p[i*I+k];out[i]=relu?std::max(0.f,z):z;}}
    p+=O*(I+1);
}}
inline double estimate(Features x) {{
    const auto* p=params().data();for(int i=0;i<nf;++i)x[i]=(x[i]-p[i])*p[nf+i];p+=2*nf;
    std::array<float,96> a;std::array<float,64> b;std::array<float,24> c;std::array<float,1> o;
    linear(x,a,p);linear(a,b,p);linear(b,c,p);linear(c,o,p,false);
    return 1./(1.+std::exp(-std::clamp(o[0],-18.f,18.f)));
}}
}}
""",encoding="utf8",newline="\n")
a.out.with_name("movement_carryshot_fit.json").write_text(json.dumps(metrics,indent=2),encoding="utf8")
print(metrics)
