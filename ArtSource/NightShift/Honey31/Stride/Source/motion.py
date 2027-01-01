"""Miel  /  Original paw-contact performances, 30 fps.
The locomotor path is only present for the studio take. The individual
actions never key the Root or assume ownership of an in-game trigger.
"""
from action import *
from functools import lru_cache
import sys
tau=math.tau
feet=('Fore.L','Fore.R','Hind.L','Hind.R')
home={'Hind.L':(4.35,1.6),'Hind.R':(-7.,-.81),'Fore.R':(3.4,-.58),'Fore.L':(-2.34,.8)}
def clip(t):return min(1.,max(0.,t))
def smooth(s,e,t):
    u=clip((t-s)/(e-s))
    return (3-2*u)*u*u
def cosbell(t,p,d):
    return .5+.5*cos(pi*min(1.,abs((t-p)/d)))
def span(t,a,b,c,d):
    return smooth(a,b,t)*(1.-smooth(c,d,t))
def integral(t,a,b):
    u=clip((t-a)/(b-a))
    return (b-a)*(u**3-.5*u**4)+max(0.,t-b)
@lru_cache(maxsize=250)
def kcurve(data):
    x,y=np.asarray(data).reshape(-1,2).T
    return PchipInterpolator(x,y)
def K(t,*data):
    if t<=data[0]:return data[1]
    if t>=data[-2]:return data[-1]
    return float(kcurve(data)(t))
def pairs(x,a,b):return a+(b-a)*x
def lookblink(t,*centres):
    return max((span(t,c-2.1,c-.15,c+.286,c+3.35) for c in centres),default=0.)
def plant(key):
    x,y=home[key];return ((x,y,0.),0.,0.,0.,0.)
def join(a,b,f):
    if f<=0:return a
    if f>=1:return b
    if type(a)==tuple:return tuple(join(k,g,f) for k,g in zip(a,b))
    return (1-f)*a+f*b
def blend_pose(a,b,f):
    return {k:join(a.get(k,0.),b.get(k,0.),f) for k in a.keys()|b.keys()}
def breeze(p):
    a=p['wave']
    strength=p.get('range',20.)/32.
    p['Drift']=max(-1.,min(1.,strength*cos(a-1.52)*.915-.076*sin(2*a-1.1)))
    p['Rise']=.34*sin(2*a-1.61)+.095*sin(a*3+1.31)
    return p
def natural(wave):
    p=dict(wave=wave,range=21.,tip=-10.,tipCurl=7.,roll=0.,sway=0.,bend=0.,
      foreHeight=.0,height=0.,shoulder=0.,jaw=12.3,nod=1.,yaw=0.,tilt=0.,
      eye=0.,eyepitch=-2.,blink=0.,flop=(0.,0.,0.),swing=(0.,0.,0.))
    p.update({key:plant(key) for key in feet})
    return p

# World-locked contacts. The stride length controls the speed, not the feet.
STOP=106.
RATE=4.75
def ground_x(t):
    return (t-integral(t,70.,STOP))*RATE
STILL=ground_x(STOP)
# v2 · Armature travel is kept outside the cycles.  A paw touches one
# immutable point on the stage. The swing time is measured from toe-off,
# never from the centre of the sinusoid that drives the body.
DASH=160.
def smooth_pulse(c,peak,radius):
    return cosbell((c-peak+.5)%1.-.5,0.,radius)

