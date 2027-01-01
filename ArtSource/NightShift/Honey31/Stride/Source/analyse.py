"""Kinematic validity checks, in the same coordinate frame as the armature."""
from motion import *
def evaluate(fn,d,speed=None):
    verts=[];angles=[];reach=[];nudge=[];pads=[];coords=[]
    for t in range(d+1):
        p=fn(t)
        pos=master_path(t) if speed is None else np.array([speed*t,0,0])
        b=solve(p)
        ground=pos[2] if speed is None and t>=LEAVE+21 else 0.
        reach.append([length(b[k][0]-origin(k,b)) for k in BONES])
        verts.append([p0 for p0,r in b.values()])
        angles.append([r for p0,r in b.values()])
        nudge.append([b[key[:-2]+'Toe'+key[-2:]][0]+pos for key in feet])
        pad=[]
        for key in feet:
            h=key.startswith('Hind')
            b0=key[:-2]+'Toe'+key[-2:];b1=key[:-2]+'Paw'+key[-2:]
            def dist(k,pts):return min(vector_at(k,b,comp(k)+off)[2]+pos[2]-ground for off in pts)
            pad.append(min(dist(b0,[[x,0.,-comp(b0)[2]] for x in (0,4.5)]),
                    dist(b1,[[x,0.,-comp(b1)[2]] for x in (-.82,2.4)])))
        pads.append(pad)
        coords.append([b[k][0] for k in ['ForePaw.L','ForePaw.R','HindPaw.L','HindPaw.R']])
    y=np.array(angles)
    x=np.array(verts)
    ff=np.array(coords)
    angular=np.rad2deg(np.arccos(np.clip(((y[1:]*y[:-1]).sum(axis=(2,3))-1.)/2,-1,1)))
    step=np.linalg.norm(np.diff(x,axis=0),axis=2)
    pads=np.array(pads)
    def high(m,names):
        v=np.max(m,axis=0)
        return '  '.join(('%s %.2f @%d'%(names[j],v[j],m[:,j].argmax()+1)) for j in np.argsort(-v)[:5])
    names=list(b)
    print('angle/step',high(angular,names))
    print('xyz/step',high(step,names))
    print('stretch',high(np.array(reach),list(BONES)))
    print('min pads',pads.min(axis=0).round(3),'at',pads.argmin(axis=0)+1)
    print('pastern min',np.min(np.linalg.norm(ff[:,0:2]-ff[:,2:4],axis=2),axis=0))
    if speed is None:
        notes=np.array(nudge)
        f=np.linalg.norm(np.diff(notes[:,:,:2],axis=0),axis=2)
        rest=(pads[1:]<.015)&(pads[:-1]<.015)
        print('slip at rest',high(f*rest,feet))
        print('slip >.2cm',np.argwhere(f*rest>.2).T)
        print('keys')
        for i in range(198,232,2):
            print('%3d '%(i+1),notes[i,:,0].round(1),pads[i].round(2), 'feet v',f[i].round(1))
def inspect():
    evaluate(roll,LAST)
    evaluate(lambda t:steps(t,'trot'),16,76/16)
    evaluate(lambda t:steps(t,'bound'),14,160/14)
