# Low-pass the weight transfer, with a hard geometric reach envelope for each leg.
@lru_cache(None)
def locomotion(f):
    b,tm,q=getbody(f,False)
    if f<112:greeting(b,f)
    h=b['hip']
    sup=tread(f)
    tr=b['torso']
    hr=b['face']
    ph=phase(f)
    a=lead(f)[5]
    contact=env(f,117,142,769,783)
    aim=delta(a,heading(f))
    advance=delta(heading(f),heading(f+6.))
    shift=travelhip(f)
    shift.x+=.12*sup*cos(ph)
    # Lift weight from the seat before the change of direction.
    if 108<f<146:
        shift.x+=2.08*env(f,108,119,130,146)
    if 763<f<808:
        shift.x+=ease(f,(763,0),(772,.0),(779,4.6),(785,7.7),(792,2.5),(802,0))
    if f>=131 and f<779:
        h.y+=shift.y
    h.x+=shift.x
    # Timing intentionally offset. Eyes anticipate, then head, shoulders, feet.
    tr.x+=contact*(aim-advance*.174)-sup*3.03*sin(ph-.07)
    tr.y+=sup*(-1.32+.58*cos(2*ph+.55))
    tr.z+=sup*(-1.17*cos(ph+.28)-.024*advance)
    hr.x+=contact*(aim-.48*advance)-sup*.88*sin(ph-.29)
    hr.y+=sup*(2.7+.43*sin(2*ph+.49))
    hr.z+=sup*(.41*cos(ph+.49))
    b['eyes'].x-=.0098*advance*contact
    turn=hiprot(f,tr) if contact>.0 else axes(.12*tr.x,.16*tr.y,.12*tr.z)
    if 0.<contact<1.:turn=slerp(axes(.12*tr.x,.16*tr.y,.12*tr.z),turn,contact)
    # About 3 cm down in double support, 0.4 cm motion during standing breath.
    h.z+=sup*(-1.94+1.37*cos(ph*2-.16))
    h.z+=.137*sin(tau*(f-139.)/102.)*env(f,127,146,753,769)
    safe=leglimit(h,turn,f)
    return b,tm,q,turn,safe
@lru_cache(None)
def hipht(f):
    desired=locomotion(f)[4]
    # Ease into a reach limit over two or three frames, avoiding IK pops near extension.
    return min(desired,min(locomotion(max(0,min(822,f+j)))[4]+.131*j*j for j in range(-6,7)))
def gaitbody(f):
    b,tm,q,turn,h=locomotion(f)
    b={n:v.copy() for n,v in b.items()}
    filt=sum(hipht(max(0,min(822,f+k)))*w for k,w in [(-2,.071),(-1,.242),(0,.374),(1,.242),(2,.071)])
    b['hip'].z=min(filt,h)
    return b,tm,q,turn

def armgoal(f,s,sh):
    ph=phase(f);m=tread(f)
    twist=delta(lead(f)[5],heading(f))
    # Lead a walk with the upper arms. Follow with forearm and wrist.
    swing=m*s*sin(ph-.11)
    upper=-1.8+12.35*swing
    flex=16.+m*(1.51+4.73*s*sin(ph-.79))
    extension=upper+flex
    r=RZ(twist)
    upperdir=r@RY(-upper)@RX((6.8+1.34*m)*s)@(-Z)
    foredir=r@RY(-extension)@RX((3.1-.84*m)*s)@(-Z)
    pose=sh+upperdir*(shoulder(s)-elbow(s)).length+foredir*(elbow(s)-wrist(s)).length
    spin=r@axes(-s*4.2,91.4-extension+3.76*s*m*cos(ph-.72),s*(-70.8+.9*sin(ph)))
    return pose,spin

