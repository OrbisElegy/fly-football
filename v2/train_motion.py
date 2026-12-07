"""Fit an opponent transition model to observed accelerations for local rollouts."""
from pathlib import Path
import json,sys
import numpy as np
import torch
from torch import nn
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"scripts"))
from hanpack import literal
ROOT=Path(__file__).resolve().parents[1]
def read(split):
    rows=np.concatenate([np.fromfile(f,dtype="<f4").reshape(-1,46) for f in sorted((ROOT/"runs/rival-motion").glob(split+"-*.f32"))])
    a=torch.from_numpy(rows).cuda()
    return a[:,:44],a[:,44:]
def main():
    torch.manual_seed(8903)
    x,y=read("train");vx,vy=read("val")
    mu=x.mean(0);scale=x.std(0).clamp_min(.06).reciprocal()
    x=(x-mu)*scale;vx=(vx-mu)*scale
    model=nn.Sequential(nn.Linear(44,64),nn.ReLU(),nn.Linear(64,32),nn.ReLU(),nn.Linear(32,2)).cuda()
    opt=torch.optim.AdamW(model.parameters(),lr=.002)
    sched=torch.optim.lr_scheduler.CosineAnnealingLR(opt,60,eta_min=.0002)
    best=10
    for ep in range(60):
        for i in torch.randperm(len(x),device="cuda").split(2048):
            z=model(x[i]);loss=(z-y[i]).square().mean()
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        sched.step()
        with torch.no_grad():
            err=(model(vx)-vy).square().mean().sqrt().item()
            if err<best:
                best=err;best_state={k:v.detach().clone() for k,v in model.state_dict().items()}
    model.load_state_dict(best_state)
    w=np.concatenate([t.detach().cpu().numpy().ravel() for t in (mu,scale,*model.parameters())]).astype("<f4")
    (ROOT/"v2/rival_weights.inc").write_text('namespace rival_data {\nconstexpr int count='+str(len(w))+';\nconstexpr char16_t data[] =\n'+literal(w.view("<u4").tolist(),32)+';\n}\n',encoding="utf-8",newline="\n")
    result=dict(train=len(x),val=len(vx),component_rmse=best*40,gpu=torch.cuda.get_device_name())
    (ROOT/"runs/rival-motion-fit.json").write_text(json.dumps(result,indent=2),encoding="utf-8")
    print(result)
if __name__=="__main__":main()
