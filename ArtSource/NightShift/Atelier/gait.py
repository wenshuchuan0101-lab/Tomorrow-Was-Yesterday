# Centre of pressure timetable and leg solve, in cm. UE X/Y stay in the source
# coordinate system until conversion into Blender's reflected actor-local frame.
# There is exactly one world translation, the existing Level Sequence anchor.
@lru_cache(None)
def center(t):
    x,y=lead(round(t,4))[:2]
    return V((x,y,0.))
@lru_cache(None)
def heading(t):
    # The original storyboard turns long after it starts backing around the chair.
    # Anticipate it at the hips. At the other corners turn into the same path.
    yaw=lead(t)[5]
    dr=center(t+5.)-center(t-5.)
    travel=degrees(atan2(dr.y,dr.x))
    mixin=env(t,144,155,502,516)+env(t,638,649,717,726)
    aim=yaw+delta(travel,yaw)*.48*mixin
    if t<173:
        rot=ease(t,(0,90),(109,90),(119,101),(129,127),(136,167),(146,210),(153,221),(160,205),(168,183),(174,177))
        aim=mix(rot,aim,smooth(t,159,173))
    elif 493<t<629:
        aim=mix(aim,ease(t,(493,105),(510,140),(517,163),(524,208),(535,240),(548,244),(595,244),(618,244),(629,243)),smooth(t,493,515))
    elif 629<=t<670:
        aim=mix(ease(t,(629,243),(634,223),(641,176),(646,134),(652,109),(660,128),(670,169)),aim,smooth(t,651,670))
    elif t>718:
        aim=mix(aim,ease(t,(716,262),(725,259),(737,250),(746,256),(752,283),(759,303),(765,338),(771,360),(790,360)),smooth(t,718,725))
    return aim
def basis(a):
    # forward, actor left
    w=radians(a)
    return V((cos(w),sin(w),0.)), V((sin(w),-cos(w),0.))
def cadence(a,b,N):
    # Keep steps near 56 cm. Slightly increase cadence in the quicker stretches.
    timestamps=[(0.,a)]
    for j in range(a+1,b+1):
        v=(center(j)-center(j-1)).length
        timestamps.append((timestamps[-1][0]+.375+.625*limit(v/4.05,.76,1.30),j))
    return [round(sample(timestamps,i/N*timestamps[-1][0])[0],2) for i in range(N+1)]
footbeats={1:[],-1:[]}
def placefoot(s,t,first,last,direction=None,land=None,dx=0,sep=6.95,roll=1):
    a=heading(t) if direction is None else direction
    fw,left=basis(a)
    support=center(t)+fw*dx+left*s*sep if land is None else V((*land,.0))
    footbeats[s].append((first,last,support,a-s*1.65,roll))
# During the greeting the feet are under the meeting table, then withdrawn
# under the seat. Following footbeats are stationary even when the anchor turns.
for s in (1,-1):
    placefoot(s,0,-200,88 if s==1 else 102,90,(613+11.74*s,-495.67+4.08*s),roll=0)
placefoot(1,107,101,122,93,(623.1,-508.),roll=0)
placefoot(-1,124,115,135,140,(602.2,-521.4),roll=.2)
placefoot(1,136,133,143,183,(612.74,-508.1),roll=.25)
placefoot(-1,148,141,155,225,(596.15,-548.7),roll=.69)
def streamsteps(s,times,entry,leave):
    for i,t in enumerate(times):
        nextt=times[i+1] if i<len(times)-1 else None
        first=(times[i-1]+t)/2-.72 if i else entry
        last=(nextt+t)/2+.82 if nextt else leave
        # lead the corner by one frame, so the leg follows the intended arc
        angle=heading(t+1.1)
        placefoot(s,t,first,last,angle,dx=-.46,sep=7.41,roll=.86 if i==len(times)-1 else 1.)
        s=-s
    return s
assert streamsteps(1,cadence(160,506,26),153,513)==-1
placefoot(-1,518,511,525,197,(714.8,524.2),roll=.45)
placefoot(1,529,523,624,236,(702.7,544.8),roll=.19)
placefoot(-1,539,534,636,249,(716.6,530.67),roll=.08)
placefoot(1,638,634,646,162,(711.5,547.4),roll=.32)
assert streamsteps(-1,cadence(651,716,5),644,723)==-1
placefoot(-1,729,721,745,244,(460.25,504.60),roll=.23)
placefoot(1,741,734,751,264,(438.56,507.6),roll=.16)
placefoot(-1,754,749,762,288,(465.25,484.82),roll=.34)
placefoot(1,763,760,798,350,(465.68,435.93),roll=.25)
placefoot(-1,768,767,789,360,(474.6,455.5),roll=.17)
# feet settle while the wheeled chair glides under the desk.
def aftpos(s):return V((43.72-4.81*s,(10.41+s*.29)*s-1.51,8.32))
# y conversion for yaw 360. In seated posture feet are in the original positions.
for s in (1,-1):
    aft=aftpos(s)
    placefoot(s,820,809 if s==1 else 799,1200,360-(1.04*s+3.17)+s*1.65,(xend+aft.x,yend-aft.y),roll=0.)
    assert all(f[1]<g[0] for f,g in zip(footbeats[s],footbeats[s][1:]))
def footpivot(stance,tilt):
    first,last,xy,yaw,_=stance
    # Rotate about heel or ball of the foot. Keep the supporting edge still.
    if abs(tilt)<.0001:return xy.copy()+Z*8.32
    v=V((16.94 if tilt>0. else -6.04,0.,-8.17))
    deltaP=v-RY(tilt)@v
    return xy+basis(yaw)[0]*deltaP.x+Z*(8.32+deltaP.z)
