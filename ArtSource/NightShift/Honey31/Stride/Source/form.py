"""Honey | 实习生007. Shapes are in drawing centimetres (scaled once on creation).
The volume grids are only used to sculpt continuous anatomical blends. Final
rig, shaders, curves and actions are all native Blender data.
"""
import os, sys, time
from pathlib import Path
import numpy as np
from math import sin,cos,pi,sqrt,radians,atan2,exp
DIR=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(DIR.parent/'Source'/'Libs'))
for folder in ('tmp','Tests'):
    (DIR/folder).mkdir(exist_ok=True)
from scipy.interpolate import PchipInterpolator, CubicSpline
from scipy.ndimage import gaussian_filter
from skimage.measure import marching_cubes
from scipy.spatial import cKDTree

def sat(x):return np.clip(x,0.,1.)
def step(a,b,x):
    t=sat((x-a)/(b-a));return t*t*(3.-2.*t)
def gauss(q,w):return np.exp(-((q/w)**2))
def mix(a,b,t):return a+(b-a)*t
def unit(v):return v/np.maximum(1e-8,np.linalg.norm(v,axis=-1,keepdims=True))
def blend(a,b,r):
    return np.minimum(a,b)-np.maximum(0.,r-np.abs(a-b))**2*(.25/r)
def carve(a,b,r):
    return -blend(-a,b,r)
def ell(x,y,z,c,r):
    return (np.sqrt(((x-c[0])/r[0])**2+((y-c[1])/r[1])**2+((z-c[2])/r[2])**2)-1.)*min(r)
def tilt(x,z,c,a):
    co,si=np.cos(a),np.sin(a)
    return (x-c[0])*co-(z-c[1])*si,(z-c[1])*co+(x-c[0])*si
def spline(t,pts,p='P'):
    ar=np.array(pts,dtype=np.float32)
    ts=np.asarray(t,dtype=np.float32)
    sp=(PchipInterpolator if p=='P' else CubicSpline)(ar[:,0],ar[:,1:])
    return np.moveaxis(sp(np.clip(ts,ar[0,0],ar[-1,0])).astype(np.float32),-1,0)
def loft(t,u,v,pts,fpower=2.,p='P'):
    A,B,S,T=spline(t,pts,p)
    if fpower==2.:
        d=((u-A)/S)**2+((v-B)/T)**2
        d=(np.sqrt(d)-1)*np.minimum(S,T)
    else:
        d=( (np.abs((u-A)/S)**fpower+np.abs((v-B)/T)**fpower)**(1/fpower)-1)*np.minimum(S,T)
    cut=np.maximum(pts[0][0]-t,t-pts[-1][0])
    return np.maximum(cut,d)
def sample(name,func,bounds,h,blur=.40, force=False):
    path=DIR/'tmp'/(name+'_'+str(h)+'.npz')
    shared=DIR.parent/'tmp'/path.name
    if not force and not path.exists() and shared.exists():path=shared
    if path.exists() and not force:
        q=np.load(path);return q['v'],q['f']
    print('SCULPT',name,flush=True)
    ((x0,x1),(y0,y1),(z0,z1))=bounds
    a=np.arange(x0,x1+h*.7,h,dtype='f')[:,None,None]
    b=np.arange(y0,y1+h*.7,h,dtype='f')[None,:,None]
    c=np.arange(z0,z1+h*.7,h,dtype='f')[None,None,:]
    # limit the size of intermediate scalar fields
    sdf=np.empty((a.size,b.size,c.size),dtype=np.float32)
    count=max(4,int(1.e6/b.size/c.size))
    for i in range(0,len(a),count):
        sdf[i:i+count]=func(a[i:i+count],b,c)
    if blur:sdf=gaussian_filter(sdf,sigma=blur)
    v,f,_,_=marching_cubes(sdf,0,spacing=(h,h,h),allow_degenerate=False,gradient_direction='ascent')
    v+=np.array([x0,y0,z0])
    v=v.astype('f');f=f.copy()
    v,f=outward(v,f)
    # one mild tangential relaxation evens out voxel triangle spacing
    r=f.ravel();q=np.roll(f,1,axis=1).ravel()
    den=np.maximum(1,np.bincount(r,minlength=len(v)))
    for it in range(3):
        new=np.column_stack([np.bincount(r,weights=v[q,i],minlength=len(v))/den for i in range(3)])
        v[:]=mix(v,new,.37 if it!=1 else -.14)
    np.savez(path,v=v,f=f)
    print('surface',name,len(v),len(f),flush=True)
    return v,f