def steps(t,kind='brake',offset=0.):
    dash=kind=='bound'
    period=14. if dash else 16.
    stride=DASH if dash else 76.
    slows=kind=='brake'
    path=ground_x if slows else (lambda n:n*stride/period)
    carry=1.-smooth(70.,STOP,t) if slows else 1.
    cycle=(t+offset)/period
    a=cycle*tau
    phase=a if dash else 2*a
    travel=path(t)
    p=natural(1.24+a)
    def landing(key,c):
        start=smooth(82.,99.25,c) if slows else 0.
        F=key.startswith('Fore')
        left=key.endswith('.L')
        b0=(4.31 if F else -3.92) if dash else (1.72 if F else -2.36)
        if dash:b0+=(1.15 if F else .76)*(-1 if left==F else 1)
        sign=1. if left else -1.
        x,y=home[key]
        fore_feet=(-2.35 if F else 1.08) if dash else (-1.42 if F else .34)
        return ((STILL if slows and c>102.6 else path(c))+pairs(start,b0,x),pairs(start,sign*fore_feet,y))
    # Rotary chase: LF, RF, RH, LH. Both hind feet come up outside
    # the forefeet during the folded flight. Slower trot has diagonal pairs.
    for j,key in enumerate(feet):
        L=key.endswith('.L');F=key.startswith('Fore')
        si=key[-2:];sign=1. if L else -1.
        anchor=([.0,.148,.601,.448] if dash else [0.,.50,.518,.018])[j]
        stance=(.108 if F else .103) if dash else (.203125 if F else .202)
        c=(floor(cycle-anchor+stance)+anchor)*period-offset
        x,y=landing(key,c);dest,yd=landing(key,c+period)
        u=clip((t-c-stance*period)/(period*(1-2*stance)))
        speed=clip(abs(dest-x)/stride)
        a1=1. if not slows else 1.-smooth(91.,110.,c)
        size=(.375*a1+.625*speed)
        # Early flexion, a lifted fold, opening of the pastern and a short,
        # flat approach. The back toes trail longer than the front toes.
        w=smooth(0.,1.,u);h=sin(pi*u)
        if F:
            z=K(u,0,0,.062,2.15,.18,7.48,.35,13.3,.515,15.,.77,9.1,.936,1.87,1,0)
            heel=K(u,0,0,.091,20.,.239,64.,.392,78.,.522,59.,.68,23.,.834,-4.,.93,-4.,1.,0.)
            toe=K(u,0,0,.081,14.,.253,65.,.39,80.,.54,70.,.74,14.,.865,-7.,1.,0.)
            xBias=(1.17 if dash else .74)*K(u,0,0,.213,5.05,.48,-1.32,.81,1.63,.93,.62,1,0)
            drag=(1.04 if dash else .81)*K(u,0,0,.19,-1.84,.405,-2.8,.76,2.27,.85,2.21,1,0)
        else:
            z=K(u,0,0,.07,2.75,.19,8.96,.387,15.35,.526,15.6,.783,8.24,.933,2.6,1.,0.)
            heel=K(u,0,0,.13,18.,.32,68.,.45,76.,.57,54.,.77,1.,.87,-4.,1.,0.)
            toe=K(u,0,0,.11,18.,.31,74.,.438,86.,.52,70.,.75,14.,.852,-4.,1.,0.)
            xBias=(1.03 if dash else .51)*K(u,0,0,.21,-.85,.426,-.48,.678,-.24,.793,-.42,1,0)
            drag=K(u,0,0,.239,7.21,.427,15.7,.583,14.3,.852,2.69,1,0)
        z*=(1.23 if F else .91) if dash else (.757 if F else .832)
        if dash:
            z+=(5.84*cosbell(u,.755,.23)+1.65*cosbell(u,.39,.26) if F else 3.51*cosbell(u,.16,.153))
            if F:
                # Broad forward sweep; the wrist opens before the toes.
                heel-=16.2*cosbell(u,.793,.186)
                toe-=10.25*cosbell(u,.797,.168)
            else:
                heel+=16.32*cosbell(u,.169,.168)
                toe+=14.51*cosbell(u,.17,.163)
        heel*=size;toe*=size;z*=size
        if slows and .003<abs(dest-x) and u>0.:z=max(z,.57*h)
        x=pairs(w,x,dest)-travel+size*xBias
        y=pairs(w,y,yd)+sign*h*size*((1.9 if F else 3.09) if dash else (1.06 if F else 1.81))
        if dash and not F:
            z-=2.55*cosbell(u,.449,.292)
            heel-=13.36*cosbell(u,.53,.263)
        if dash:
            y+=sign*(-3.09*cosbell(u,.248,.24) if F else 2.24*cosbell(u,.79,.209))
        p[key]=((x,y,z),heel,toe,-sign*(6.94 if F else 8.9)*h*size,drag*size)
        # Artist weights, not an EMG trace. These are shape envelopes,
        # shifted a little before loading, peaking during active support.
        g=cycle-anchor
        if F:
            p['Absorb'+si]=carry*(.95 if dash else .77)*smooth_pulse(g,-.022,.21 if dash else .29)
            p['Glide'+si]=carry*(.91 if dash else .79)*smooth_pulse(g,-.195,.29 if dash else .30)
        else:
            p['Drive'+si]=carry*(.97 if dash else .77)*smooth_pulse(g,.046,.238 if dash else .298)
            p['Fold'+si]=carry*(.89 if dash else .60)*smooth_pulse(g,-.23,.313 if dash else .324)
            p['Hock'+si]=carry*(.96 if dash else .74)*smooth_pulse(g,.092,.209 if dash else .252)
    if dash:
        # The hips peak around fore support and the rib cage peaks at
        # takeoff. The spine rounds during the tucked flight only.
        hip=-.82+4.61*cos(a-.281)+.81*sin(2*a+.21)+2.04*smooth_pulse(cycle,.812,.213)
        fore=-.67-5.84*cos(a-.55)+.82*sin(2*a-.65)+1.33*smooth_pulse(cycle,.738,.23)
        p.update(coil=3.34+6.63*cos(a-1.97),shift=.63+.97*cos(a-1.95),
            height=hip,foreHeight=fore,hipyaw=2.97*cos(a+.34),bend=-3.25*cos(a-.34),
            sway=-.76*sin(a-.29),roll=2.14*sin(a-1.01),shoulder=2.97*sin(a+.73),
            neck=26.68-3.83*cos(a-.73)+1.72*sin(2*a+.38),nod=12.84+4.35*cos(a+.21)-.71*sin(2*a),
            tilt=1.85*sin(a-.76),yaw=-1.21*cos(a+.66),jaw=14.03+2.81*cos(a-.76),
            eye=.55*sin(a),eyepitch=-3.7-1.8*cos(a+.19),tongue=1.15+3.66*sin(a+1.55),
            range=17.61,tip=-12.7,tipCurl=7.85,caudal=(8.55,a+1.49,2.45,2.91),
            earTurn=3.76*sin(a+.45),rollLag=-3.95*sin(a-1.31),
            flop=tuple((8.3+5.51*j+(9.88+4.17*j)*cos(a-.42*j+1.12)) for j in (1.,2.,3.)),
            swing=tuple((4.3+5.18*j+(7.6+4.81*j)*cos(a-.53*j+.74)) for j in (1.,2.,3.)))
        p['earFlick.L']=2.31*sin(a+.41)
        p['earFlick.R']=-3.35*sin(a+.68)+1.56*cos(2.*a-.53)
        p['Round']=smooth_pulse(cycle,.307,.365)
        p['Long']=smooth_pulse(cycle,.79,.338)
    else:
        hip=-.44-2.04*cos(phase-.36)
        fore=-.67-2.25*cos(phase-.14)
        p.update(height=hip*carry,foreHeight=fore*carry,
            hipyaw=-3.28*sin(a+.18)*carry,bend=3.04*sin(a+.15)*carry,
            sway=-.93*cos(a-.195)*carry,roll=2.34*cos(a-.19)*carry,shoulder=-3.28*cos(a-.077)*carry,
            coil=(.72+1.76*sin(phase-.77))*carry,neck=(14.02+2.14*cos(phase-1.03))*carry,
            nod=1.7+(7.16-1.54*cos(phase+.25))*carry,
            earTurn=2.23*sin(a+.9)*carry,range=28.12,tip=-14.16+1.63*cos(phase-.61)*carry,
            tipCurl=7.52+2.04*sin(phase-1.64)*carry,tilt=1.24*sin(a-.16)*carry,
            jaw=13.3+carry*(1.51*sin(phase-.42)+.54*sin(a+.47)),tongue=-.21-carry*2.47*sin(phase-1.7),
            flop=tuple((3.+4.45*q+sin(phase-.41*q+1.67)*(5.23+2.12*q))*carry for q in (1.,2.,3.)),
            swing=tuple((.78+2.91*q+(2.34+2.66*q)*cos(phase-.58*q+1.04))*carry for q in (1.,2.,3.)),
            rollLag=1.7*carry*cos(a-.21),yaw=1.64*carry*sin(a-1.34))
        p['Round']=.32*carry*(.5+.5*sin(phase-.77))
        p['Long']=.265*carry*(.5-.5*sin(phase-.77))
    if slows:
        sw=cosbell(t,94.,15.)
        p['foreHeight']-=sw*2.92;p['height']+=sw*.25;p['shift']=sw*2.34
        p['neck']+=sw*4.54;p['nod']+=sw*4.21
        p['flop']=tuple(v-(3.6*j)*cosbell(t,93.8+j,7.+j) for j,v in enumerate(p['flop'],1))
        p['tip']+=2.5*sw
        for si in ('.L','.R'):p['Absorb'+si]=min(1.,p['Absorb'+si]+sw*.44)
    return breeze(p)

