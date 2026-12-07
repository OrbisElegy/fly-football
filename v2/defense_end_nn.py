from pathlib import Path
import numpy as np
import torch
from torch import nn
from torch.nn import functional as F
from sklearn.model_selection import GroupKFold
from defense_finish_model import load
from threadpoolctl import threadpool_limits

def fit(x,y,indices,seed):
    torch.manual_seed(seed)
    mu=x[indices].mean(0);inv=x[indices].std(0).clamp_min(.06).reciprocal()
    z=(x-mu)*inv
    net=nn.Sequential(nn.Linear(z.shape[1],64),nn.LayerNorm(64),nn.SiLU(),nn.Dropout(.08),
                      nn.Linear(64,40),nn.SiLU(),nn.Linear(40,3)).cuda()
    opt=torch.optim.AdamW(net.parameters(),lr=.001,weight_decay=.002)
    sched=torch.optim.lr_scheduler.CosineAnnealingLR(opt,T_max=42,eta_min=.00012)
    for ep in range(42):
        for ix in indices[torch.randperm(len(indices),device='cuda')].split(1520):
            logits=net(z[ix])
            target=(y[ix]+1).long()
            w=logits.new_tensor([3.,1.,8.])[target]
            loss=(F.cross_entropy(logits,target,reduction='none')*w).mean()
            opt.zero_grad(set_to_none=True);loss.backward();opt.step()
        sched.step()
    net.eval()
    with torch.no_grad():
        p=(net(z).softmax(1)/x.new_tensor([3,1,8]))
        p=p/p.sum(1,keepdim=True)
        scores=p[:,2]-.8*p[:,0]
    return scores.cpu().numpy(),(mu,inv,net)

if __name__=="__main__":
  with threadpool_limits(limits=2):
    rows=load();x=torch.tensor(rows[:,6:],device='cuda');y=torch.tensor(rows[:,5],device='cuda')
    groups=rows[:,0];rank=np.zeros(len(rows))
    for fold,(train,test) in enumerate(GroupKFold(4).split(rows,rows[:,5],groups)):
        pred,_=fit(x,y,torch.tensor(train,device='cuda'),222+fold)
        rank[test]=pred[test]
    print("scored",len(rows),flush=True)
    for thr in [-1,.08,.12,.18,.25]:
        vals=[]
        for s in np.unique(groups):
            ii=np.flatnonzero(groups==s); v=0
            for tick in np.unique(rows[ii,1]):
                ind=ii[rows[ii,1]==tick];j=ind[np.argmax(rank[ind])]
                if rank[j]>thr:v=rows[j,5];break
            vals.append(v)
        print(thr,[(np.array(vals)==j).sum() for j in [1,-1,0]],flush=True)
