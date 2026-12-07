from pathlib import Path
import numpy as np
from sklearn.ensemble import ExtraTreesClassifier, HistGradientBoostingClassifier
from sklearn.model_selection import GroupKFold

files = sorted(Path("v2").glob("defense_finish2_*.bin"))
data = np.concatenate([np.fromfile(p, np.float32) for p in files]).reshape(-1,90)
x, y = data[:,6:], data[:,5].astype(int)
print("data", data.shape, "win/draw/loss", [(y==j).sum() for j in [1,0,-1]])
for t in np.unique(data[:,1]):
    part = data[data[:,1]==t]
    print("t", int(t), "winning",int((part[:,5]>0).sum()), "shots", np.unique(part[part[:,5]>0,2].astype(int),return_counts=True))
ranked=np.zeros(len(y))
for fold,(train,test) in enumerate(GroupKFold(4).split(x,y,data[:,0])):
    model=ExtraTreesClassifier(n_estimators=64,max_depth=13,min_samples_leaf=4,class_weight={0:1.,1:7.,-1:3.},n_jobs=3,random_state=fold)
    model.fit(x[train],y[train])
    pred=model.predict_proba(x[test]); ranked[test]=pred[:,2]-.75*pred[:,0]
for minval in [-100,0.1,0.25,0.45]:
    result=[]
    for seed in np.unique(data[:,0]):
        ii=np.flatnonzero(data[:,0]==seed)
        used=0
        for t in np.unique(data[ii,1]):
            at=ii[data[ii,1]==t]; j=at[np.argmax(ranked[at])]
            if ranked[j]>=minval:
                used=y[j]
                break
        result.append(used)
    print("threshold",minval,"endings",np.unique(result,return_counts=True))
