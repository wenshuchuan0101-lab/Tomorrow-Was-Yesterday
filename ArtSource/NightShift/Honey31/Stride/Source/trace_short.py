from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from short import *
for j in range(4):
    pos=[]
    for k in np.arange(101,145,.25):
        t=k-1
        u=clock(t);p=performance(t)
        feet0=p[feet[j]]
        pos.append([k,u,*feet0[0],feet0[0][0]+advance(u),feet0[1],feet0[2]])
    c=np.array(pos)
    da=np.linalg.norm(np.diff(c[:,2:5],2,axis=0),axis=-1)
    bad=np.flatnonzero(da>.99)+1
    z=sorted(set(np.clip(bad[:,None]+np.arange(-1,2),0,len(c)-1).ravel()))
    print('---',feet[j],'\n',c[z,:].round(3))