def standby(t,boat=False):
    # Overlapping weight shifts, an irregular pant and two small saccades.
    a=t*tau/96.
    w=3.68+3*a+.264*sin(a*2.)
    p=natural(w)
    breath=sin(a*2.-.31)
    puff=sin(5*a+.17*sin(2*a))
    p.update(height=.34*sin(2*a+.71),foreHeight=.47*breath+.191*puff,shift=.66*sin(a+.48),
      hipyaw=1.32*sin(a+.41),sway=.86*cos(a+.1),neck=1.26*breath,
      roll=.69*cos(a+.03),shoulder=1.33*cos(a+.43),jaw=13.3+1.36*puff,
      nod=1.46+1.77*sin(a*2.-.01)+1.43*sin(3*a),tilt=2.9*sin(a-.61),bend=1.08*sin(a),
      yaw=7.2*sin(a)+1.26*sin(2*a-.19),eye=3.13*sin(a+.45)+2.5*span(t,41.,43.,58.,61.),
      tongue=-.3+1.83*sin(5*a-1.45),eyepitch=-1.6-.87*sin(a*2.+.86),blink=lookblink(t,32.),
      swing=tuple(j*.56*sin(2*a-.43*j) for j in (1.,2.,3.)),
      flop=tuple(j*.79*sin(2*a-.45*j) for j in (1.,2.,3.)),
      tip=-7.53+1.32*sin(2*a-.13),range=21.5+4.56*cos(2*a),tipCurl=5.-1.26*cos(a))
    # Small changes in the abdominal wall track the breathing beat.
    p['Long']=.172*(.5+.5*sin(a+.19))
    p['Round']=.124*(.5-.5*sin(a+.39))
    if boat:
        p['Absorb.L']=.21*(.5-.5*sin(a+.81))
        p['Absorb.R']=.21*(.5+.5*sin(a+.81))
        p['Drive.L']=.15*(.5+.5*sin(a+.89))
        p['Drive.R']=.15*(.5-.5*sin(a+.89))
        p.update(roll=-3.6*sin(a+.81),sway=-1.44*sin(a+.76),shoulder=-2.81*sin(a+.516),
          nod=4.5*cos(2*a),shift=1.27*sin(a+.94),height=-1.+1.09*sin(a*2.),foreHeight=-1.24+.79*cos(2*a-.62),
          tilt=5.1*sin(a+.312),jaw=9.51+1.5*sin(3*a),
          yaw=17.8*sin(a-.6),tip=-12.3+1.5*sin(2.*a),range=15.+4.76*cos(a*2+.61),blink=lookblink(t,22.))
        p['Fore.L']=((2.,2.96,.0),0.,0.,0.,0.)
        p['Fore.R']=((4.4,-1.68,.0),0.,0.,0.,0.)
    return breeze(p)

