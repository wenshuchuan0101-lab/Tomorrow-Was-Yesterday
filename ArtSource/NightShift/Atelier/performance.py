# Office vignette / 30 frames per second. Animation keys are relative to the existing
# lead's sequence anchor. Nothing here changes the cut timing or moves a game actor.
seq=json.loads((here/'evaluated.json').read_text(encoding='utf8'))
@lru_cache(None)
def track(a):
    c=seq[a]['MovieScene3DTransformTrack'][0][3]
    return tuple(tuple((float(t),v) for t,v in k) for k in c[:6])
@lru_cache(None)
def readtrack(a,f):
    return tuple(sample(row,f)[0] for row in track(a))
def lead(f):return readtrack('Team Lead Seated Body',f)
def localpt(t,p):
    x,y,z,r,pit,yaw=lead(t)
    return RZ(yaw)@V((p[0]-x,y-p[1],p[2]))
def delta(a,b):return ((a-b+180)%360)-180
def ease(f,*a):return curve(tuple((t,v) for t,v in a),f)[0]
def env(f,a,b,c,d):return smooth(f,a,b)*smooth(f,d,c)
def blink(f,ct,width=1):return env((f-ct)/width,-3.04,-.42,.31,3.75)
def blinks(f,*ct):return max(blink(f,t) for t in ct)
def facepose(d,opening,blinkval,dy,dz,brow,smirk,gap,f,swish,lag):
    h=d['head']
    # Jaw + lip edges and independent corners, as well as the cheek below them.
    d['jaw']=h@pivot(bind['jaw'],RY(gap*4.82+.18))
    d['lip.low']=d['jaw']@T((.03*gap,0,-.022*gap))
    d['lip.top']=h@T((.065*gap,0,.025*smirk+.078*gap))
    d['bob.back']=h@pivot(bind['bob.back'],axes(.28*lag,-1.38*swish,.46*lag))
    for s in (-1,1):
        side=lambda n:on(n,s)
        lid=side('blink')
        k=limit(blinkval)
        d[lid]=h@T((.035*k,0,-2.22*k))
        d[side('gaze')]=h@T((.018*abs(dy),.211*dy,.132*dz))
        n=side('brow')
        d[n]=h@T((-.028*brow,0,.315*brow-.095*k+.074*s*smirk))@pivot(bind[n],RX(-s*(3.76*brow+.94*smirk)))
        d[side('corner')]=h@T((-.062*smirk,s*(.129*smirk-.052*gap),(.326+.139*s)*smirk-.078*gap))
        n=side('bob')
        d[n]=h@pivot(bind[n],axes(.44*lag,-1.7*swish+.56*s*lag,1.28*lag+.43*s*swish))
# Alternate staccato and connected phrases, with an intentional rest before the glance.
period=300
taps=[(4,1,'index'),(9,-1,'middle'),(14,1,'middle'),(17,-1,'index'),(24,-1,'ring'),(28,1,'index'),
      (34,1,'middle'),(41,-1,'index'),(47,-1,'middle'),(51,1,'thumb'),(58,-1,'index'),(65,1,'ring'),
      (70,-1,'middle'),(77,1,'little'),(84,-1,'index'),(91,1,'index'),(100,-1,'middle'),
      (211,-1,'index'),(218,1,'middle'),(223,-1,'middle'),(229,1,'index'),(236,-1,'thumb'),
      (239,1,'ring'),(244,-1,'index'),(251,1,'middle'),(255,-1,'index'),(261,1,'index'),
      (269,1,'middle'),(278,-1,'ring'),(284,1,'index'),(288,-1,'index'),(295,-1,'middle')]
def tap(f,s,digit=None,offset=0):
    if not digit:return max(bell((f-t-offset+150)%300-150,0,3.08) for t,a,n in taps if a==s)
    return max((env((f-t+150)%300-150,-3.47,-.11,.21,3.12) for t,a,n in taps if a==s and n==digit),default=0)
# Nominal room position is in the shared gameplay coordinates.
xend,yend,zend,_,pend,angend=lead(821)
def seating(f):
    return 1.-smooth(f,102,144)+smooth(f,770,786)
