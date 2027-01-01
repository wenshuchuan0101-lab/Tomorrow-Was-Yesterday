"""Grip optimization against eight physical stamp sections, measured in the actual game scene."""
import numpy as np, json
from pathlib import Path
from scipy.spatial.transform import Rotation
from scipy.optimize import least_squares
base=Path(__file__).resolve().parent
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
 r=matrix('ZYX',p[3:6])
 general=p[6:].reshape(5,5)
 tilt=np.cumsum(general[:,:3],axis=1)
 spread=np.array([general[:,3],general[:,3]+general[:,4]*.5,general[:,3]+general[:,4]]).T
 M=matrix('ZY',np.stack([-tilt,spread],axis=-1).reshape(-1,2)).reshape(5,3,3,3)
 seg=np.einsum('fijk,fik->fij',M,B)
 chain=A[:,None,:]+np.concatenate([np.zeros((5,1,3)),np.cumsum(seg,axis=1)],1)
 return p[:3]+chain@r.T,r,M
fractions=np.linspace(0,1,6)
radii=np.array([.86,.91,.85,.7,1.03])[:,None,None]*np.linspace(1.05,.69,18).reshape(1,3,6)

def distance(x):
 # Signed distance to the lathed handle, from the stamp's bottom centre.
 # Rounded shoulder, stem, bulb and upper finial. The two lowest parts are
 # cylinders, the shaped wooden surfaces were built with flattened spheres.
 r=np.linalg.norm(x[...,:2],axis=-1)
 z=x[...,2]
 def cyl(c,w,h):
  a=r-w;b=np.abs(z-c)-h
  return np.hypot(np.maximum(a,0),np.maximum(b,0))+np.minimum(np.maximum(a,b),0)
 def egg(c,w,h):
  return (np.hypot(r/w,(z-c)/h)-1)*min(w,h)
 a=[cyl(.13,2.81,.13),cyl(.7,2.98,.52),cyl(1.37,2.94,.15),
    egg(2.21,2.69,1.05),cyl(4.26,1.34,2.06),egg(6.7,2.43,3.29),egg(9.24,1.24,.9)]
 return np.minimum.reduce(a)
dst=np.array([[-.13,-2.23,9.15],[-.04,-3.06,7.47],[.68,-2.74,5.56],[.1,-2.32,3.95],[-2.13,-2.36,6.7]])
def grip(p):
 z,R,m=solve(p)
 points=z[:,:-1,None,:]+np.diff(z,axis=1)[:,:,None,:]*fractions[None,None,:,None]
 error=distance(points)-radii
 tips=z[:,-1,:]
 rows=np.array([[i,j,k] for i in (3.,5.4,7.) for j in (-1.19,.3) for k in (-2.36,-.75,1.1,2.86)])
 palm=distance(rows@R.T+p[:3])
 adjacent=np.linalg.norm(points[:3]-points[1:4],axis=-1)
 apart=np.linalg.norm(points[-1].reshape(-1,1,3)-points[:4].reshape(1,-1,3),axis=-1)
 return np.concatenate([
   ((tips-dst)*[1.2,.89,1.1]).ravel(),
   1.4*(error[:,:,::2].min(-1)-.16).ravel(),
   8.*np.minimum(error-.075,0.).ravel(),
   8.*np.minimum(palm-.4,0).ravel(),
   5.*np.minimum(adjacent-1.56,0.).ravel(),
   4.*np.minimum(apart-1.59,0.).ravel(),
   2.4*np.minimum(np.diff(-tips[:4,2])-1.42,0.),
   3.*(error[:,2].min(1)-.05),
   (p-p0)*weights])
p0=np.array([-7.43,3.65,6.51,0.,-1.,-5.,
  18,65,46,3,0, 21,66,56,0,0, 24,70,47,-1,0, 24,71,53,-1,0, 16,3,8,31,18],float)
weights=np.array([.3,.4,.44,.041,.056,.057]+[.026,.022,.027,.05,.045]*4+[.036,.042,.032,.022,.036])
low=[-10,1.4,4.,-25,-32,-26]+[-5,24,10,-14,-18]*4+[-36,-8,-18,-22,-51]
high=[-3,7.,10.,38,19,25]+[58,97,72,17,18]*4+[42,65,55,66,45]
if __name__=='__main__':
 result=least_squares(grip,p0,bounds=(low,high),ftol=0.0000004,max_nfev=138)
 o=result.x
 np.set_printoptions(precision=2)
 print(result.nfev,result.cost,o,solve(o)[0])
 (base/'notary.json').write_text(json.dumps(dict(wrist=o[:3].tolist(),palm=o[3:6].tolist(),knuckles=o[6:].reshape(5,5).tolist()),indent=2))