def outward(v,f):
    f=np.asarray(f,dtype='i')
    a,b,c=v[f[:,0]],v[f[:,1]],v[f[:,2]]
    if (np.cross(b-a,c-a)*a).sum()<0:f=f[:,::-1].copy()
    return v,f
def normals(v,f):
    a,b,c=v[f[:,0]],v[f[:,1]],v[f[:,2]]
    n=np.cross(b-a,c-a)
    area=np.linalg.norm(n,axis=1)*.5
    q=np.zeros_like(v)
    for i in range(3):np.add.at(q,f[:,i],n)
    return unit(q),area
def barrel(x,y,z):
    # Ground to chest. The lumbar curve rises into the flank, sternum hangs
    # below the elbow. Broad joined scapulae; narrowing toward the croup.
    side=np.abs(y)
    rib=loft(x,y,z,[
        (-38.7,0,46.0,.45,.9),(-37.5,0,45.9,5.2,6.5),
        (-34,0,45.6,10.4,11.9),(-29,0,45.6,13.1,14.0),
        (-24,0,45.4,14.2,15.4),(-18,0,45,13.6,15.8),
        (-11,0,45.5,12.7,14.8),(-6,0,45.0,13,15.1),(1,0,44.3,14,16.9),
        (10,0,44.0,15.25,18.25),(19,0,44.7,14.4,18.85),
        (25,0,45.5,13.4,18.15),(29,0,46.8,12.15,16.9),
        (34,0,48.5,9.4,12.7),(37.4,0,49.8,4.2,6.7),(38.1,0,50.4,.4,.9)],2.08)
    # strengthen the tuck between brisket and abdomen. Keep the lower
    # humerus exposed so a weight shift reads from low and rear views.
    rib+=4.01*step(46.,26.,z)*step(-16.,0.,x)*step(38.,30.,x)
    # nape into a tilted leather collar. use a local truncation for the
    # neckline, well inside the head so the silhouette is free to swing.
    u,w=tilt(x,z,(28.,65.),.342)
    neck=loft(w,u,y,[
        (-31.,-.6,0,3.,3.),(-26.,-1.,0,12,10.),(-18.,-.6,0,17.9,14.1),
        (-11.,-.8,0,16.4,13.3),(-6.1,-.3,0,14.55,12.31),
        (-2.,0.,0,13.04,11.62),(0.,0.,0.,12.79,11.5),(1.9,.0,0.,12.99,11.70),
        (6.,.3,0.,12.7,11.75),(10.,.7,0,11.55,10.2),(15.8,.6,0.,7.5,6.),(18.,0.,0,1.,1.)])
    bb=blend(rib,neck,5.55)
    bb+=1.92*step(43.,29.,z)*step(12.,25.,x)
    # hocks and pasterns are not scaled duplicates of the carpi
    fore=loft(z,x,side,[
        (2,24,10.45,2.3,2.6),(5,23.,10.7,4.47,4.13),(8.1,22.,10.85,4.01,3.65),
        (11.7,21.35,10.8,4.12,3.95),(15.,20.5,10.7,3.98,3.88),
        (21,19.,10.53,4.50,4.11),(27,17.9,10.5,5.44,4.59),
        (31.3,17.6,10.2,6.38,4.89),(38.,19.6,9.4,7.85,5.91),
        (46.,21,8.3,8.25,6.74),(52.,20.,7.7,6.15,6.75),
        (57.5,17,6.6,4.6,4.82),(61.,15.6,6.,1.,1.)])
    hind=loft(z,x,side,[
        (2,-25.4,11.65,2.3,2.55),(5.4,-26.9,11.8,4.13,4.00),(9.5,-28.4,11.95,3.28,3.32),
        (13.35,-29.5,11.98,3.54,3.56),(16.0,-29.0,12,4.05,3.90),
        (20.2,-25.38,11.7,4.52,4.08),(24.8,-21.3,11.4,6.5,5.04),
        (30.8,-19.7,11.3,8.9,5.86),(35.0,-22.4,10.9,10.85,6.67),
        (40.,-23.,10.16,12.,7.02),(46.55,-22.6,9,11.58,7.25),
        (53.,-22.45,8.07,8.99,6.95),(58.,-22.5,6.9,5.21,4.45),(60.1,-22.9,5,.5,.5)])
    fore-=.57*step(23.,7.,z)+.44*gauss(z-26.,6.)
    hind-=.73*step(22.,8.,z)
    bb=blend(bb,fore,2.1)
    bb=blend(bb,hind,4.1)
    # paw pads are modelled separately. Keep a real crease between digits.
    for front,ox,oy in [(True,22.4,10.84),(False,-26.75,11.85)]:
        a=x-ox
        k=side-oy-.052*(x-ox)
        palm=ell(a,k,z,(1.9,0,3.5),(6.33,5.52,4.03))
        heel=ell(a,k,z,(-.56,0,4.9),(3.62,4.,3.05))
        palm=blend(palm,heel,1.3)
        toes=20.
        for j in range(4):
            lateral=(j-1.5)*2.78
            inner=j in (1,2)
            toe=ell(a,k,z,(6.66 if inner else 5.32,lateral,2.43 if inner else 2.3),(3.71 if inner else 3.52,1.82,2.66 if inner else 2.24))
            toes=blend(toes,toe,.34)
        palm=blend(palm,toes,.47)
        palm=carve(palm,z-.48,.65)
        bb=blend(bb,palm,1.63)
    return bb