def listen(t):
    # Ears and eye line precede the torso. Forepaw stays clear of the elbow
    # throughout the wrist fold. Downbeat is on a planted wrist, not a root shift.
    p=standby(t%96.)
    watch=span(t,7.,27.,64.,88.)
    side=span(t,11.,28.,62.,80.)
    focus=span(t,6.,12.,63.,70.)
    q=span(t,16.,33.,59.,79.)
    rock=span(t,13.,28.,67.,85.)
    w= (t-38.)*tau/21.4+.21+.081*sin((t-38.)*.41)
    nod=K(t,0,1.,10,4.7,18,-4.28,28,-1.36,37,.0,44,1.18,52,-.25,62,-1.18,75,7.2,89,2.)
    yaw=K(t,0.,0.,6.,.15,11.,21.,19.,91.4,27.,116.78,36.,116.,52.,113.1,60.,115.8,66.,111.,72.,61.,81.,-4.2,89.,.5)
    tilt=K(t,0.,0.,9.,2.7,20.,5.23,27.,-1.28,38.,-21.,46.,-18.81,57.,-14.4,66.,-7.7,80.,3.02,91.,-.8)
    p.update(wave=w,
        yaw=yaw,neckyaw=.462*yaw,ring=yaw*.789,
        tilt=tilt,nod=nod+.4*q*sin(.49*(t-38.)),neck=K(t,0,2.,9.,4.6,19.,.25,34.,5.2,49.,4.74,72.,8.,85.,1.16),
        roll=1.1*side+.31*sin(t*.15),shoulder=1.52*side-.36*sin(.145*t-.81),
        bend=-1.42*watch+2.53*cosbell(t,18.,7.)+.66*cosbell(t,73.,7.),
        hipyaw=.64*sin(.112*(t-38.)),sway=-1.76*rock+.26*sin(.19*(t-38.)),
        height=.39*side+.28*sin((t-38.)*.14),foreHeight=.67*watch+.35*sin((t-38.)*.14)-1.58*cosbell(t,81.,5.1),
        shift=-.93*rock-.47*cosbell(t,12.,7.)+.38*cosbell(t,74.,6.),
        jaw=K(t,0.,12.1,9.,7.,15.,6.2,27.,15.,38.,17.2,45.,15.05,53.,17.9,62.,16.,71.,9.3,84.,11.,92.,13.),
        tongue=-1.31*sin(t*.371)+.86*cos(t*.24),
        eye=K(t,0.,-.6,5.,.91,8.,13.4,14.,10.55,24.,5.7,38.,4.4,49.,5.0,50.,6.16,61.,4.55,65.,-10.,70.,-9.,78.,-.82,83.,.39),
        eyepitch=K(t,0.,-.7,8.,-5.9,18.,-3.2,28.,-4.5,38.,-6.,48.,-6.1,59.,-5.,67.,.3,80.,-2.4),
        blink=lookblink(t,13.85,69.3),
        range=24.1+5.8*cosbell(t,24.,16.)-4.3*cosbell(t,40.,10.)+4.23*cosbell(t,63.,16.),
        tip=-10.41+7.6*watch+.65*sin((t-38.)*.24),tipCurl=6.-3.4*watch,
        bias=-.44+1.8*sin((t-38.)*.121),
        rollLag=5.2*cosbell(t,36.,5.)-3.41*cosbell(t,43.,4.5)+1.04*cosbell(t,51.,6.),
        earTurn=-16.1*cosbell(t,17.,9.5)+5.9*cosbell(t,25.,7.)+17.*cosbell(t,73.,9.)-5.*cosbell(t,82.,6.),
        flop=tuple((j*.4*sin(.33*t-j*.51)+watch*[-1.1,-2.5,1.12][j-1]+j*(3.38*cosbell(t,19.+j,6.3)-2.5*cosbell(t,24.+j,5.)+3.1*cosbell(t,74.+j,6.5)-2.3*cosbell(t,81.+j,6.4))) for j in [1,2,3]),
        swing=tuple(watch*[-.34,3.1,3.6][j-1]+j*(4.3*cosbell(t,18.+j,7.)+3.86*cosbell(t,73.+j,7.)) for j in [1,2,3]))
    p['earFlick.L']=2.9*cosbell(t,49.,3.)-2.1*cosbell(t,52.,3.4)
    p['Absorb.R']=.43*rock
    p['Drive.R']=.26*rock
    p['Glide.L']=.49*q
    # distal pad left visible during the lifted-paw hold
    x,y=home['Fore.L']
    t1=span(t,19.,35.,59.,78.5)
    lift=K(t,14.,0.,17.,.72,22.,13.42,31.,27.9,38.,27.34,47.,27.86,59.,26.71,67.,23.12,72.,11.7,78.,.0)
    p['Fore.L']=((pairs(t1,x,15.55)+q*.44*sin((t-38.)*.38),pairs(q,y,5.52),lift-.38*q),
        58.8*span(t,16.,25.,69.,77.)+8.*cosbell(t,24.,7.61),
        69.5*span(t,16.,26.,68.,77.)+10.*cosbell(t,24.,7.),-7.*q,1.38*q)
    return breeze(p)

