"""Joint PPO for winning the first ball after an opponent kickoff."""
import argparse
import ctypes as ct
import json
from pathlib import Path
import sys
import time
import numpy as np
import torch
from torch import nn
from torch.nn import functional as F
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"scripts"))
from hanpack import literal
ap=argparse.ArgumentParser()
ap.add_argument("--updates",type=int,default=100)
ap.add_argument("--games",type=int,default=96)
ap.add_argument("--threads",type=int,default=13)
args=ap.parse_args()
N=args.games;T=24
torch.manual_seed(8339);torch.set_num_threads(2)
lib=ct.CDLL(str(root/"v2/pressing_env.so"))
lib.press_init.argtypes=[ct.c_int]*3;lib.press_init.restype=None
lib.press_observe.argtypes=[ct.c_void_p];lib.press_observe.restype=None
lib.press_step.argtypes=[ct.c_void_p]*5;lib.press_step.restype=None
lib.press_init(N,args.threads,527983)
obs=np.zeros((N,2,60),"f4");rs=np.zeros(N,"f4");ds=np.zeros(N,"i4");why=np.empty(N,"i4")
def ptr(x):return ct.c_void_p(x.ctypes.data)
lib.press_observe(ptr(obs))
class Team(nn.Module):
    def __init__(self):
        super().__init__()
        self.body=nn.Sequential(nn.Linear(60,96),nn.Tanh(),nn.Linear(96,64),nn.Tanh())
        self.pi=nn.Linear(64,24);self.v=nn.Linear(64,1)
        nn.init.orthogonal_(self.pi.weight,.04)
    def forward(self,x):
        h=self.body(x);return self.pi(h),self.v(h).squeeze(-1).mean(-1)
net=Team().cuda();opt=torch.optim.Adam(net.parameters(),lr=.001,eps=1e-5)
start=time.monotonic();records=[]
def export():
    raw=np.concatenate([v.detach().cpu().numpy().ravel() for v in [*net.body.parameters(),*net.pi.parameters()]]).astype("<f4")
    code=literal(raw.view("<u4").tolist(),32)
    (root/"v2/pressing_weights.inc").write_text(f"namespace press_data {{constexpr int n={len(raw)};constexpr char16_t w[]=\n{code};\n}}\n",encoding="utf8",newline="\n")
    (root/"runs/pressing-ppo.json").write_text(json.dumps(records,indent=2))
for update in range(1,args.updates+1):
    xs=[];acts=[];lps=[];vs=[];rew=[];done=[];outcomes=np.zeros(5,int)
    for step in range(T):
        x=torch.tensor(obs,device="cuda")
        with torch.no_grad():
            logits,v=net(x);dist=torch.distributions.Categorical(logits=logits);act=dist.sample();lp=dist.log_prob(act).sum(-1)
        a=np.ascontiguousarray(act.cpu().numpy(),dtype="i4")
        lib.press_step(ptr(a),ptr(rs),ptr(ds),ptr(why),ptr(obs))
        outcomes+=np.bincount(why,minlength=5)
        xs.append(x);acts.append(act);lps.append(lp);vs.append(v)
        rew.append(torch.tensor(rs,device="cuda"));done.append(torch.tensor(ds,device="cuda"))
    with torch.no_grad():_,nextv=net(torch.tensor(obs,device="cuda"))
    advantages=[];carry=torch.zeros_like(nextv)
    for i in reversed(range(T)):
        running=1-done[i];delta=rew[i]+.985*nextv*running-vs[i]
        carry=delta+.985*.94*running*carry;advantages.append(carry);nextv=vs[i]
    adv=torch.stack(advantages[::-1]).flatten();ret=adv+torch.cat(vs)
    adv=(adv-adv.mean())/(adv.std()+1e-6)
    oldlp=torch.cat(lps);state=torch.cat(xs);act=torch.cat(acts)
    for epoch in range(4):
        for ix in torch.randperm(len(adv),device="cuda").split(300):
            logits,val=net(state[ix]);dist=torch.distributions.Categorical(logits=logits)
            ratio=(dist.log_prob(act[ix]).sum(-1)-oldlp[ix]).exp()
            loss=-torch.minimum(ratio*adv[ix],ratio.clamp(.83,1.17)*adv[ix]).mean()+.5*F.mse_loss(val,ret[ix])-.014*dist.entropy().mean()
            opt.zero_grad(set_to_none=True);loss.backward();nn.utils.clip_grad_norm_(net.parameters(),1.);opt.step()
    records.append(dict(update=update,lost=int(outcomes[1]),scored=int(outcomes[2]),
                        held=int(outcomes[3]),unresolved=int(outcomes[4]),elapsed_seconds=round(time.monotonic()-start,1)))
    if update%10==0 or update==1:
        export();print(records[-1],flush=True)
export()
