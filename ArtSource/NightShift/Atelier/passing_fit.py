"""Fit the receiving grip to the bottom edge of the original twelve-part ID.
Axis x points away from the player, y right, z up. Centimetres.
Only emits joint rotations/positions, so the arm skin is unchanged.
"""
import numpy as np, json
from pathlib import Path
from scipy.spatial.transform import Rotation
from scipy.optimize import least_squares
base=Path(__file__).resolve().parent
pieces=np.array(json.loads((base/'badge_parts.json').read_text()))
pieces[:,0,0]*=-1
dst=np.array([[1.12,.4,-3.93],[1.16,-1.38,-4.04],[1.11,-3.06,-5.45],[1.18,-4.87,-7.34],[-1.95,1.65,-4.17]])
# OfficeArms.blend finger MCP offsets, lengths and native splays.
fingers=[
 (7.70,2.52,3.65,2.20,1.65, .064),
 (8.24,.75,3.95,2.50,1.82, .015),
 (7.99,-1.04,3.66,2.27,1.76, -.05),
 (7.04,-2.78,2.82,1.81,1.46, -.16)]
A=np.array([[g[0],.07,g[1]] for g in fingers]+[[2.77,-.76,2.74]])
lens=np.array([list(g[2:5]) for g in fingers]+[[3.05,2.75,2.30]])
d=np.array([[1,-.025,g[5]] for g in fingers])
d/=np.linalg.norm(d,axis=1)[:,None]
B=np.vstack([d[:,None,:]*lens[:4,:,None],np.array([[[1.75,-1.58,1.94],[2.1,-1.22,1.23],[2.06,-.63,.51]]])])
def matrix(ax,p):
 return Rotation.from_euler(ax,p,degrees=True).as_matrix()
C=np.array([[0,1,0],[0,0,1],[1,0,0]])
def solve(p):
 r=matrix('ZYX',p[3:6])@C
 general=p[6:].reshape(5,5)
 tilt=np.cumsum(general[:,:3],axis=1)
 spread=np.array([general[:,3],general[:,3]+general[:,4]*.5,general[:,3]+general[:,4]]).T
 M=matrix('ZY',np.stack([-tilt,spread],axis=-1).reshape(-1,2)).reshape(5,3,3,3)
 seg=np.einsum('fijk,fik->fij',M,B)
 chain=A[:,None,:]+np.concatenate([np.zeros((5,1,3)),np.cumsum(seg,axis=1)],1)
 return p[:3]+chain@r.T,r,M
fractions=np.linspace(0,1,6)
radii=np.array([.86,.91,.85,.7,1.03])[:,None,None]*np.linspace(1.05,.69,18).reshape(1,3,6)
def score(p):
 z,R,m=solve(p)
 shaft=z[:,:-1,None,:]+(z[:,1:,:]-z[:,:-1,:])[:,:,None,:]*fractions[None,None,:,None]
 delta=abs(shaft[:,:,:,None,:]-pieces[:,0])-pieces[:,1]
 clearance=np.sqrt((np.maximum(delta,0)**2).sum(-1))+np.minimum(delta.max(-1),0)
 minclear=(clearance.min(-1)-radii)
 tips=z[:,-1,:]
 adjacent=np.sqrt(((shaft[:3]-shaft[1:4])**2).sum(-1))
 away=z[:4,-2:,0]
 return np.concatenate([
  ((tips-dst)*np.array([2.6,.8,1.])).ravel(),
  6*np.minimum(minclear,0).ravel(),
  2*np.minimum(adjacent-1.46,0).ravel(),
  (p-p0)*weights,
  2.9*np.minimum(away-1.05,0).ravel(),
  np.maximum(z[:4,0,2]+7.86,0)*3,
  np.maximum(z[:3,-1,2]+3.63,0)*1.1,
  [2*min(minclear[4,2].min()-.04,.4),2*min(minclear[0,2].min()-.04,.4)]])
p0=np.array([-4.2,0,-16.,-4,32,4,
  13,16,9,1,.5, 13,20,13,0,1, 15,22,16,-1,-1,
  16,29,19,-3,-2, 4,3,3,20,12],dtype=float)
weights=np.array([.14,.17,.18,.032,.028,.02]+[.028,.031,.036,.039,.038]*4+[.024,.026,.03,.025,.027])
low=[-11,-6,-22,-49,4,-46]+[-14,0,-5,-16,-13]*4+[-31,-22,-24,-45,-48]
high=[1,7,-10,58,72,48]+[65,77,48,16,13]*4+[50,64,68,62,55]
result=least_squares(score,p0,bounds=(low,high),ftol=.00000009,max_nfev=250)
optimal=result.x
np.set_printoptions(precision=2)
print(result.cost,optimal,solve(optimal)[0])
(base/'passing.json').write_text(json.dumps(dict(wrist=optimal[:3].tolist(),palm=optimal[3:6].tolist(),knuckles=optimal[6:].reshape(5,5).tolist()),indent=2))