def bark(p,t):
    # A single short bark. The chest compresses before the chin comes up.
    if not 0<t<11.:return p
    drive=cosbell(t,5.3,4.57)
    before=cosbell(t,1.75,1.75)
    after=cosbell(t,9.,1.92)
    for si in ('.L','.R'):
        p['Absorb'+si]=p.get('Absorb'+si,0.)+.3*before+.26*after
    p['Long']+=.22*drive
    p['jaw']=pairs(span(t,0.,1.62,9.05,11.),p['jaw'],K(t,1.,4.9,2.7,6.2,4.92,26.71,6.,23.06,8.5,3.41,10.,7.4))
    p['tongue']=-4.1*drive+3.3*after
    p['pull']=-1.1*drive
    p['height']+=.82*drive-.88*before
    p['foreHeight']+=2.36*drive-1.78*before-.98*after
    p['nod']+=2.61*before-13.16*drive+1.87*after
    p['neck']+=1.62*before-3.56*drive
    p['blink']=max(p['blink'],.338*cosbell(t,4.27,1.98))
    p['swing']=tuple(o+j*2.65*cosbell(t,6.28+.44*j,3.31) for j,o in enumerate(p['swing'],1))
    p['flop']=tuple(o+j*(1.71*drive-3.35*cosbell(t,7.+.58*j,2.19)) for j,o in enumerate(p['flop'],1))
    return p
# Measurements below are studio distances only. At 30 fps the airborne
# section lasts exactly 21 frames. The key is separate from the dog.
RISE=18.6
DEPTH=5.1
DISTANCE=246.
def cap_top(t):
    return RISE-DEPTH*smooth(21.,24.,t)+.713*cosbell(t,26.7,3.48)-.19*cosbell(t,31.2,2.43)
def leap_x(t):
    # The pads exit the floor and meet the key at a controlled local speed.
    return (168.*(integral(t,-5.,0.)-integral(t,21.,25.))/25.5+
            (DISTANCE-168.)*(integral(t,0.,4.)-integral(t,17.,21.))/17.)
def leap_z(t):
    u=clip(t/21.)
    if t>=21:return cap_top(t)
    return 4.*56.*u*(1.-u)+RISE*u
