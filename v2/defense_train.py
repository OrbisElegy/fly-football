"""Fit an opponent-release distribution to local actions under independent state perturbations."""
import argparse
import base64
import json
from pathlib import Path
import numpy as np
import torch
from torch import nn

ROOT=Path(__file__).resolve().parent

def rows(paths):
    return torch.from_numpy(np.concatenate([np.fromfile(p,np.float32).reshape(-1,51) for p in paths])).cuda()

def anchors(x):
    bx=6000*(x[:,0]+1);y=4000*x[:,1]
    dx=torch.stack([-bx,-bx,-bx,7000*x[:,13],bx*0],1)
    dy=torch.stack([-y,3850-y+3850/.8,-3850-y-3850/.8,5000*x[:,14],y*0],1)
    v=torch.stack([dx,dy],2)
    speed=torch.tensor([1,1,1,.78,0],device=x.device)
    return v/v.norm(dim=2,keepdim=True).clamp_min(1)*speed[None,:,None]

def save(model,mean,inv):
    chunks=[];scales=[];biases=[]
    to_np=lambda v:v.detach().cpu().numpy().astype(np.float32)
    for layer in list(model)[::2]:
        w=to_np(layer.weight)
        s=np.maximum(np.abs(w).max(1)/127,1.e-8)
        chunks.append(np.rint(w/s[:,None]).astype(np.int8).tobytes())
        scales.extend(s);biases.extend(to_np(layer.bias))
    text=base64.b64encode(b''.join(chunks)).decode()
    out=['#pragma once','namespace defense_forecast {','constexpr char blob[] =']
    out.extend('"'+text[i:i+120]+'"' for i in range(0,len(text),120))
    out[-1]+=';'
    for k,a in dict(feature_mean=to_np(mean),feature_inverse=to_np(inv),scales=scales,biases=biases).items():
        out.append('constexpr float '+k+'[] = {'+','.join(f'{v:.8e}f' for v in a)+'};')
    (ROOT/'defense_weights.inc').write_text('\n'.join(out)+'\n}\n',encoding='ascii')

def run():
    ap=argparse.ArgumentParser();ap.add_argument('--epochs',type=int,default=68);args=ap.parse_args()
    torch.manual_seed(7713)
    all_data=sorted(ROOT.glob('defense_[0-9]*.bin'))
    valid=rows([p for p in all_data if p.stem.startswith('defense_7')])
    train=rows([p for p in all_data if not p.stem.startswith('defense_7')])
    x=train[:,3:];y=train[:,1:3]; anchor=anchors(x);mean=x.mean(0);inv=1/x.std(0).clamp_min(.12);x=(x-mean)*inv
    vx=valid[:,3:];vy=valid[:,1:3];va=anchors(vx);vx=(vx-mean)*inv
    model=nn.Sequential(nn.Linear(48,96),nn.ReLU(),nn.Linear(96,80),nn.ReLU(),nn.Linear(80,15)).cuda()
    model[-1].weight.data.mul_(.1);model[-1].bias.data.zero_()
    optimizer=torch.optim.AdamW(model.parameters(),lr=.0016,weight_decay=.00015)
    schedule=torch.optim.lr_scheduler.CosineAnnealingLR(optimizer,args.epochs,eta_min=.00015)
    rng=torch.Generator(device='cuda').manual_seed(68)
    best=1e9
    print('data',len(x),len(vx),'GPU',torch.cuda.get_device_name(),flush=True)
    for epoch in range(args.epochs):
        for ix in torch.randperm(len(x),generator=rng,device=x.device).split(1024):
            out=model(x[ix]);logits=out[:,:5];res=out[:,5:].reshape(-1,5,2);pred=anchor[ix]+res
            d=(pred-y[ix,None,:]).square().sum(-1)
            sigma=.16-max(0,min(1,(epoch-6)/24))*.075
            loglik=torch.log_softmax(logits,1)-.5*d/(sigma**2)
            loss=(-torch.logsumexp(loglik,1)*(1+train[ix,0]*1.5)).mean() + .014*res.square().mean()
            optimizer.zero_grad(set_to_none=True);loss.backward();optimizer.step()
        schedule.step()
        if epoch%4==0 or epoch==args.epochs-1:
            with torch.no_grad():
                out=model(vx);pr=out[:,:5].softmax(1);idx=pr.argmax(1);v=va+out[:,5:].reshape(-1,5,2)
                errors=800*(v-vy[:,None,:]).norm(dim=-1)
                top=errors[torch.arange(len(vx),device='cuda'),idx]
                real=valid[:,0]>0
                near=errors.min(dim=1).values
                nll= -torch.logsumexp(torch.log_softmax(out[:,:5],1)-.5*(errors/95).square(),1)
                metric=.35*nll[real].mean().item()+.65*nll.mean().item()
                if metric<best:
                    best=metric
                    save(model,mean,inv)
                    info={'rows':len(train),'validation':len(valid),'real_validation':int(real.sum()),'epoch':epoch+1,
                          'top_vector_error_game':top[real].mean().item(),'top_vector_error_all':top.mean().item(),
                          'best_of_five_error_game':near[real].mean().item(),'best_of_five_error_all':near.mean().item(),
                          'top_within_100_game':(top[real]<100).float().mean().item(),'direct_error_game':(800*(va[real,0]-vy[real]).norm(dim=1)).mean().item(),
                          'nll':metric,'gpu':torch.cuda.get_device_name()}
                    (ROOT/'defense-model.json').write_text(json.dumps(info,indent=2)+'\n')
                if epoch%16==0 or epoch==args.epochs-1: print(epoch+1,metric,'best',info,flush=True)
if __name__=='__main__':run()
