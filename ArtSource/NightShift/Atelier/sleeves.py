part('sleeves')
def shoulder(s):return V((-.37,12.61*s,130.64))
def elbow(s):return V((.55,20.51*s,102.24))
def wrist(s):return V((3.19,31.34*s,79.44))
def handspace(s):
    x=(wrist(s)-elbow(s)).normalized();z=x.cross(Y).normalized()
    return Matrix((x,z.cross(x),z)).transposed()
def hb(s,x,y,z):return wrist(s)+handspace(s)@V((x,y*s,z))
fingers={
     # start at the web, phalanges and finger pad, in palm coordinates
     'index':[(7.79,-2.39,.11),(11.26,-2.78,-.06),(13.74,-2.91,-.59),(15.97,-2.96,-1.44)],
     'middle':[(8.08,-.66,.12),(11.89,-.8,-.03),(14.57,-.81,-.82),(16.97,-.79,-1.81)],
     'ring':[(7.94,1.14,.06),(11.48,1.39,-.28),(13.82,1.54,-1.23),(15.94,1.61,-2.22)],
     'little':[(7.34,2.86,-.13),(10.19,3.49,-.71),(12.05,3.75,-1.55),(13.77,3.94,-2.74)],
     'thumb':[(2.37,-2.03,-.72),(5.22,-4.09,-1.23),(7.48,-5.13,-1.95),(9.89,-5.59,-2.53)]}