def stance(f):
    if f<=141:return smooth(f,103,140)
    if f>=770:return smooth(f,786,770)
    return 1.
run('gait')
def getbody(f,loop):
    tm=f%period if loop else (f-822)%period
    step=strider(f) if not loop else 0.
    theta=phase(f);wt=seating(f) if not loop else 1.
    q=1 if loop else smooth(f,788,810)
    breath=sin(tau*tm/period*3-.25)
    rest=env(tm,104,134,163,202)
    listen=env(tm,118,139,164,187)
    lift=env(tm,109,128,174,193)
    cturn=env(tm,125,148,164,194)
    look=env(tm,117,138,161,181)
    chin=env(tm,105,124,165,190)
    gx=ease(tm,(0,-.26),(9,-.26),(26,-.1),(50,.21),(65,.21),(75,.04),(96,-.07),
                (103,-.07),(109,.16),(112,.16),(117,.91),(130,.91),(144,.32),(161,.34),
                (168,-.45),(180,-.45),(197,-.06),(213,.26),(239,.14),(258,-.06),(267,-.04),(281,-.26),(300,-.26))
    gz=ease(tm,(0,-.55),(24,-.55),(56,-.32),(98,-.75),(102,-.78),(108,.67),(124,.21),(145,.08),
            (163,.12),(170,-.7),(197,-.82),(215,-.44),(241,-.59),(268,-.55),(300,-.55))
    rythm=sin(tau*(tm+14)*2/period)
    work={
       'hip':V((457.5-xend-1.35,-.6+.21*rythm,54.28+.072*breath)),
       'torso':V((-6.35+7.28*cturn,13.71-4.77*rest+.37*breath,-2.05+.7*cturn+.21*rythm)),
       'face':V((-9.81+26.4*look+.93*rythm,15.04-23.5*chin+1.84*env(tm,153,159,162,167)-.52*breath,-1.88+4.15*listen)),
       'eyes':V((gx,gz,blinks(tm,46,109,168,241))),
       'cheek':V((.08+.795*env(tm,107,121,129,154)+.28*listen,-.036+.94*env(tm,127,151,162,181),
                  .25*env(tm,134,143,147,160)+.12*env(tm,150,155,158,161))),
       'hair':V((.43*breath+env(tm,113,127,133,141)-.91*env(tm,173,188,190,200),sin(tau*tm/period)+1.85*env(tm,119,129,133,144)-1.9*env(tm,170,179,181,192),0))
    }
    if loop:return work,tm,q
    x,y,z,roll,pitch,yaw=lead(f)
    see=readtrack('Team Lead Head',f)
    reach=env(f,20,51,66,95);pin=env(f,21,37,66,83)
    guide=env(f,513,538,623,644)
    stand=env(f,101,120,123,143)
    chair=env(f,719,731,745,761)
    lower=env(f,764,779,781,801)
    talk=max(bell(f,t,2.4) for t in (6,13,19,38,44,53,82,90,104,217,221,230,535,547,553,565,587,598,606,613))
    hx=ease(f,(0,-1.6),(19,-1.6),(34,2.6),(50,6.18),(65,6.58),(75,3.16),(95,-1.6),(104,-1.5),(118,4.3),(127,2.7),(139,0),(762,0),(778,-.37),(790,1.13))
    # Seat, then plant the feet and lean as the card is offered, before standing.
    hz=ease(f,(0,56.71),(22,56.71),(47,58.1),(66,58.36),(89,56.71),(103,56.71),(119,68.93),(139,89.56),
               (722,89.56),(732,88.5),(746,88.5),(760,89.56),(769,89.31),(777,76.05),(785,54.11),(789,54.53),(795,54.22))
    by=limit(-delta(see[5],yaw),-47.,47.)
    flook=env(f,24,43,55,73)
    offer=env(f,33,51,67,93)
    orig={
      'hip':V((hx+offer*(9.81+2.42*smooth(f,52,66)),offer*3.4,hz+offer*5.66)),
      'torso':V((by*.24-17.1*reach-4.1*offer-8.*guide-5.*chair,
          5.45+29.1*reach+13.21*offer+26.1*stand+21*chair+26.*lower+4.7*guide+.48*sin(f*.056),
          -2.81*reach-5.06*offer-2.3*guide)),
      'face':V((by+5.1*pin+0.,-see[4]+4.*pin-4.4*reach+3.8*stand+.37*sin(f*.17),1.3*reach+2.32*guide+0.)),
      'eyes':V((-.09+.46*pin+.011*by,-.07-.48*flook-.26*guide,blinks(f,25,84,130,209,276,342,432,512,570,628,711,757,783))),
      'cheek':V((.09+.39*talk+.47*pin,.02+.77*pin+.39*guide,.98*talk)),
      'hair':V((.55*sin(f*.049)+.7*step*sin(2*theta+.7)+1.12*stand-1.23*reach,1.16*step*sin(theta-.4)+.41*sin(f*.09)+1.43*guide,0))}
    return {n:mix(v,work[n],q) for n,v in orig.items()},tm,q

