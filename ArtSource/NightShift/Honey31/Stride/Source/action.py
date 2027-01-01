

from bind import *

def solve(p):
    # Spatial keys are in model centimetres or degrees. Weight transfers are
    # authored from the pelvis forward, with independent head and eye beats.
    pose={'Root':(np.zeros(3),np.eye(3))}
    numeric=p.get
    lift=numeric('height',0.)
    bob=numeric('foreHeight',lift)
    pelvis=comp('Pelvis')+np.array([numeric('shift',0.),numeric('sway',0.),lift])
    bank=numeric('roll',0.);y0=numeric('hipyaw',0.)
    base=numeric('pitch',0.)
    y1=numeric('bend',0.)
    around=-math.degrees(math.atan2(bob-lift,43.6))
    lean=numeric('shoulder',bank)
    arch=numeric('coil',0.)
    for k,h,r in [('Pelvis',pelvis,XYZ(bank,base+around*.88-arch,y0)),
                   ('Spine',None,XYZ((bank+lean)*.5,base+around+y1*.024+.48*arch,numeric('spineyaw',y0*.48+y1*.52))),
                   ('Chest',None,XYZ(lean,base+around*1.22+numeric('stoop',0)+.81*arch,y1))]:
        pose[k]=(h if h is not None else origin(k,pose),r)
    neck=numeric('neck',0.)
    tilt=numeric('tilt',0.)
    yaw=numeric('yaw',0.)
    pitch=numeric('nod',0.)
    neckTurn=numeric('neckyaw',yaw*.46)
    jaw=numeric('jaw',10.)
    # The neck points into the turn before the heavy shoulder follows.
    r=(turnZ(radians(neckTurn))@turnY(radians(.342*57.29578+neck))@turnZ(radians(-neckTurn*.51))@turnY(-.342))
    r=XYZ(numeric('neckRoll',tilt*.22),0.,0.)@r
    pose['Neck']=(origin('Neck',pose),r)
    r=turnZ(radians(numeric('ring',yaw*.56)))@turnY(radians(19.595+neck*.63+pitch*.14))@turnX(radians(tilt*.24))@turnY(-.342)
    pose['Collar']=(origin('Collar',pose),r)
    headR=XYZ(tilt,pitch,yaw)
    pose['Head']=(origin('Head',pose),headR)
    pose['Jaw']=(origin('Jaw',pose),headR@XYZ(0,jaw,0))
    pose['Tongue']=(origin('Tongue',pose),pose['Jaw'][1]@XYZ(0,numeric('tongue',.0),0))
    # The tongue pulls back when the lips meet, and follows through on a bark.
    tp,tq=pose['Tongue']
    pose['Tongue']=(tp+pose['Jaw'][1]@np.array([numeric('pull',0.)-2.72*float(step(13.,3.,jaw)),0.,-.16*float(step(13.,3.,jaw))]),tq)
    for s,si in ((1,'.L'),(-1,'.R')):
        pose['Iris'+si]=(origin('Iris'+si,pose),headR@XYZ(0,numeric('eyepitch',-3.),numeric('eye',0.)-s*1.62))
        for j in range(3):
            k='Ear'+str(j+1)+si
            liftKey=numeric('flop',(.0,.0,.0))[j]
            sep=numeric('swing',(.0,.0,.0))[j]
            f=(j+1)*.333
            # gradually resist tilt and pitch; end of ear retains momentum
            earA=s*(2.+sep+nmb(p,'float',0.)*.11)+numeric('rollLag',0.)*f-tilt*.61*f
            earB=liftKey-pitch*.59*f+numeric('earFlick'+si,0.)*f
            earC=numeric('earTurn',0.)*f
            earR=headR@XYZ(earA,earB,earC)
            pose[k]=(origin(k,pose),earR)
    for prefix in ('Fore','Hind'):
        for s,si in ((1,'.L'),(-1,'.R')):
            args=p.get(prefix+si,((0.,0.,0.),))
            (solve_front if prefix=='Fore' else solve_hind)(pose,si,*args)
    for j,k in enumerate(Tails):
        u=j/9
        wag=numeric('wave',0.)
        ampl=numeric('range',24.)
        z=ampl*(.64+.61*u)*sin(wag-u*1.61)+numeric('flourish',0.)*(.6+u*.98)
        z+=numeric('bias',0.)+y0
        pitch=numeric('tip',0.)+numeric('tipCurl',0.)*u+(2.78+1.42*u)*sin(wag*2.0-u*2.2-.16)
        pitch+=numeric('breeze',.0)*cos(u*3.11+wag*.5)
        if 'caudal' in p:
            # The base responds to the pelvis, the top of the feather follows much later.
            ca=p['caudal']
            pitch+=ca[0]*sin(ca[1]-1.71*u)+ca[2]*sin(ca[1]*2.-2.15*u)
            z+=ca[3]*(.45+.72*u)*sin(ca[1]-.64-u*1.77)
        # roll the plane of the feather first, then flex and sway
        r=XYZ(bank*.72-4.57*u*sin(wag-u),pitch,z)
        pose[k]=(origin(k,pose),r)
    return pose
