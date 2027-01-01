# Phone grip in real centimetres. The four fingers support the far shell.
# The thumb reaches the receiver, then releases. The entire pose is keyed
# relative to the handset, so changing the lens does not separate the fingers.
from pathlib import Path
import numpy as np,json
from scipy.spatial.transform import Rotation
from scipy.optimize import least_squares
base=Path(__file__).resolve().parent
spec=(base/'passing_fit.py').read_text('utf8')
exec(spec[spec.index('fingers=['):spec.index('C=np.array')])
C=np.array([[0.,1.,0.],[-.8,0.,.6],[.6,0.,.8]])
exec(spec[spec.index('def solve('):spec.index('def score(')])
def case(q):
 ext=np.abs(q)-np.array([.42,3.81,7.96])
 roundedge=np.array([.16,.78,.78])
 curved=np.linalg.norm(np.maximum(ext+roundedge,0)/roundedge,axis=-1)-1.
 return np.where(np.min(np.abs(ext),axis=-1)<.00001,0,np.minimum(ext.max(-1),0)+np.linalg.norm(np.maximum(ext,0),axis=-1))
dst=np.array([[-.75,-3.57,3.7],[-.93,-3.98,1.28],[-.783,-3.99,-1.32],[-.5,-4.12,-4.24],[-1.32,1.44,-4.89]])
p0=np.array([1.89,7.61,-8.62,2,-3,2,
  -4,49,41,-1,1, -6,49,49,0,1, 0,46,42,2,3, 8,51,46,6,1, 17,13,12,20,4],dtype=float)
low=[-1.5,4,-11.5,-30,-32,-44]+[-25,-7,-4,-22,-19]*4+[-42,-48,-28,-25,-45]
high=[5,9.8,-4,37,33,48]+[49,91,69,23,30]*4+[78,68,68,76,68]
d0=np.array([.6,.5,.5,.046,.046,.026]+[.048,.027,.037,.07,.093]*4+[.02,.021,.03,.017,.04])
def score(p):
 z,R,m=solve(p)
 shafts=z[:,:-1,None,:]+(z[:,1:,:]-z[:,:-1,:])[:,:,None,:]*fractions[None,None,:,None]
 gap=case(shafts)-radii
 base0=np.array([p[:3]+np.array([d,0,.6])@R.T for d in [0,1,2,3,4,5]])
 palm=np.array([base0[0]+np.array([j,-.6,h])@R.T for j in np.arange(.5,7,.7) for h in np.arange(-2.5,3.6,1.2)])
 pair=np.linalg.norm(shafts[:3]-shafts[1:4],axis=-1)
 lengths=(p[6:26].reshape(4,5))[:,:3]
 return np.hstack([
  (np.array([[2.9,1.8,1.66]]*4+[[5.5,2.7,3.5]])*(z[:,-1]-dst)).ravel(),
  np.minimum(gap-.12,0).ravel()*7.,
  np.minimum(case(palm)-.72,0)*10,
  np.minimum(pair-np.array([1.77,1.67,1.51])[:,None,None],0).ravel()*5,
  np.maximum(z[:4,1,1]+2.9,0)*3,
  (lengths[1:]-lengths[:3]).ravel()*.029,(p-p0)*d0,
  (z[:4,0,0]-1.86)*1.7, (gap[4,-1,-1]-.08)*7])
q=least_squares(score,p0,bounds=(low,high),ftol=.00000002,max_nfev=210)
print(q.cost,q.nfev)
f=q.x;np.set_printoptions(precision=3,suppress=True);print(f,solve(f)[0])
(base/'mobile_pose.json').write_text(json.dumps(dict(wrist=f[:3].tolist(),palm=f[3:6].tolist(),knuckles=f[6:].reshape(5,5).tolist()),indent=2))