run('center')
def deskhand(t,s):
    beat=tap(t,s,None,-.68)
    release=env(t,102+1.5*s,118+2*s,186+2*s,207+s)
    twist=sin(tau*(t+22*s)*4/period)
    xx=525-xend-15.76+1.37*twist+.59*sin(tau*t*7/period+.24*s)-3.11*release
    yy=-13.93+10.09*s+.93*sin(tau*(t+s*15)*5/period)-.31*beat*s+.47*release*s
    zz=85.51+.074*twist+.19*sin(tau*t*6/period)-.24*beat-.42*release
    return V((xx,yy,zz)),axes(3.2*s-2.74+1.31*twist,2.01-.59*beat+.82*release,1.65*s-.52*twist)
def introhand(f,s,sh):
    pose,rot0=armgoal(f,s,sh)
    if f<150:
        card=localpt(f,readtrack('Staff ID Badge',min(66,f))[:3])
        if s>0:
            c=env(f,20,35,67,82)
            # Take the side of the badge, then release it into the original receiving hand.
            a=card+V((-11.66,10.37,-.28-.52*c))
            a.z=max(81.7,a.z)
            b=axes(-16.31,-3.67*c,-68.-7.5*c)
            fin=V((45.39,25.32,82.27))
            j=smooth(f,66,91)
            a,b=leftpose(f)
        else:
            a=V((47.91-2.59*env(f,24,48,66,96),-23.76-1.85*env(f,18,44,66,91),80.98))
            b=axes(5.,.23,3.02)
        retract=smooth(f,97.-3.7*s,114.-1.94*s)
        a=mix(a,V((21.6,23.7*s,86.3)),retract)+Z*1.96*sin(pi*retract)
        b=slerp(b,axes(3.46*s,6.6,-19.*s),retract)
        a+=V((12.46,8.26*s,0.6))*env(f,99,113,117,123)
        e=smooth(f,115,137)
        pose=mix(a,pose,e)
        pose.y+=2.29*s*env(f,104,113,120,127)
        rot0=slerp(b,rot0,smooth(f,120,137))
    if s==1:
        wave=env(f,511,535,618,645)
        if wave>0:
            apt=localpt(f,readtrack('Team Lead Hand',f)[:3])
            aimdir=V((651.,499.,81.2))
            dr=localpt(f,aimdir)-apt
            if dr.length<8:dr=V((10,0,-8.))
            a=degrees(atan2(dr.y,dr.x))
            a=limit(a,-70.,46.)
            pose=mix(pose,apt-V((6,1,.6)),wave)
            rot0=slerp(rot0,axes(a,25.4+1.2*sin(f*.049),-22.8),wave)
        pull=env(f,714,729,747,762)
        if pull>0:
            apt=localpt(f,readtrack('Team Lead Hand',f)[:3])
            pose=mix(pose,apt+V((-8.21,2.56,4.28)),pull)
            rot0=slerp(rot0,axes(-20.,14.63,-7.04),pull)
    wid=env(f,743 if s<0 else 746,758 if s<0 else 763,811,821)
    if wid>0:
        drop=smooth(f,770,785)
        extended=V((35.2+3.46*s+15.87*drop,(19.5-.22*drop)*s-4.6*drop,93.7-6.2*drop-1.48*s))
        extended.x+= (6.62-2.72*s)*env(f,766,779,786,798)
        pose=mix(pose,extended,wid)
        rot0=slerp(rot0,axes(-5.3*s,7.4-15.8*drop,-20.*s+14.*s*drop),wid)
    return pose,rot0