def head(x,y,z):
    a=np.abs(y)
    # domed skull, stop, supraorbital ridge, cheek, upper jaw
    skull=loft(z,x,y,[
        (66.25,31.2,0,.4,.6),(67.5,32.3,0,6.6,6.3),
        (70.4,33.5,0,10.05,10.3),(75.,33.8,0,12.75,12.9),
        (79.2,33.58,0,14.04,14.42),(82.,33.6,0,14.55,14.59),
        (86.,33.52,0,14.68,14.5),(90.,33.1,0,13.65,13.56),
        (93.95,32.72,0,11.02,11.85),(96.8,32.6,0,7.1,8.54),
        (98.32,32.6,0,2.87,3.44),(98.6,32.6,0,.3,.5)],2.1)
    cheek=ell(x,a,z,(40.6,7.7,78.4),(7.,5.66,6.37))
    skull=blend(skull,cheek,2.7)
    brow=ell(x,a,z,(43.7,6.04,88.42),(4.42,5.49,3.34))
    skull=blend(skull,brow,1.48)
    # slight hollow toward temple below the ear fold
    skull+=.42*gauss(x-38,5.5)*gauss(a-13.,3.25)*gauss(z-85,4.3)
    snout=loft(x,y,z,[
        (38,0,78.2,5,5),(42.,0,78.3,9.35,6.4),(45.,0,78,9.09,5.3),
        (48.,0,77.65,8.61,4.82),(51.4,0,77.55,8.,4.99),
        (54.2,0,77.62,6.42,4.87),(56.6,0,78.22,4.23,3.35),(57.87,0,78.65,.52,.85)],2.31)
    flews=ell(x,a,z,(52.4,3.11,76.38),(5.81,4.6,4.37))
    snout=blend(snout,flews,1.19)
    snout+=.43*gauss(a,.42)*gauss(x-57.42,1.8)*gauss(z-75,3.1)
    skull=blend(skull,snout,2.8)
    # carve the socket from the brow on a slight bias
    so=ell(x,a,z,(46.19,6.25,84.67),(2.48,2.56,2.49))
    skull=carve(skull,so,.86)
    return skull
def nose(x,y,z):
    a=np.abs(y)
    rad=loft(z,x,y,[(76.01,57.96,0,.12,.38),(76.44,57.92,0,1.26,1.64),
        (77.39,57.93,0,1.96,2.95),(78.35,57.85,0,2.21,3.28),
        (79.49,57.68,0,2.42,3.43),(80.43,57.41,0,2.17,3.13),(81.24,57.,0,1.51,2.31),
        (81.65,56.87,0,.23,.36)],2.28)
    u=(x-59.)*.872+(a-2.03)*.49
    v=(a-2.03)*.872-(x-59.)*.49
    flare=ell(x,a,z,(58.01,2.44,78.94),(1.68,1.22,1.41))
    rad=blend(rad,flare,.57)
    nostril=ell(u,v,z,(.12,-.066,78.79),(1.07,1.02,.591))
    slit=ell(u,v,z,(.0,.77,78.48),(.93,.92,.215))
    rad=carve(rad,blend(nostril,slit,.22),.185)
    rad+=.17*gauss(y,.142)*step(79.4,77,z)
    return rad

