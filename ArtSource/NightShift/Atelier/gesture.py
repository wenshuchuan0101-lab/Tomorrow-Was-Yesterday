"""Additional authored performances, 30 Hz. All clips are in place.
The carry in the game is evaluated between the two moving metacarpals.
"""
def clean(f):
    # Undo the lead's older cinematic track and use a foot origin for this cast.
    return {n:(I4 if n=='root' else T((0,0,zend))@RY(-pend)@m) for n,m in atdesk(f).items()}
def poseblend(a,b,q):
    if q<=.00001:return a
    if q>=.99999:return b
    # Interpolate parent-local motion so elbows and fingers keep their lengths.
    o={}
    for n in bind:
        aa=localstate(a,n);bb=localstate(b,n)
        m=Matrix.LocRotScale(aa[0].lerp(bb[0],q),aa[1].slerp(bb[1],q),aa[2].lerp(bb[2],q))
        o[n]=o.get(parent[n],I4)@rest[n]@m@pinv[n]
    return o

def act(f,which):
    walk=which in ['Walk','Port','Join']
    cycle=32 if walk else 270
    t=f%cycle if which in ('Walk','Port','Join','Look','Breathe','Brush') else f
    phi=tau*t/cycle
    breath=sin(phi*(1 if walk else 3))
    benddown=env(t,4,29,35,62) if which=='Kneel' else 0.
    offering=which in ('Offer','Stow','Drop')
    placed=smooth(t,12,30) if offering else 0.
    goto=env(t,1,22,28,51) if offering else 0.
    prep=smooth(t,29,45) if offering else 0.
    grabbed=smooth(t,27,34) if which=='Kneel' else (1.-prep if offering else 1. if which=='Port' else 0.)
    swivel=env(t,117,141,243,266) if which=='Look' else 0.
    reach=env(t,114,143,242,261) if which=='Look' else 0.
    broom=(.61+.31*sin(2*phi)) if which=='Brush' else 0.
    seen=env(t,49,73,104,151) if which in ('Breathe','Brush') else 0.
    joining=which=='Join'
    bstep=1 if walk else 0
    swing=(sin(phi+.075)*bstep)
    lift=sin(phi*2-.93)*.91 if walk else .29*breath
    hipmove=V((-.31-9.8*benddown,1.29*sin(phi+1.32)*bstep+1.87*seen+1.32*swivel,86.55+lift-46.8*benddown-2.58*goto))
    pelvis=axes(-4.5*swing+5*swivel,1.61+22*benddown,-1.21*bstep*cos(phi)+.92*seen)
    tr=V((4.34*swing+25*swivel+4*seen+9*broom,2.25+breath*.56+grabbed*5.6+61*benddown+goto*12+6.3*broom,-1.16*swing+2.29*seen))
    hr=V((1.65*swing+57*swivel+16*seen+3.36*breath-12*joining,2.7+12*grabbed+64*benddown+17*goto+9*broom-3*swivel+1.88*breath-4*joining,-2.61*seen-2.75*swivel+1.21*breath))
    d={'root':I4, 'pelvis':frame('pelvis',hipmove,pelvis)}
    for n,k in (('spine.01',.52),('spine.02',.8),('chest',1.)):d[n]=frame(n,d[parent[n]]@bind[n],axes(*(tr*k)))
    for n,k in (('neck',.46),('head',1.)):d[n]=frame(n,d[parent[n]]@bind[n],axes(*(tr.lerp(hr,k))))
    eyelid=blinks(t,49,126,188,243) if not walk else 0.
    facepose(d,False,eyelid,.67*swivel+.48*seen+.16*breath,-.59*grabbed-.3*broom,seen+swivel+.17*breath,.19+.68*swivel+.61*grabbed+.16*joining,.2*seen+.06*grabbed,t,.9*swing+.76*benddown,.91*breath)
    for s in (-1,1):
        th,shn,ft=[on(n,s) for n in ('thigh','shin','foot')]
        hp=d['pelvis']@hip(s)
        # Each shoe is planted through half of the cadence. UE speed is 80 cm/second.
        gait=(t/32+(0 if s==1 else .5))%1.
        if walk:
            if gait<.5:step=21.333333-85.333332*gait;dz=0;toe=0
            else:
                u=(gait-.5)*2;step=mix(-21.333333,21.333333,u-sin(2*pi*u)*.21)
                dz=5.31*sin(u*pi)**1.54;toe=13*sin(tau*u)*sin(pi*u)
        else:step=-.91*s;dz=toe=0
        foot=V((step-6.51*benddown+3.65*s*benddown,(9.19+6.5*benddown)*s,8.32+dz))
        kn,fp=dual(hp,foot,V((1.,s*(.17+.69*benddown),.01)),(hip(s)-knee(s)).length,(knee(s)-ankle(s)).length)
        d[th]=aim(th,hp,kn,(Y,RZ(3*s)@Y))
        d[shn]=aim(shn,kn,fp,(Y,RZ(3*s)@Y))
        d[ft]=frame(ft,fp,RZ(s*(5.37+17*benddown))@RY(toe))
        cl,ua,fa,hd=[on(n,s) for n in ('clavicle','upperarm','forearm','hand')]
        sh=d['chest']@shoulder(s)+V((1.83*grabbed+.58*benddown,-.6*s*grabbed,.76*grabbed-.34*s*swing))
        raw=(cos(phi)*s*bstep)
        goal=hipmove+V((6.-13.76*raw+1.2*breath,s*(17.46+.34*breath),-7.1+4*raw*raw-1.9*raw))
        spin=axes(-6.*s,76+13*raw,-71*s)
        pole=V((-.96,.31*s,-.17))
        if which=='Brush':
            goal=V((28+4*breath,12*s+13*sin(3*phi),105+7*s+1.6*breath))
            spin=axes(-48*s,10,-72*s)
            pole=V((-.74,.56*s,-.74))
        elif (joining and s==1) or reach>0 and s==1:
            u=1 if joining else reach
            goal=goal.lerp(V((31+1.1*breath,s*28,104+.85*breath)),u)
            spin=slerp(spin,axes(16,-2,-129),u)
            pole=pole.lerp(V((-.6,.53*s,-.57)),u)
        if which=='Kneel' or offering or which=='Port':
            w=1. if which=='Port' else smooth(t,2,27) if which=='Kneel' else smooth(t,51,33)
            bottom=V((32.,(10.36-3.4*grabbed)*s,12.6))
            hold=V((28.9,6.94*s,107.1+lift+.31*swing))
            hold=hold.lerp(bottom,benddown)
            if offering:
                point=V((44 if which!='Drop' else 50,7.7*s,(101 if which=='Offer' else 83 if which=='Stow' else 110)))
                hold=hold.lerp(point,goto)
            goal=goal.lerp(hold,w)
            spin=slerp(spin,axes(-14.11*s,3.5+37*benddown+4*placed,-70*s),w)
            pole=pole.lerp(V((-.48,.83*s,-.76)),w)
        el,wr=dual(sh,goal,pole,(shoulder(s)-elbow(s)).length,(wrist(s)-elbow(s)).length)
        d[cl]=aim(cl,d['chest']@bind[cl],sh)
        d[ua]=aim(ua,sh,el)
        xx=(wr-el).normalized()
        perp=spin@Z
        ori=fixaxis(xx,perp if perp.cross(xx).length>.22 else spin@X)@handspace(s).transposed().to_4x4()
        base=d[ua].to_3x3()
        v0=(base@(wrist(s)-elbow(s))).normalized()
        tiny=v0.rotation_difference(xx).to_matrix()@base
        twist=(ori.to_3x3()@tiny.transposed()).to_quaternion()
        if twist.w<0:twist.negate()
        angle=2*atan2(V((twist.x,twist.y,twist.z)).dot(xx),twist.w)
        d[ua]=frame(ua,sh,(Quaternion((el-sh).normalized(),.19*angle).to_matrix()@base).to_4x4())
        d[fa]=frame(fa,el,Quaternion(xx,-.32*angle).to_matrix().to_4x4()@ori)
        d[hd]=frame(hd,wr,spin@handspace(s).transposed().to_4x4())
        for j,key in enumerate(fingers):
            press=grabbed+(.84 if which=='Brush' else 0)
            if key=='thumb':z=(2+5*press,4.+5*press,1.8+8*press)
            else:z=(7+j*2+2*press,11+4*j+16*press,5.3+2*j+12*press)
            bend(d,d[hd],spin,key,s,*z)
    return d