def bend(d,hand,spin,n,s,k1,k2,k3):
    prev=hand
    for j,k in enumerate((k1,k2,k3)):
        name=fbone(n,j,s)
        center=prev@bind[name]
        prev=pivot(center,spin@RY(k)@spin.transposed())@prev
        d[name]=prev
# Calibrated using the real keycap profile of computer_keyboard_3d_model_Clone1_Clone3.
def keytop(x,y):return 80.48+.079*(x+xend-525)
def digits(d,hand,spin,f,s,loop,t,q):
    pointing=env(f,516,539,625,643) if s==1 and not loop else 0.
    handling=1. if s==1 and not loop and f<=70 else 0.
    walk=(1-smooth(f,719,734))*smooth(f,106,139) if not loop else 0.
    curl=env(f,721,731,744,752) if s==1 and not loop else 0.
    pressure=env(t,106,117,192,210)
    axis=spin@Y
    for i,n in enumerate(fingers):
        thumb=(n=='thumb')
        k=tap(t,s,n);isg=pointing if n not in ('index','thumb') else 0.
        flat=1 if n=='index' else .76
        base=2.42+walk*6.9+isg*14+curl*8
        curl0=(base,3.18+walk*9.1+isg*23+curl*24,1.65+walk*4.52+isg*11+curl*11)
        if thumb:curl0=(.71,1.76+walk*2.+isg,1.5)
        if n=='index' and pointing:curl0=tuple(mix(a,b,pointing) for a,b in zip(curl0,(-2.3,-4.96,-.84)))
        if handling:
            holdbadge(d,hand,spin,n,s,f,curl0)
            continue
        k0,k1,k2=curl0
        if q>0:
            # Desired pressure at the pad. Solve the proximal joint last so
            # the finger reaches the sloping key even while the wrist is lifted.
            k1=mix(k1,(7.4 if not thumb else 4.3)+1.04*i+8.1*k-1.5*pressure,q)
            k2=mix(k2,(3.92 if not thumb else 1.2)+3.32*k-.81*i,q)
            bend(d,hand,spin,n,s,0,k1,k2)
            p=d[fbone(n,2,s)]@fingerp(n,3,s)
            a=hand@fingerp(n,0,s)
            dx=(p-a).dot(spin@X)
            dz=p.z-a.z
            pad=(.16 if not thumb else .29)-(.137 if not thumb else .006)*k
            h=keytop(p.x,p.y)+pad+(.92+.118*i)*(1.-k)-.25*pressure+.102*sin(tau*(t+5*i)*9/period)*(1.-k)
            k0=mix(k0,limit(degrees(atan2(dz,dx)-asin(limit((h-a.z)/hypot(dx,dz),-.9,.89))),-20,40),q)
        bend(d,hand,spin,n,s,k0,k1,k2)