def jaw(x,y,z):
    return loft(x,y,z,[(39,0,71,1,.3),(41,0,70.8,4.38,2.35),(45.8,0,70.95,6.89,2.05),
        (49.95,0,71.,6.52,2.08),(53.8,0,71.1,4.97,1.99),(55.72,0,71.51,2.78,1.39),(56.22,0,71.68,.3,.28)],2.2)
def ear(x,y,z):
    a=abs(y)
    q=loft(z,x,a,[
      (64.93,30.27,18.2,.4,.36),(66.32,30.38,18.71,3.37,1.66),
      (69.1,30.02,19.36,5.59,2.68),(73.62,29.65,19.38,6.97,3.29),
      (78.,29.78,18.64,7.2,3.54),(82.6,30.12,17.1,6.97,3.61),
      (87.45,30.59,15.26,6.74,3.80),(91.48,31.03,12.4,5.44,3.51),
      (93.23,31.9,10.49,3.1,2.08),(94.1,32.3,9.02,.43,.42)],2.02)
    # outer fold and rolled leading edge
    return q-.83*gauss(z-75.,6.9)+gauss(x-34.2,1.26)*step(67.,77,z)*step(93.,87,z)*.94*step(16.,19.,a)-.36*np.sin((x-31)*1.11+.12*z)*gauss(z-71,8.)
TAIL=[(-33.,0.,53.5),(-38.,0.,54.78),(-43.,0.,54.09),(-48.,0.,52.94),(-52.,0.,52.02),(-56.3,0.,52.65),(-60.6,0.,54.04),(-64.4,0.,56.6),(-67.6,0.,59.39),(-70.43,0.,62.62),(-72.25,0.,65.55)]
def tail_mesh():
    # substructure of the plume. curved core plus the base of the lower feather
    p=np.array(TAIL)
    sp=CubicSpline(np.arange(len(p)),p)
    u=np.linspace(0.,10.,126)
    rad=spline(u,[(0,3.81,4.16),(1,3.52,3.97),(2,3.66,4.15),(3.7,3.6,4.62),(5.2,3.07,4.08),(7,2.25,3.2),(8.7,1.24,1.94),(9.6,.72,.84),(10,.08,.12)])
    tangent=unit(sp(u,1))
    up=np.column_stack([tangent[:,2],tangent[:,1],-tangent[:,0]])
    phase=np.arange(28)*2*pi/28
    r=sp(u)[:,None,:]+(np.cos(phase)[None,:,None]*rad[0,:,None,None])*np.array([0,1,0])+up[:,None,:]*(np.sin(phase)[None,:,None]*rad[1,:,None,None])
    base=grids(len(u),28,wrap=True,flip=False)
    cap0=[[0,i,i+1] for i in range(1,27)]
    j=(len(u)-1)*28
    cap1=[[j,j+i+1,j+i] for i in range(1,27)]
    return r.reshape(-1,3).astype('f'),np.vstack([base,cap0,cap1]).astype('i')
def grids(n,m,wrap=False,flip=False):
    a=np.arange((n-1)*m).reshape(n-1,m)
    c=a+m; b=np.roll(a,-1,1);d=b+m
    if not wrap:a,b,c,d=[s[:,:-1] for s in [a,b,c,d]]
    f=np.stack([a,c,b,b,c,d],-1).reshape(-1,3)
    return f if not flip else f[:,::-1].copy()
def forms(remake=()):
    data={}
    for k,func,b,h in [
        ('Coat',barrel,((-41,46),(-22,22),(-1,87)),.465),
        ('Head',head,((15,62),(-17,17),(64,101)),.237),
        ('Jaw',jaw,((37,58),(-9,9),(67,75)),.19),
        ('Nose',nose,((53,62.5),(-4.5,4.5),(74,83)),.081),
        ('Ear.L',ear,((20.,41.),(6.,25.),(62.,97.)),.285)]:
        data[k]=sample(k,func,b,h,force=(k in remake or 'all' in remake))
    v,f=data['Ear.L'];data['Ear.R']=(v*np.array([1,-1,1],'f'),f[:,::-1].copy())
    data['Tail']=tail_mesh()
    return data
if __name__=='__main__':
    data=forms(sys.argv[1:])
    for k,(v,f) in data.items():
        n,a=normals(v,f);print(k,len(f),int(a.sum()),"edges",len(np.unique(f)),np.round(np.mean((v-v.mean(0))*n,axis=0),2),flush=True)