def arise(f):
    # Start from the typing-loop break, leave the papers on the table and
    # transfer body weight forward before extending the legs.
    ct=min(f,6)
    f0=clean(118+ct);f1=act(0,'Breathe')
    q=smooth(f,6,43)
    d=poseblend(f0,f1,q)
    dip=env(f,1,16,22,39)
    offset=V((8.5*dip,0,1.6*dip))
    for n in list(d):
        if n!='root':d[n]=T(offset)@d[n]
    for s in (-1,1):
        th,sh,ft=[on(n,s) for n in ('thigh','shin','foot')]
        hp=d['pelvis']@hip(s)
        take=smooth(f,2+4*s,17+5*s)
        anchor=(f0[ft]@ankle(s)).lerp(f1[ft]@ankle(s),take)+V((0,0,4.4*sin(take*pi)))
        kn,fp=dual(hp,anchor,V((1,.12*s,.01)),(hip(s)-knee(s)).length,(knee(s)-ankle(s)).length)
        d[th]=aim(th,hp,kn,(Y,RZ(3*s)@Y));d[sh]=aim(sh,kn,fp,(Y,RZ(3*s)@Y))
        d[ft]=frame(ft,fp,RZ(5*s))
    return d
def wake(f):
    p=clean(min(145,113+f*.54)) if f<73 else arise(min(45,(f-73)*1.17))
    if f<73:
        h=p['head']
        look=smooth(f,9,36)
        adjust=axes(-15*look,-4*look,-3.74*look)
        p['head']=pivot(h@bind['head'],adjust)@h
        lip=env(f,15,21,29,36)*.65+env(f,33,37,42,48)*.38+env(f,45,48,51,55)*.84
        facepose(p,False,blinks(f,10,58),-.37*look,.21*look,.56*look,look*.91,lip,f,.36*look,.29*look)
    if f>42 and f<73:p=poseblend(p,arise(0),smooth(f,42,73))
    if f>110:p=poseblend(p,act(f-110,'Join'),smooth(f,110,132))
    return p
for name,count,loop in [('Office',300,True),('Port',32,True),('Walk',32,True),('Join',32,True),('Kneel',65,False),('Offer',53,False),('Stow',53,False),('Drop',53,False),('Look',270,True),('Brush',270,True),('Breathe',270,True),('Arise',45,False),('Choose',132,False)]:
    generator={'Office':clean,'Arise':arise,'Choose':wake}.get(name,lambda f:act(f,name))
    c=newclip('AN_'+name,count,generator,loop);ship(c.name,clip=c)