@lru_cache(None)
def sole(t,s):
    line=footbeats[s]
    for i,st in enumerate(line):
        first,last,xy,yaw,w=st
        if first<=t<=last:
            tilt=w*(15.6*smooth(t,last-3.95,last)-9.4*smooth(t,first+3.15,first))
            return footpivot(st,tilt),yaw,tilt
        if t<first:
            old=line[i-1];prior=old[1]
            h=lin(t,prior,first);k=h*h*(3.-2*h)
            a,b=15.6*old[-1],-9.4*w
            p0=footpivot(old,a);p1=footpivot(st,b)
            pitch=mix(a,b,smooth(h,.133,.887))+2.05*sin(pi*h)**2*max(old[-1],w)
            p=p0.lerp(p1,k)
            # Shoes clear each other with a slight outside arc. Vertical lift remains small.
            angle=old[3]+delta(yaw,old[3])*k
            fw,lt=basis(heading(t))
            otherpt=None
            for o in footbeats[-s]:
                if o[0]<=t<=o[1]:
                    otherpt=o[2];break
            w=sin(pi*h)**2
            lat=(p-center(t)).dot(lt)*s
            # Follow the turn rather than the straight chord between footprints.
            # Deflect only the airborne shoe. Nothing changes the ground anchors.
            want=7.67
            if otherpt is not None:
                other=(otherpt-center(t)).dot(lt)*s
                want=max(want,other+14.7)
            p+=lt*(s*w*(want-lat))
            if s>0 and 646<t<657.08:
                # The heel of the first outward step skirts the supporting toe.
                p+=lt*(3.52*w)
            stride=(p1-p0).length
            clearance=(1.39+2.34*limit(stride/96.))*sin(pi*h)**1.41
            p.z=max(p.z,footpivot(st,pitch).z)+clearance
            return p,angle,pitch
    raise ValueError(t)
def planted(t,s):
    return any(first+3.15<=t<=last-3.95 for first,last,*_ in footbeats[s])
def strideclock():
    frames=[]
    for s in (1,-1):
        for first,last,_,_,roll in footbeats[s]:
            if first>118 and first<780:
                frames.append((.5*(first+last) if last-first<32 else first+7,s))
    frames.sort()
    frames+=[(800,-frames[-1][1])]
    # Smooth, alternating phase through the centre of each planted step.
    return tuple((v[0],j*pi+(0 if frames[0][1]>0 else pi)) for j,v in enumerate(frames))
timing=strideclock()
def phase(f):
    return curve(timing,f)[0]
@lru_cache(None)
def tread(f):
    # Strength of the alternating pose comes from actual progress, not the clip clock.
    speed=(center(f+4)-center(f-4)).length/8
    return min(.98, .32+.61*speed/4.16)*(env(f,123,155,507,535)+env(f,626,653,716,731)+.56*env(f,744,753,762,773))
def strider(f):return tread(f)
def footprint(f,s):
    wp,az,tilt=sole(f,s)
    return localpt(f,wp),delta(lead(f)[5],az),tilt
def hiprot(f,tr):
    smoothheading=delta(lead(f)[5],heading(f))
    return axes(smoothheading+.15*(tr.x-smoothheading)+4.85*tread(f)*sin(phase(f)),.16*tr.y,.23*tr.z+1.21*tread(f)*cos(phase(f)))
def travelhip(f):
    s=tread(f);ph=phase(f)
    # Place the centre of mass over the load-bearing hip. No widened runway gait.
    return RZ(delta(lead(f)[5],heading(f)))@V((.52*s*cos(2.*ph+.62),1.74*s*cos(ph+.066),0))
def leglimit(hip0,turn,f):
    h=hip0.z
    for s in (-1,1):
        p,az,k=footprint(f,s)
        h0=hip0+turn@(hip(s)-bind['pelvis'])
        L=(hip(s)-knee(s)).length+(knee(s)-ankle(s)).length-.289
        gap=mathxy=(h0.x-p.x)**2+(h0.y-p.y)**2
        h=min(h,p.z+sqrt(max(0.,L*L-gap))-(h0.z-hip0.z))
    return h
def legs(d,f,loop,q):
    for s in (-1,1):
        thigh,shin,foot=[on(n,s) for n in ('thigh','shin','foot')]
        hp=d['pelvis']@hip(s)
        if loop:fp,az,tilt=aftpos(s),1.04*s+3.17,0
        else:fp,az,tilt=footprint(f,s)
        torsoaz=0 if loop else delta(lead(f)[5],heading(f))
        turn=torsoaz+delta(az,torsoaz)*.54
        target=fp.copy()
        kneeaxis=RZ(turn)
        accommodate=0. if loop else (.092*bell(f,132,4.15)+.229*bell(f,192.1,4.41)+.143*bell(f,643.7,3.6))
        pole=kneeaxis@V((1.,(.104+.075*tread(f)*(1.-q)+accommodate)*s-.04*q,.026))
        kn,fp=dual(hp,fp,pole,(hip(s)-knee(s)).length,(knee(s)-ankle(s)).length)
        assert (fp-target).length<.05,(f,s,(target-fp).length)
        d[thigh]=aim(thigh,hp,kn,(Y,kneeaxis@Y))
        d[shin]=aim(shin,kn,fp,(Y,RZ(turn+delta(az,turn)*.39)@Y))
        d[foot]=frame(foot,fp,RZ(az)@RY(tilt))