def fbone(n,i,s):return on(n+'.%02d'%(i+1),s)
def fingerp(n,j,s):return hb(s,*fingers[n][j])
for s in (1,-1):
    sh,el,wr=shoulder(s),elbow(s),wrist(s)
    ua=on('upperarm',s);fa=on('forearm',s);hand=on('hand',s)
    def cuffweight(p):
        # Keep the cloth on the upper arm through the deepest part of the rolled cuff.
        z=p.z
        elboww=smooth(z,107.15,97.45)
        q=blend(ua,fa,.75*elboww)
        cap=smooth(z,123.25,134.63)*(.17+.83*smooth(p.y*s,15.22,9.75))
        return blend(q,'chest',cap)
    def shirttone(p,a):
        x,y,z=p
        f=.997-.021*cos(5*a+z*.26)-.093*bell(z,113.51+.84*sin(3*a),1.21)-.06*bell(z,108.41,.96)
        return shade(tonu('e4c9b0','fae8ce',.604+.322*cos(a)),f)
    def sculpt(p,a):
        x,y,z=p
        k=powr(sin(5*a+.07*z),.82)*(.42*bell(z,119,7.8)+.103)+.14*bell(z,121,6)*cos(7*a-.14*z)
        k+=.88*bell(z,115.47+1.61*sin(a-.29*s),1.59)-.61*bell(z,113.63+.91*sin(a+.34),1.05)
        k+=.56*bell(z,111.25+2.19*sin(a+.44*s),1.35)+.26*bell(z,118.65+.6*sin(a),2.31)
        return p+V((k*cos(a),.9*k*sin(a),.49*sin(3*a)*bell(z,113,6)))
    # Sweep the true opening into a relaxed shirt cap. It doesn't overlap a
    # separate solid torso. Follow the direction of the cloth around the arm.
    part('cap'+tag(s))
    meridians=[]
    for m,index in enumerate(edgepos[s]):
        a=pi*(m/segmentcount-.5)
        sn,co=sin(a),cos(a)
        p0=V(P[index])
        p1=p0+V((.165*co,s*(.88+.61*sn),-.32+.21*sn))
        verts=[p0,p1]
        for x,rx,y,ry,z,rz in [
            (-.37,5.21,14.09,2.06,125.67,6.99),
            (-.34,5.14,15.12,3.23,123.88,5.79),
            (-.35,4.89,15.94,3.87,121.69,4.35),
            (-.4,4.76,16.53,4.22,119.45,2.82),
            (-.29,4.87,17.18,4.57,116.46,1.32),
            (-.18,4.91,17.84,4.62,113.41,.21),
            (.23,4.43,17.54,4.45,112.90,.48),
            (.19,4.29,17.61,4.18,112.77,.74)]:
            verts.append(V((x+rx*co,(y+ry*sn)*s,z+rz*sn)))
        meridian=[index]
        for j,row in enumerate(along(verts,5)[1:],1):
            pos=V(row)
            t=j/5
            offset=smooth(t,.0,3.7)
            pos=pos.lerp(sculpt(pos,a*s),offset)
            pos+=V((co,s*sn,0))*bell(t,5.27,2.61)*(.10+.144*cos(a*4.-.26*t))
            k=smooth(t,.0,4.65-.43*sn)**.71
            wt=blend(W[index],ua,k)
            tone=shade(shirttone(pos,a*s),.886+.114*smooth(t,0.,1.54))
            meridian.append(pt(pos,wt,tone,(m/(2*segmentcount),j/50.)))
        meridians.append(meridian)
    rows2=list(zip(*meridians))
    sheet(rows2,'Cotton',True,False,inv=s>0)
    part('cuff'+tag(s))

    # Roll cut into the same sleeve. The openings at both ends are literal
    # edge loops instead of disks hitting the forearm as the elbow bends.
    armDown=(el-sh).normalized()
    ax=(X-armDown*X.dot(armDown)).normalized()
    ay=ax.cross(armDown)*s
    n0=2*segmentcount
    def roundarm(j):
        return pi*(j/segmentcount-.5)
    def radial(a):return ax*cos(a)+ay*sin(a)
    lowerrows=[rows2[-1]]
    folds=[
        (-10.84,4.33,.90),(-10.66,4.47,.796),(-10.93,4.79,.853),(-11.39,5.18,.913),
        (-11.52,5.47,1.01),(-11.32,5.65,1.01),(-10.67,5.57,.96),(-10.12,5.37,.95),
        (-9.47,5.07,.871),(-9.16,4.91,.843),(-8.9,5.03,.909),
        (-8.64,5.26,1.01),(-8.19,5.29,1.03),(-7.1,5.151,.98),
        (-6.46,5.10,.979),(-6.11,4.85,.932),(-5.86,4.38,.87),(-5.86,3.94,.81),
        (-6.02,3.58,.768),(-6.05,3.228,.743)]
    rimpts=[]
    for l,(v,r0,shade0) in enumerate(folds):
        ring=[]
        t=l/(len(folds)-1)
        for j in range(n0):
            a=roundarm(j)
            edge=smooth(t,.76,1.)
            k=1.-edge*.66
            h=v+k*(.57*cos(2*a+.38*s+.58*t)-.25*cos(4*a+.24)+.24*sin(a)+.34*sin(3.*a-3*t))
            h-=1.92*smooth(t,.42,1.)
            radius=r0+k*(.171*cos(3*a+.61*s)+.108*sin(5*a-.33*s)+.083*sin(a*2.+t*2))
            pos=el+h*armDown+radial(a)*radius
            if l==len(folds)-1:rimpts.append(pos)
            clr=shade(tonu('fbe5ce','f4d8b5',.44-.268*cos(a)),shade0-.036*cos(a*4)*sin(pi*t))
            ring.append(pt(pos,ua,clr,(j/n0,t)))
        lowerrows.append(ring)
    sheet(lowerrows,'Cotton',True,False,inv=s>0)
    part('arm'+tag(s))

    armdef=[(-31.35,3.19,3.24,0.),(-29.46,3.184,3.22,.0),(-25.4,3.11,3.26,0.),(-22,3.387,3.58,.18),(-19.,3.34,3.48,.23),
           (-13.81,2.94,2.98,.12),(-8.23,2.49,2.64,.07),(-3.26,1.77,2.12,.02),
           (-1.48,1.56,1.96,.004),(0.,1.47,2.02,.0),(1.,1.39,2.18,.0),(2.97,1.44,2.87,-.03),
           (4.6,1.46,3.37,-.123),(6.65,1.21,3.65,-.059),(7.56,1.16,3.62,.05),(8.05,1.11,3.45,.08),
           (8.73,.85,3.11,.03),(9.2,.36,2.40,-.10)]
    armdef=steps(armdef,3)
    part('palm'+tag(s))
    # Align to the underside of the cuff. The skin starts at its fold, sharing
    # the same locations and skinning, without a lid spanning the opening.
    wristFrame=handspace(s)
    def armtone(t,a):
        c=tonu('ecaa7d','cf7855',.15+.36*bell(t,.125,.139)+.062*sin(2*a))
        c=tonu(c,'b96543',.48*bell(t,.0,.042))
        return tonu(c,'f6b78d',.53*bell(t,.83,.21))
    armrows=[[pt(p0,ua,armtone(.0,roundarm(j)),(j/n0,.0)) for j,p0 in enumerate(rimpts)]]
    for l,(x,dep,width,z) in enumerate(armdef):
        row=[]
        t=(l+1)/float(len(armdef))
        for j in range(n0):
            a=roundarm(j)
            p=hb(s,x,width*sin(a),z+dep*cos(a))
            center=hb(s,x,0,z)
            loc=x+(wr-el).length
            alpha=smooth(loc,-3.8,3.0)
            fromcap=el+armDown*loc+radial(a)*(.5*width+.5*dep)
            p=fromcap.lerp(p,alpha)
            wt=weights([(-4.5,ua),(-2.63,{ua:.95,fa:.05}),(.035,{ua:.55,fa:.45}),(2.89,{ua:.094,fa:.906}),(5.83,fa),
                        (14.,fa),(21.93,{fa:.91,hand:.09}),(25.12,{fa:.51,hand:.49}),(28.92,hand)],loc)
            row.append(pt(p,wt,armtone(t,a),(j/n0,t)))
        armrows.append(row)
    sheet(armrows,'Skin',True,False,inv=s>0)
    face(armrows[-1][::-1] if s>0 else armrows[-1],'Skin')


    for digit,keys in fingers.items():
        part(digit+tag(s))
        r={'index':.966,'middle':1.,'ring':.95,'little':.82,'thumb':1.21}[digit]
        pp=[fingerp(digit,j,s) for j in range(4)]
        samples=[(-.425,.72),(-.14,.91),(0.,1.01),(.24,.928),(.75,.81),(.93,.84),(1.,.85),(1.19,.796),
           (1.68,.721),(2.,.745),(2.13,.71),(2.55,.653),(2.74,.63),(2.895,.53),(2.966,.32),(3.,.103)]
        if digit=='thumb':
            samples[0:3]=[(-.31,.25),(-.17,.935),(0.,1.170)]
        def point(t):
            i=int(limit(floor(t),0,2));return pp[i].lerp(pp[i+1],t-i)
        def digitwt(p,u,a):
            t=samples[int(round(u*(len(samples)-1)))][0]
            b0,b1,b2=[fbone(digit,i,s) for i in range(3)]
            return weights([(-.41,hand),(.19,b0),(.71,b0),(1.27,b1),(1.64,b1),(2.32,b2)],t)
        tube([point(t) for t,k in samples],[(r*.911*k,r*.945*k) for t,k in samples],
             digitwt,lambda p,t,a:tonu('edac7f','cd6f55',.23+.19*sin(a)+.12*bell(t,.43,.12)+.16*bell(t,.83,.26)),
             'Skin',14,handspace(s).col[1])
        tip=(pp[3]-pp[2]).normalized();normal=handspace(s).col[2]
        if digit=='thumb':normal=(normal*.38-s*handspace(s).col[1]).normalized()
        tangent=normal.cross(tip).normalized()
        center=point(2.57)+tip.cross(tangent)*(.541*r)
        spin=Matrix((tip,tangent,tip.cross(tangent))).transposed()
        ball(center,(.67*r,.415*r,.119*r),fbone(digit,2,s),'f2bb9c','Skin',12,7,spin,.62)
        # Tendon planes become visible with the wrist extended
        if digit!='thumb':
            y=keys[0][1]
            cord([hb(s,2.73,y*.45,1.24),hb(s,4.51,y*.65,1.33-abs(y)*.07),
                  hb(s,6.91,y*.89,1.27-abs(y)*.12),hb(s,7.85,y,1.08-abs(y)*.08)],
                  lambda u:.007+.035*sin(pi*u),hand,'e7a579','Skin',6)

