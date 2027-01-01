"""Direction fields and a pigment map; both the skin and the groom use this."""
from form import *

def col(h):
    c=np.array([int(h[i:i+2],16)/255 for i in (0,2,4)],dtype='f')
    return ((c+.055)/1.055)**2.4
def tint(c,s,t):
    return mix(c,col(s) if type(s) is str else s,t[:,None])
def vec(x,y,z):
    return np.stack(np.broadcast_arrays(x,y,z),1).astype('f')
def dot(v,w):
    return (v*w).sum(axis=-1)
def smoothnoise(v):
    x,y,z=v.T
    return np.sin(x*1.31+z*.79+y*.41+np.cos(z*.89-x))*np.cos(y*1.6+.41*z-.33*x)+.42*np.sin(.38*x+1.83*y-.83*z)+.28*np.cos(2.01*x-.87*y-.27*z)
def rough(v):
    return vec(smoothnoise(v),smoothnoise(v+3.464),smoothnoise(v-13.731))

def paint(k,v,n=None):
    x,y,z=v.T; a=abs(y); side=np.sign(y);sz=len(v)
    cloud=smoothnoise(v/6.3)
    grain=smoothnoise(v/1.85)
    t=0.45*cloud+.15*grain
    zero=x*0;one=zero+1
    c=np.repeat(col('C88C56')[None,:],sz,axis=0)
    length=one*.85
    lift=one*.45
    scatter=one*.92
    clump=one*.73
    cover=one
    fly=one
    eye=None
    if k=='Coat':
        u,w=tilt(x,z,(28.,65.),.342)
        c=tint(c,'C18C57',step(36.,57.,z)*(.66+.108*cloud))
        c=tint(c,'E3B476',step(39.,18.,z+t*3.2)*.89)
        c=tint(c,'FFD49A',step(14.,3.,z+t*1.76)*.57)
        bib=step(19.,35.,x+t)*step(21,42,z)*step(15.3,7.,a)*.97
        belly=step(43.,30.,z+t*1.35)*gauss(x-1,15)*.75
        loin=step(-21,-35,x+t)*step(57.,29.,z)*step(9.5,24.,z)*.49
        c=tint(c,'F9C785',np.maximum(np.maximum(bib,belly),loin))
        c=tint(c,'FFD49B',step(11.,4.0,a)*step(37.,19.,z)*.68)
        # feathering and optical creases between toes
        cleft=step(4.6,1.7,z)*(.25+.74*step(.0,-.88,n[:,2])) if n is not None else 0
        # withers curl over the shoulder, hair along the barrel follows ribs
        dx=-.8-.24*gauss(z-51,13.)
        dy=side*(.16+.25*step(49,59,z))
        dz=-.7-.39*gauss(z-40.,11.)
        topline=step(46.,61,z)
        dx=mix(dx,-1.49,topline)
        dz=mix(dz,-.17,topline)
        rear=step(-2.,-15.,x); front=1.-rear
        limb=step(42.,26.,z)
        feathers=step(-24.,-35.,x)*step(11.,27.,z)*step(51,32,z)
        legDir=front*(-.23+.38*step(15.,8.,z))+rear*(-.59+.75*step(16.,6.,z))
        dx=mix(dx,legDir,limb)
        dz=mix(dz,-1.,limb)
        dy=mix(dy,.12*side,limb)
        # whorl over the stifle
        f=gauss(x+23.,10.)*gauss(z-40,12.)*step(6,15,a)
        dx+=f*(.86+.085*(40.-z))
        dz+=f*.3
        ruff=step(7,26,x)*step(35.,57.,z)
        chest=step(19.,30.,x)*step(11.,4.,a)*step(22.,29.,z)
        dx=mix(dx,-.87,ruff)+1.19*chest
        dz=mix(dz,-1.22+.97*topline,ruff)+.085*chest
        dy+=.56*ruff*topline*side
        dy+=.23*chest*side
        paw=step(9.5,4.7,z)
        dx=mix(dx,.79,paw)
        dy=mix(dy,side*(a-np.where(x>0,11.04,12.1))*.124,paw)
        # A crest parts to either side instead of sticking up on the withers.
        edge=step(45.,63.,z)*step(-8.,-23.,x)
        dy+=edge*.91*np.tanh(.47*y)
        dz-=edge*.61
        dx+=edge*.33
        direction=vec(dx,dy,dz)
        # close pile on toes and forelegs, broken open guard locks over nape,
        # over soft trousers and under the neck; tuck roots under leather.
        length=2.38+step(13.,38.,z)*(1.69+1.49*rear)+1.23*topline+.92*ruff+2.21*feathers+1.21*chest
        length=mix(length,1.35,paw)
        length+=.76*edge+step(3.,10.,z)*step(28.,16.,z)*rear*.71
        # The fleece shortens under the brisket and at the waist where
        # the knee comes forward. Keep the feathering behind the stifle.
        tuckfur=step(-20.,-6.,x)*step(17.,3.,x)*step(44.,31.2,z)
        length*=1.-.39*tuckfur
        dx-=.52*tuckfur
        direction=vec(dx,dy,dz)
        lift=.373+.127*step(9.,39.,z)+.125*feathers
        pocket=step(4.05,1.05,abs(w))
        length=mix(length,.23,pocket)
        length*=1-.68*step(1.45,6.,w)*step(11.,7.6,w)*step(11.,3.,-u)
        cover=step(.65,1.36,abs(w))*step(.45,1.16,z)*step(13.,5.5,w)
        length*=step(.4,2.45,z)*.43+.57
        clump=.343+.268*step(11,39,z)
        fly=.64+step(16.,32.,z)*.41
        scatter=.84+feathers*.18
    elif k=='Head':
        # radial flow around the stop, out over the cheeks, back from the crown
        eye=np.sqrt(((z-84.70)/.935)**2+((a-6.29)/1.06)**2)
        gate=step(38.,43.,x)
        muzzle=step(43.,52.,x+.11*cloud)*step(85.,80.,z+t)
        brow=gauss(a-6.4,4.05)*gauss(z-88.04,2.04)*gate
        mask=gauss(a-6.19,3.7)*gauss(z-84.68,3.05)*gate
        blaze=gauss(y,3.28)*gauss(z-85.,7.4)*gate
        c=tint(c,'C7854C',step(42,27,x)*.55)
        c=tint(c,'DB985D',step(40,47,x)*.69)
        c=tint(c,'FAC484',step(81.,73.,z+t*.6)*step(38,46,x)*.87)
        c=tint(c,'F6CF91',.71*muzzle)
        c=tint(c,'FBD296',.723*brow+.355*blaze)
        c=tint(c,'8B572D',sat(mask*.94))
        c=tint(c,'E1AC70',step(97,88,z)*step(81,87,z)*step(37,44,x)*.14)
        crown=step(87.,97.,z)
        dx=-.72-1.68*crown
        dz=mix(-1.21,-.27,crown)
        dy=np.tanh(y*.55)*(.4+.65*crown)
        face=step(35.,46.,x)
        cheek=step(85.,79.,z)*step(46.,40.,x)
        dx=mix(dx,-.37,face)
        dy=mix(dy,np.tanh(y*.52)*1.16,face)
        dz=mix(dz,.1+np.tanh((z-84.73)*.43)*.80,face)
        dy+=face*gauss(z-87,2.25)*np.tanh(y*1.25)*.33
        dz+=blaze*.95-brow*.64
        dx=mix(dx,-1.12,muzzle)
        dy=mix(dy,np.tanh(y*1.23)*.64,muzzle)
        dz=mix(dz,-.33,muzzle)
        # Soften the back of the skull and let the collar sit in the ruff.
        back=step(34.,21.,x)
        dx+=.68*back
        dz-=.76*back
        dy+=np.tanh(y*.57)*.74*back
        direction=vec(dx,dy,dz)
        length=3.15+1.27*crown+.73*cheek+.86*back
        length=mix(length,1.30+.75*brow,step(34.,45.,x))
        length=mix(length,.52,muzzle)
        length=mix(length,.53,mask)
        length*=1.-.61*step(73.,67.,z)*step(45.,33.,x)
        length*=1.-step(74.,71.4,z)*step(44.,49.,x)*.63
        cover=1.-gate*step(2.66,1.97,eye)
        cover*=1.-gauss(a,3.7)*step(55,57.,x)*step(76.,78.,z)
        lift=.40-.07*face+.013*crown
        clump=.51+.126*step(43.,34.,x)
        fly=.93-.46*face+.26*crown
    elif k.startswith('Ear'):
        c=tint(c,'A96638',.71+.10*cloud)
        c=tint(c,'D18D50',.62*step(80,65,z)+.25*step(19,23,a)+.09*grain)
        c=tint(c,'D88D53',step(82.,70.,z)*step(18.,14.,a)*.6)
        wave=.21*np.sin((z-69)*.47+x*.28)
        direction=vec(-.28+(x-30)*.034+wave,side*(.7-.59*step(87.,78.,z)),-1.)
        length=3.27+.87*step(75,69,z)+1.58*step(2.,6.,abs(x-30))
        lift=.268+.083*step(77.,88.,z)
        clump=.89+zero
        scatter=one*1.08
        fly=one*1.41
    elif k=='Tail':
        # directional vane: short glossy cream at the top, long separated
        # plumes underneath, combed rearward towards a fine upswept point
        t0=curveT(v)
        p=CubicSpline(np.arange(len(TAIL)),TAIL)
        tangent=unit(p(t0,1)).astype('f')
        up=vec(tangent[:,2],0,-tangent[:,0])
        sep=v-p(t0)
        wid=dot(sep,up)
        top=step(-2.,2.,wid)
        tip=step(5.5,9.85,t0)
        c=tint(c,'BB6D32',top*step(8.,2.,t0)*.59)
        c=tint(c,'F5C582',sat((1.-top)*.49+.61*tip+.23*step(1.,4.,t0)))
        fade=step(1.6,6.,t0)
        direction=tangent*1.19+up*((-.45+.592*top+.012*tip)[:,None])+vec(0,side*.118,0.)
        length=(5.9+4.7*fade+5.38*(1.-top))*(1.-.35*tip)
        lift=.30+.079*(1.-top)
        fly=.89*one
        scatter=one*.59*(1.-.42*tip)
        clump=one*.87
        cover=step(-.1,.85,t0)
    elif k=='Jaw':
        c=tint(c,'F7CD9B',one*.91)
        length=one*1.014
        cover=step(71.44,70.32,z)
        direction=vec(-.94,side*.42,-.51)
        lift=one*.34
        fly=one*.23
    elif k=='Nose':
        c=tint(c,'322329',one)
        c=tint(c,'161119',step(58.95,58.24,x)*step(1.22,2.,a)*gauss(z-78.62,.75))
        c=tint(c,'604137',step(78.88,81.52,z)*.29)
        direction=vec(0,0,one)
        cover=zero
    else:raise ValueError(k)
    length=length*np.clip(1.+.118*cloud+.08*grain,.7,1.31)
    c*=np.clip(1.+(.066*cloud+.046*grain),.79,1.21)[:,None]
    return c.astype('f'),unit(direction),length,lift,clump,scatter,cover,fly
def curveT(v):
    pts=np.array(TAIL,dtype='f')
    t=np.linspace(0,len(pts)-1,1501)
    return t[cKDTree(CubicSpline(np.arange(len(pts)),pts)(t)).query(v)[1]]