def nmb(p,k,b):
    return p.get(k,b)

def calc_basis(arm,pose):
    # Baked rotations keep the FK skeleton editable without any runtime IK.
    output={}
    deform={}
    for k,(a,b,par,f) in BONES.items():
        m=arm.data.bones[k].matrix_local
        p,R=pose[k]
        q=Matrix(R.tolist()).to_4x4()
        q.translation=Vector3(p-R@a)
        deform[k]=q
        relative=(deform[par].inverted()@q) if par else q
        local=m.inverted()@relative@m
        rest,rot,scale=local.decompose()
        ar=np.r_[np.array(rest),np.array(rot)]
        ar[abs(ar)<1.65e-6]=0.
        output[k]=ar
    return output
def apply_pose(arm,p):
    pose=solve(p)
    loc=calc_basis(arm,pose)
    for k,y in loc.items():
        b=arm.pose.bones[k];b.rotation_mode='QUATERNION'
        b.location=y[:3];b.rotation_quaternion=y[3:]
    for i,si in enumerate(('.L','.R')):
        arm.pose.bones['Head']['Blink'+si]=p.get('blink',.0)
    for prop in ('Drift','Rise'):
        if prop in arm.pose.bones['Tail.10']:arm.pose.bones['Tail.10'][prop]=p.get(prop,0.)
    C.view_layer.update()
def testvals():
    return [
        {},
        {'yaw':-96,'eyepitch':1.,'eye':-9.,'nod':-4.,'tilt':16.,'sway':2.1,'roll':-1.,'foreHeight':-1.8,'bend':-4.,'stoop':1.5,'shift':-2.,'neck':-3.,'jaw':15.,'tip':4.,'wave':2.5,'range':14.,'Fore.R':((10.,.47,22.),64.,78.)},
        {'neck':19.,'nod':17.,'yaw':-4.,'jaw':13.,'foreHeight':-3.,'wave':3.02,'range':35.,'tip':8.,'Fore.R':((-21.,0.,9.),57.,68.),'Hind.L':((-14.,0.,12.),64.,68.),'Fore.L':((14.,0.,.0),),'Hind.R':((8.,0.,0.),)},
        {'yaw':-78,'nod':-4.,'tilt':-16.,'wave':-.53,'jaw':17.,'Fore.R':((9.,.4,20.),71.,74.),'Hind.L':((-6.,0,0),),'sway':1.8},
        {'yaw':0.,'nod':0.,'jaw':8.,'blink':1.,'wave':.53},
        {'height':-4.3,'foreHeight':-5.9,'neck':18.,'tilt':-8.,'yaw':-34.,'nod':17.,'wave':5.94,'range':29.,'tip':6.,'jaw':21.,'flop':(9.,15.,20.),'swing':(4.,9.,16.)}
    ]
