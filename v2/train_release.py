"""Distil a public ball-release teacher's alternative rankings into our own features."""
import json
from pathlib import Path
import sys
import numpy as np
import torch
from torch import nn
from torch.nn import functional as F
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/"scripts"))
from hanpack import literal
torch.manual_seed(8189)
torch.set_float32_matmul_precision("high")
def data(group):
    p=sorted((root/"runs/release").glob(group+"-*.bin"))
    raw=np.concatenate([np.fromfile(q,"<f4").reshape(-1,32,110) for q in p])
    z=torch.tensor(raw,device="cuda")
    return z[:,:,:108],z[:,:,108:]
x,y=data("train");vx,vy=data("val")
mu=x.reshape(-1,108).mean(0);inv=x.reshape(-1,108).std(0).clamp_min(.06).reciprocal()
x=(x-mu)*inv;vx=(vx-mu)*inv
net=nn.Sequential(nn.Linear(108,96),nn.ReLU(),nn.Linear(96,64),nn.ReLU(),nn.Linear(64,2)).cuda()
opt=torch.optim.AdamW(net.parameters(),lr=.0015)
schedule=torch.optim.lr_scheduler.CosineAnnealingLR(opt,42,eta_min=.00018)
best=-1e6
for epoch in range(42):
    for idx in torch.randperm(len(x),device="cuda").split(180):
        val,logits=net(x[idx]).unbind(2)
        expected,target=y[idx].unbind(2)
        target=target.pow(2);target=target/target.sum(1,keepdim=True).clamp_min(1e-6)
        loss=F.mse_loss(val,expected)+.3*(-target*F.log_softmax(logits,1)).sum(1).mean()
        opt.zero_grad(set_to_none=True);loss.backward();opt.step()
    schedule.step()
    with torch.no_grad():
        val,logits=net(vx).unbind(2);score=val+.22*logits
        row=score.argmax(1)
        ally=vy[torch.arange(len(vy),device="cuda"),row]
        objective=(ally[:,0]+.8*ally[:,1]).mean().item()
        if objective>best:
            best=objective;state={k:v.clone() for k,v in net.state_dict().items()}
            record=dict(epoch=epoch+1,selected_prior=ally[:,0].mean().item(),selection_overlap=ally[:,1].mean().item(),
                        mse=(val-vy[:,:,0]).square().mean().item())
net.load_state_dict(state)
raw=np.concatenate([v.detach().cpu().numpy().reshape(-1) for v in [mu,inv,*net.parameters()]]).astype("<f4")
code=literal(raw.view("<u4").tolist(),32)
(root/"v2/release_weights.inc").write_text(
    f"namespace release_data {{ constexpr int n={len(raw)};\nconstexpr char16_t blob[]=\n{code};\n}}\n",encoding="utf8",newline="\n")
record.update(training_states=len(y),development_validation_states=len(vy),alternatives_per_state=32,gpu=torch.cuda.get_device_name(0))
(root/"runs/release-fit.json").write_text(json.dumps(record,indent=2))
print(record,flush=True)