def leap(t):
    p=natural(.86+tau*t/23.)
    bow=cosbell(t,-7.5,7.43)
    load=cosbell(t,-4.66,5.76)
    coil=cosbell(t,-1.1,4.1)
    air=span(t,-1.,5.,15.,21.)
    absorb=cosbell(t,24.,4.7)
    sit=cosbell(t,27.2,5.52)
    p.update(
        height=-7.6*load-1.31*bow+2.16*air-5.21*sit,
        foreHeight=-6.71*bow+6.83*coil+1.33*air-7.3*absorb+1.3*cosbell(t,31.,6.3),
        shift=-3.09*bow+.46*load+1.99*absorb, roll=-.88*air+.73*bow,shoulder=-1.42*air,
        neck=K(t,-15.,1.,-8.,15.,-1.,3.43,6.,18.,12.,22.16,19.,17.2,24.,18.,32.,1.6,36.,2.),
        nod=K(t,-15.,1.,-11.,-3.8,-6.,2.43,0.,-10.52,7.,-3.9,13.,7.,19.,14.35,24.,11.18,28.,16.63,34.,2.55),
        jaw=K(t,-14.,13.,-6.,6.4,0.,7.3,9.,14.3,18.,8.14,23.,6.,32.,12.62),
        eyepitch=K(t,-12.,-5.,0.,-6.,10.,4.,20.,3.6,31.,-2.),yaw=2.1*sin(t*.19),
        tilt=2.55*sin(.197*t+.5),blink=lookblink(t,23.46),
        tip=K(t,-15.,-11.,-7.,1.9,0.,-12.,6.,-13.5,16.,-4.,22.,-.55,30.,-6.6,36.,-8.),
        tipCurl=K(t,-15.,6.,-5.,11.,3.,-5.,19.,8.,25.,13.,33.,5.),
        range=21.4-11.8*air,flourish=-3.16*air,
        flop=tuple(.739*j*K(t-.82*j,-11.,0.,-6.,-1.4,1.,6.8,10.,13.2,15.,16.,19.,13.2,23.,-4.8,27.,1.81,31.,-.41,35.,.1) for j in (1,2,3)),
        swing=tuple(j*K(t-.67*j,-10.,0.,0.,3.,7.,7.42,14.,9.45,19.,4.,23.,-.36,27.,2.,33.,0.) for j in (1,2,3)))
    p['Round']=.65*load+.31*bow+.33*cosbell(t,15.,5.75)+.58*sit
    p['Long']=.74*cosbell(t,4.8,8.76)
    for s,si in ((1.,'.L'),(-1.,'.R')):
        p['Absorb'+si]=.78*bow+.94*cosbell(t,24.5-s*.44,5.48)
        p['Glide'+si]=.47*cosbell(t,4.1-s*.42,7.)+.87*cosbell(t,17.9-s*.64,6.)
        p['Fold'+si]=.71*load+.65*cosbell(t,16.-s*.46,8.)+.45*sit
        p['Drive'+si]=.96*cosbell(t,-1.4+s*.16,5.68)+.67*cosbell(t,27.8+s*.68,6.)
        p['Hock'+si]=.98*cosbell(t,-.22+s*.16,5.11)+.47*cosbell(t,27.1+s*.86,4.5)
    for key in feet:
        L=key.endswith('.L');F=key.startswith('Fore')
        s=1 if L else -1
        start=-4.7 if F else 0.
        end=21. if F else 23.91
        # hind feet last to leave, forefeet first to absorb the key's touch
        x0,y=home[key]
        v=leap_x(t)
        pre=x0-v;post=x0+DISTANCE-v
        if F:
            x=K(t,-5.,x0,1.,10.7+1.2*s,7.,17.3+2.67*s,11.,16.11+2.64*s,16.,20.8-1.27*s,18.6,21.7)
            x=pairs(smooth(16.1,21.,t),x,post)
            z=K(t,-4.7,0.,-1.,9.4,3.,16.6+2.1*s,9.,21.31+1.36*s,13.,15.81-1.51*s,17.,5.,21.,0.)
            curl=K(t,-4.7,0.,-1.,34.,5.,39.,10.,51.,15.,4.,18.,-5.,21.,0.)
            toe=K(t,-4.7,0.,-1.,42.,6.,46.,10.,58.,14.,12.,18.,-5.,21.,0.)
            if not L:
                z+=3.75*cosbell(t,20.1,2.8)
                x-=2.37*cosbell(t,17.,4.7)
                curl+=4.75*cosbell(t,14.,5.5)
            drag=-1.65*sin(pi*clip((t+4.7)/25.7))
        else:
            x=K(t,1.,-21.-s*1.74,5.,-25.3+s*1.08,10.,-16.,15.,6.04+s*3.11,19.,9.3,23.5,x0)
            x=pairs(smooth(.05,3.,t),pre,x)
            x=pairs(smooth(18.,23.5,t),x,post)
            z=K(t,0.,0.,3.,4.3,9.,10.47,14.,16.28-s,19.,12.64,22.,8.32,24.6,0.)
            if L:z+=2.13*cosbell(t,23.67,2.29)
            curl=K(t,0.,0.,2.,39.,7.,61.,13.,74.,18.,58.,21.,22.,24.6,0.)
            toe=K(t,0.,0.,2.,46.,7.,67.,13.,76.,18.,63.,21.,28.,24.6,0.)
            drag=3.22*air
        q=span(t,start if F else 0.,3.,16.,end)
        p[key]=((x,y+s*q*1.34,z),curl,toe,s*q*3.,drag)
    return breeze(p)

LEAVE=204
LAST=353
def at_key(t):
    p=standby(t%96.)
    # Sniff the depressed key, perk up, call, wait.
    dip=span(t,3.,18.,25.,42.)
    rise=span(t,30.,48.,108.,123.)
    second=span(t,66.,83.,96.,110.)
    inhale=cosbell(t,18.,3.13)+cosbell(t,24.3,2.9)
    p.update(yaw=K(t,0,1.1,11,10.,23,8.,29,17.,38,67.,47,107.,54,108.,69,102.,86,111.,98,111.5,108,86.,122.,2.3,132.,1.1),
      tilt=K(t,0,0.,9.,3.6,27.,-4.,38.,-7.,50.,1.,61.,.5,77.,11.7,91.,10.,97.,8.,112.,-4.,122.,-.5),
      roll=-.42*dip+1.23*rise,shoulder=-.89*dip+1.17*rise,sway=1.31*dip-.86*rise+sin(.18*t)*.21,
      neck=1.2+32.*dip-2.31*rise-1.27*inhale+4.12*second,nod=1.5+29.4*dip-4.*rise-2.6*inhale+3.48*second+.64*sin(t*.36),
      shift=3.4*dip-.83*rise,height=p['height']-.82*dip,foreHeight=p['foreHeight']-4.58*dip,
      jaw=K(t,0.,11.38,13.,5.1,25.,6.32,37.,13.91,51.,12.,64.,16.35,68.,12.33,78.,17.65,82.,15.,89.,16.63,94.,14.6,107.,12.,116.,9.,126.,11.),
      eye=3.79*dip+8.75*cosbell(t,31.,7.6)+3.9*rise-11.7*cosbell(t,105.,5.),
      eyepitch=.01+3.3*dip-3.5*rise-2.*second,blink=lookblink(t,32.,68.,109.),
      tip=-11.+4.62*dip+6.67*rise,tipCurl=5.+2.1*dip,range=20.+8.84*rise+3.*sin(t*.17),
      earTurn=-10.3*cosbell(t,36.,10.)+5.64*cosbell(t,45.,6.)+9.4*cosbell(t,111.,8.),
      flop=tuple(j*(2.3*cosbell(t,20.+.45*j,6.)-1.53*cosbell(t,32.+j,5.)+2.8*cosbell(t,42.+j,6.23)+.57*sin(t*.28-j*.5)) for j in [1,2,3]))
    p['Absorb.L']=.34*dip+.18*rise
    p['Absorb.R']=.38*dip+.21*rise
    p['ring']=p['yaw']*.762
    p['earFlick.R']=4.1*cosbell(t,79.,4.)-2.3*cosbell(t,83.,3.)
    return breeze(bark(p,t-48.))