def pose_proof(mode):
    if mode==6:
        return {'yaw':99,'eyepitch':-.4,'eye':8.,'nod':-1.,'tilt':18.,'sway':-2.85,'roll':1.0,'height':-.25,'foreHeight':.3,'bend':-3.6,'shift':-1.,'neck':1.,'jaw':16.,'tip':-1.,'wave':-1.,'range':19.,'Fore.L':((13.7,3.15,23.),60.,65.,13.,3.),'Hind.L':((4.,.8,0.),),'Hind.R':((-6.7,0.,0.),),'Fore.R':((1.,0.,0.),)}
    elif mode==7:
        return {'yaw':77.6,'eyepitch':-2.,'eye':6.,'nod':.5,'tilt':20.,'sway':-3.15,'roll':.7,'shoulder':-2.2,'height':.6,'foreHeight':1.7,'bend':-1.3,'shift':-.85,'neck':4.,'jaw':17.6,'tip':.6,'tipCurl':4.,'wave':.3,'range':14.,'Fore.L':((14.4,4.1,23.),57.,68.,-12.,3.6),'Hind.L':((3.6,.8,0.),),'Hind.R':((-8.,.0,0.),),'Fore.R':((1.,0.,0.),),'flop':(1.,-.4,1.),'swing':(-3.,-4.,-5.)}
    elif mode==8:
        return {'wave':-.42,'range':40.,'tip':10.,'nod':13.,'neck':11.,'earTurn':5,'flop':(6.,10.,15.),'swing':(6.,10.,12.),'height':1.38,'foreHeight':.5,'yaw':-1.,'Fore.L':((10.,0.,0.),),'Hind.R':((6.,-2.,0.),),'Hind.L':((-16.,1.,12.4),65.,72.),'Fore.R':((-14.,0.,12.),61.,74.)}
    elif mode==9:
        return {'yaw':116.,'eyepitch':-6.,'eye':4.4,'nod':0.,'tilt':-21.,'sway':-1.65,'roll':1.1,'shoulder':1.5,'height':.4,'foreHeight':.65,'bend':-1.38,'shift':-.93,'neck':5.2,'jaw':17.2,'tip':-2.8,'tipCurl':2.6,'wave':.21,'range':20.,'Fore.L':((16.9,6.7,27.34),53.8,57.8,-17.,1.91),'Hind.L':((4.35,1.6,0.),),'Hind.R':((-7.,-.81,0.),),'Fore.R':((3.4,-.58,0.),),'flop':(-1.,-2.2,1.1),'swing':(-.3,3.2,3.8),'ring':92.}
    elif mode==10:
        return {'wave':2.95,'range':34.,'tip':-14.,'tipCurl':9.,'neck':12.5,'nod':9.,'earTurn':1.5,'flop':(6.,9.,10.),'swing':(1.,7.8,11.),'height':.16,'foreHeight':-1.1,'yaw':.25,'Fore.R':((11.,0.,0.),),'Hind.L':((4.,.0,0.),),'Hind.R':((-16.,1.,13.),73.,87.),'Fore.L':((-14.,0.,9.7),66.,73.)}
    elif mode==11:
        return dict(yaw=0,blink=.51,jaw=3.,nod=1.,wave=4.7)
    elif mode==12:
        return dict(yaw=1.,blink=.11,jaw=27.,nod=-8.,wave=4.7)
    return testvals()[mode]
def animate(arm):
    import sys
    if 'motion' in sys.argv:
        from motion import animate_all
        animate_all(arm)
        return
    z=next((a for a in sys.argv if a.startswith('test=')),None)
    n=int(z.split('=')[-1]) if z else 1
    apply_pose(arm,pose_proof(n))