def humanpose(f,loop=False):
    if loop:
        b,tm,q=getbody(f,True)
        tri=b['torso'];turn=axes(.12*tri.x,.16*tri.y,.12*tri.z)
    else:b,tm,q,turn=gaitbody(f)
    d={'root':I4}
    hip0=b['hip']
    tr=b['torso'];hr=b['face']
    old=lead(821 if loop else f)
    shift=RY(old[4])@T((0,0,-old[2]))
    d['pelvis']=frame('pelvis',hip0,turn)
    for n,k in [('spine.01',.50),('spine.02',.80),('chest',1.)]:
        d[n]=frame(n,d[parent[n]]@bind[n],axes(*(tr*k)))
    for n,k in [('neck',.58),('head',1.)]:
        d[n]=frame(n,d[parent[n]]@bind[n],axes(*(tr.lerp(hr,k))))
    facepose(d,not loop,b['eyes'].z,b['eyes'].x,b['eyes'].y,*b['cheek'],tm,b['hair'][0],b['hair'][1])
    legs(d,f,loop,q)
    for s in (1,-1):
        cl,ua,fa,hd=[on(n,s) for n in ('clavicle','upperarm','forearm','hand')]
        shoulder_move=env(tm,120+s*4,148+s*3,164,187+s*4)
        off=tap(tm,s,None,-2.)
        sh=d['chest']@shoulder(s)
        add=V((1.92+.32*off-.92*shoulder_move*s,-s*.19,.371*off+.46*shoulder_move*s))
        carry=0 if loop or s<0 else env(f,23,48,66,90)
        sh+=q*add+V((6.63,1.76,2.46))*carry
        if not loop and s<0:sh+=V((-4.78,.85,3.67))*env(f,22,47,68,94)
        goal,spin=deskhand(tm,s)
        if not loop:
            otherpt,otherrot=introhand(f,s,sh)
            goal=mix(otherpt,goal,q)+Z*2.2*env(f,775,789,798,809);spin=slerp(otherrot,spin,q)
        swing=0. if loop else smooth(f,114,144)*smooth(f,734,712)
        pole=V((-.39-.62*swing,(.486+.349*q)*s,-1.+.73*swing))
        if not loop:
            pivotwalk=RZ(delta(lead(f)[5],heading(f)))
            neutral=pivotwalk@V((-1.,.39*s,-.216))
            pole=pole.lerp(neutral,env(f,122,146,700,730)*(1.-(env(f,505,541,620,650) if s>0 else 0)))
        if not loop and s<0:pole=pole.lerp(V((-.618,-.50,-.798)),env(f,17,42,68,92))
        if not loop:pole=pole.lerp(V((-.6,1.17*s,-.52)),env(f,760,774,793,810))
        u0=(shoulder(s)-elbow(s)).length;u1=(wrist(s)-elbow(s)).length
        if s==1 and not loop and f<97:sh=shoulderreach(sh,goal,f)
        if not loop and 751<f<794:
            reach=(goal-sh);l=reach.length
            goal-=reach.normalized()*(.5*((l-53.15)+sqrt((l-53.15)**2+1.31)))*env(f,751,759,781,794)
        el,wr=dual(sh,goal,pole,u0,u1)
        d[cl]=aim(cl,d['chest']@bind[cl],sh)
        d[ua]=aim(ua,sh,el)
        perp=spin@Z
        # Roll through the forearm as the hand turns, keeping the wrist section round.
        xx=(wr-el).normalized()
        h=fixaxis(xx,perp)
        if perp.cross(xx).length<.25:h=fixaxis(xx,spin@X)
        # Divide long-axis roll between upper arm, forearm and wrist. Keep both
        # IK end points and the exact card/palm transform unchanged.
        ori=h@handspace(s).transposed().to_4x4()
        d0=d[ua].to_3x3()
        v0=(d0@(wrist(s)-elbow(s))).normalized()
        minimal=v0.rotation_difference(xx).to_matrix()@d0
        twist=(ori.to_3x3()@minimal.transposed()).to_quaternion()
        if twist.w<0:twist.negate()
        twistangle=2.*atan2(V((twist.x,twist.y,twist.z)).dot(xx),twist.w)
        roll=Quaternion((el-sh).normalized(),.17*twistangle)
        d[ua]=frame(ua,sh,(roll.to_matrix()@d0).to_4x4())
        d[fa]=frame(fa,el,Quaternion(xx,-.295*twistangle).to_matrix().to_4x4()@ori)
        d[hd]=frame(hd,wr,spin@handspace(s).transposed().to_4x4())
        digits(d,d[hd],spin,f,s,loop,tm,q)
    for n in list(d):
        if n!='root':d[n]=shift@d[n]
    return d
def atdesk(f):return humanpose(f,True)