def master_path(t):
    return np.array([ground_x(t)+leap_x(t-LEAVE),0.,leap_z(t-LEAVE)])
def roll(t):
    if t<=92:p=steps(t,offset=7.68)
    elif t<=110:
        m=steps(t,offset=7.68);q=listen(t-95.)
        p=blend_pose(m,q,smooth(92.,110.,t))
        for key in feet:p[key]=join(m[key],q[key],smooth(106.,110.,t))
    elif t<=181:p=listen(t-95.)
    elif t<=190:p=blend_pose(listen(t-95.),leap(t-LEAVE),smooth(181.,190.,t))
    elif t<=234:p=leap(t-LEAVE)
    elif t<=244:p=blend_pose(leap(t-LEAVE),at_key(t-234.),smooth(234.,244.,t))
    else:p=at_key(t-234.)
    # A single unwrapped phase clock for the whole performance. Slow the wag
    # while gathering for the jump, accelerate after noticing the player again.
    def phase(t):
        return (tau*(t/16.+(1./22.6-1./16.)*integral(t,55.,118.)
           +(1./17.9-1./22.6)*integral(t,137.,152.)
           +(1./34.-1./17.9)*integral(t,180.,201.)
           +(1./20.1-1./34.)*integral(t,213.,244.)
           +(1./16.5-1./20.1)*integral(t,261.,278.)
           +(1./23.7-1./16.5)*integral(t,307.,348.))
           +.145*sin(.181*t+.1))
    p['wave']=phase(t)-phase(133.)+.81-1.876*smooth(97.,16.,t)
    p['range']+=10.95*smooth(64.,14.,t)
    p['tip']+=6.1*smooth(43.,10.,t)+8.44*smooth(31.,11.,t)
    p['tipCurl']+=5.42*smooth(54.,24.,t)
    p['tip']-=2.15*smooth(110.,93.,t)
    if t<94:
        p['wave']+=.175*sin(.142*t-.12)*smooth(93.,49.,t)
        p['swing']=tuple(v+1.93*(i+1)*smooth(51.,10.,t) for i,v in enumerate(p['swing']))
        p['blink']=max(p['blink'],lookblink(t,54.6))
        p['yaw']+=-5.8*cosbell(t,27.,16.)+8.5*cosbell(t,62.,16.)
        p['neck']+=2.62*cosbell(t,32.,11.)-4.26*cosbell(t,65.,12.)
        p['nod']+=2.4*cosbell(t,31.,11.)-4.6*cosbell(t,65.,12.)
    return breeze(p)
def isolated(fn,t,d,w,base=0):
    p=fn(t)
    p['wave']=base+tau*t*w/d
    return breeze(p)
def recap(t):
    p=standby(t)
    p['wave']=t*tau/11.;p['blink']=0.
    return breeze(bark(p,t))

# scene-independent motion library
CLIPS=[
   ('01  |  Trot   ·   轻快小跑',16,True,lambda t:steps(t,'trot'),'76 cm per stride, 142.5 cm/s. Diagonal foot pairs.'),
   ('02  |  Bound   ·   追赶',14,True,lambda t:steps(t,'bound'),'160 cm per stride, 14 frames. Rotary pursuit: LF, RF, RH, LH.'),
   ('03  |  Brake   ·   收步',48,False,lambda t:steps(t+64.),'Ease from 142.5 cm/s into a four-foot stance.'),
   ('04  |  Wait   ·   等一等',96,True,lambda t:standby(t),'Breathing, blinking, ear float and small eye movements.'),
   ('05  |  Listen   ·   回望抬爪',96,False,listen,'Look, transfer weight to the right, raise the left paw, set it down.'),
   ('06  |  Yip   ·   短叫',11,False,recap,'One call. Scale to the current 0.36 s bark cue. Silent.'),
   ('07  |  Pounce   ·   按键起落',51,False,lambda t:leap(t-15.),'Gather, push, fly, take weight, rebound. Launch 16, front feet touch 37.'),
   ('08  |  Air   ·   越过缺口',21,False,leap,'Flight interval only, 0.70 s. Trajectory supplied externally.'),
   ('09  |  Ctrl   ·   低头回唤',128,False,at_key,'Paws remain on the key. Ear lift, glance, one yip and a wag.'),
   ('10  |  Boat   ·   纸船上',96,True,lambda t:standby(t,True),'Counterbalance on a moving surface.'),
   ('00  |  Miel   ·   试镜',LAST,False,roll,'Studio review only. Armature object travels. Root bone stays unkeyed.')
]
markers=[(1,'小跑'),(71,'收步'),(103,'回头'),(114,'抬爪'),(134,'等你'),(174,'转身'),(197,'蓄力'),(205,'离地'),(226,'触键'),(229,'压下 Ctrl'),(254,'探看'),(275,'回唤'),(288,'叫声峰值'),(318,'摇尾')]
def new_act(obj,title,archive=False):
    a=D.actions.new(title)
    a.use_fake_user=archive
    sl=a.slots.new('OBJECT',obj.name)
    bag=a.layers.new('Performance').strips.new(type='KEYFRAME').channelbag(sl,ensure=True)
    return a,sl,bag
def bind_act(obj,act,slot):
    obj.animation_data_create()
    obj.animation_data.action=act;obj.animation_data.action_slot=slot
def fcurve(bag,x,data,path,group_name,sub=0,hold=True):
    fc=bag.fcurves.new(path,index=sub,group_name=group_name)
    x=np.asarray(x)
    y=np.asarray(data)
    if hold and np.max(y)-np.min(y)<1e-6:
        x=x[[0,-1]];y=y[[0,-1]]
    count=len(x);kp=fc.keyframe_points
    kp.add(count)
    kp.foreach_set('co',np.stack([x,y],axis=1).astype('f').ravel())
    kp.foreach_set('interpolation',np.full(count,1,'i'))
    fc.update()
def quats(q):
    for i in range(1,len(q)):
        if np.dot(q[i-1],q[i])<0.:q[i]=-q[i]
    return q
def bake(arm,entry,*,travel_fn=None,dense=False):
    name,d,cycle,maker,note=entry
    film=maker is roll
    a,sl,bag=new_act(arm,name,True)
    a['Notes']=note;a['Length_seconds']=d/30.;a['Period_frames']=d
    times=np.arange(0.,d+.01,.25) if dense or (name[:2] in ('01','02','03')) else (np.r_[np.arange(0.,110.,.25),np.arange(110,d+1)] if film else np.arange(d+1))
    frames=times+1.
    pts=[maker(t) for t in times]
    locs=[calc_basis(arm,solve(p)) for p in pts]
    path=np.array([(travel_fn(t)*S if travel_fn is not None else master_path(t)*S if film else [0.,0.,0.]) for t in times])
    for i in range(3):fcurve(bag,frames,path[:,i],'location','Studio  /  Travel',i)
    for k in BONES:
        if k=='Root':continue
        tags='pose.bones["'+k+'"]'
        y=np.array([f[k] for f in locs])
        q=quats(y[:,3:])
        for index in range(3):fcurve(bag,frames,y[:,index],tags+'.location',k,index)
        for index in range(4):fcurve(bag,frames,q[:,index],tags+'.rotation_quaternion',k,index)
    for side in ('.L','.R'):
        values=[p.get('blink',0.) if not p.get('blink'+side) else p['blink'+side] for p in pts]
        fcurve(bag,frames,values,'pose.bones["Head"]["Blink'+side+'"]','Head')
    for prop in ('Drift','Rise'):
        if prop not in arm.pose.bones['Tail.10']:continue
        fcurve(bag,frames,[p.get(prop,.0) for p in pts],'pose.bones["Tail.10"]["'+prop+'"]','Tail.10')
    from layers import channels,envelopes
    values=[envelopes(p) for p in pts]
    for channel,k,prop,note in channels():
        fcurve(bag,frames,[v[channel] for v in values],'pose.bones["'+k+'"]["'+prop+'"]',k)
    a.use_frame_range=True;a.frame_start=1.;a.frame_end=float(d+1)
    a.use_cyclic=cycle
    if cycle:
        error=0.
        for fc in bag.fcurves:
            delta=abs(fc.keyframe_points[0].co.y-fc.keyframe_points[-1].co.y)
            error=max(error,delta)
        assert error<.00008,(name,error)
    print('CLIP',name,d,'keys',sum(len(f.keyframe_points) for f in bag.fcurves),flush=True)
    if film:
        bind_act(arm,a,sl)
        for frame,title in markers:Sc.timeline_markers.new(title,frame=frame)
    return a
def animate_all(arm):
    for b in arm.pose.bones:b.rotation_mode='QUATERNION'
    for entry in CLIPS:
        if 'takeonly' not in sys.argv or entry[3] is roll:
            bake(arm,entry)
    Sc.frame_start=1;Sc.frame_end=LAST+1;Sc.frame_set(1)
    Sc.render.fps=30; Sc.render.fps_base=1.
    Sc.sync_mode='FRAME_DROP'
    C.view_layer.update()
