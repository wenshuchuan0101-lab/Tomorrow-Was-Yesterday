# Asymmetrical soft triangular jaw. A single continuous surface from the underchin up
# to the crown survives on the inner version, including the former eye regions.
part('head')
headshape=[
 (142.28,.30,6.4,5.65),(142.47,1.41,7.73,3.57),(142.86,2.39,8.52,.52),
 (143.65,3.91,8.93,-2.08),(144.78,5.36,9.17,-4.16),(146.,6.35,9.32,-5.20),
 (148.51,7.27,9.55,-7.16),(150.4,7.69,9.74,-8.15),(152.21,7.93,9.68,-8.72),
 (154.4,8.04,9.59,-9.13),(156.5,8.18,9.48,-9.14),
 (158.9,8.23,9.07,-8.72),(161.45,7.78,7.51,-7.84),
 (163.1,6.65,5.72,-6.65),(164.62,4.15,3.09,-4.32),(165.3,.26,-.2,-.84)]
@lru_cache(None)
def profile(z):return curve(headshape,z)
def headpt(y,z):
    width,fore,rear=profile(z)
    v=limit(y/width,-1,1);a=abs(y)
    c=(fore+rear)*.5;r=(fore-rear)*.5
    fac=sqrt(max(0,1-v*v))
    f=c+r*fac**.731
    if not blind:f-=.298*bell(a,3.81,2.34)*bell(z,153.12,1.56)
    f+=.46*bell(a,4.67,2.16)*bell(z,150.63,1.62)
    f+=.14*bell(a,3.77,2.11)*bell(z,156.05,1.15)
    f+=.37*bell(y,0,2.47)*bell(z,146.65,1.58)
    f+=.25*bell(y,0,1.77)*bell(z,143.75,1.05)
    # nasal dorsum, alar wings and a short, upturned nose
    f+=.94*bell(y,0,1.13)*bell(z,151.32,3.15)+1.432*bell(y,0,1.104)*bell(z,149.335,1.091)
    f+=.805*bell(a,1.116,.733)*bell(z,148.786,.742)+.58*bell(y,0,.51)*bell(z,148.30,.57)
    f-=.155*bell(a,.955,.34)*bell(z,148.46,.28)
    f-=.104*bell(a,2.93,.505)*bell(z,146.51+.16*y/3.,.37)
    f-=.107*bell(y,0,.39)*bell(z,147.49,.62)
    f+=.082*bell(a,3.59,1.13)*bell(z,147.43,1.01)
    return f
def facepoint(y,z,extra=.05):return (headpt(y,z)+extra,y,z)
def faceweight(p):
    x,y,z=p
    jaw=.89*smooth(z,148.5,143.8)*smooth(x,-2.,5.)
    corner=.66*bell(abs(y),2.55,1.04)*bell(z,146.56,1.51)*smooth(x,5,8)
    return blend(blend('head','jaw',jaw),on('corner',y),corner)
def cheeks(y,z,fac):
    a=abs(y)
    c=tonu('efaf88','ffd5a5',.60*bell(y,0,6.21)*bell(z,153.5,9.24))
    c=tonu(c,'c97760',.48*(1.-fac))
    c=tonu(c,'cb745e',.4*smooth(z,145,142))
    c=tonu(c,'e97957',.608*bell(a,4.47,3.52)*bell(z,150.65,1.98)*fac**.61)
    c=tonu(c,'fd9973',.27*bell(a,4.14,3.23)*bell(z,150.53,.97))
    c=tonu(c,'e27654',.563*bell(y,0,1.84)*bell(z,149.40,1.31))
    c=tonu(c,'bd6950',.495*bell(y,0,1.81)*bell(z,148.38,.466))
    c=tonu(c,'ffe0ba',.595*bell(y,-.069,.356)*bell(z,149.505,.326))
    c=tonu(c,'bb7252',.38*bell(a,4.11,2.65)*bell(z,154.06,1.15))
    c=tonu(c,'d7775a',.256*bell(a,3.98,2.49)*bell(z,151.91,.624))
    c=tonu(c,'c7745b',.35*bell(y,0,1.57)*bell(z,145.07,.4))
    c=tonu(c,'e18d68',.36*bell(a,1.19,.69)*bell(z,148.84,.66))
    c=tonu(c,'fab98c',.51*bell(a,1.61,.49)*bell(z,149.04,.39))
    c=tonu(c,'ffcd98',.27*bell(y,-1.16,4.58)*bell(z,143.98,.68))
    c=tonu(c,'bf6c4f',.41*bell(a,2.84,.56)*bell(z,146.54+.12*y/3.,.43))
    # Occlusion along the diagonal parting and diffuse chin bounce.
    return tonu(c,'bf7353',.36*bell(z,160.394+.856*y,1.55)*smooth(y,2.1,-2.6))
def facegrid(u,v):
    z=142.28+23.02*v
    width,fore,rear=profile(z)
    # extra density along the bridge of the nose and the lip contour
    tt=((u+.5)%1-.5)*2
    a=copysign((abs(tt)*.49+abs(tt)**2*.51)*pi,tt)
    y=width*sin(a);front=cos(a)
    x=headpt(y,z) if front>0 else (fore+rear)*.5+.5*(fore-rear)*front
    p=(x,y,z)
    return p,faceweight(p),cheeks(y,z,max(front,0)) if front>0 else 'c57955'
surf(facegrid,178,131,'Skin',True,caps=True)
for s in (-1,1):
    # Helix, concha, antihelix, tragus. The ear sits within the silhouette of the bob.
    ec=V((1.61,s*8.849,151.68))
    rot=Matrix.Rotation(s*.36,3,'Z') @ Matrix.Rotation(-s*.31,3,'X')
    ball(ec,(1.38,1.926,3.302),'head','eda47b','Skin',26,18,rot)
    ball(ec+V((.965,.103*s,.016)),(.371,1.24,2.294),'head','c46e53','Skin',20,16,rot)
    cord([(2.62,s*8.35,150.18),(2.72,s*8.79,151.36),(2.75,s*8.71,152.53),
          (2.46,s*9.23,153.22),(2.31,s*9.86,152.74),(2.22,s*9.84,151.65)],
          lambda t:.058+.21*sin(pi*t)**.5,'head','eb996a','Skin',9)
    ball((2.78,8.15*s,151.02),(.39,.45,.71),'head','e39665','Skin')
    # Nostrils painted around the turn of the alar wings
    ps=[facepoint(s*y,z,.039) for y,z in along([(.536,148.27),(.812,148.455),(1.144,148.486),(1.41,148.378)],4)]
    tube(ps,[.012+.074*sin(pi*i/(len(ps)-1)) for i in range(len(ps))],'head','8b493d','Ink',7)
    if not blind:
        for y,z,r in [(4.97,150.26,.052),(5.42,150.6,.043),(5.81,150.15,.031),(4.29,150.48,.034)]:
            ball(facepoint(y*s,z,.021),(.038,r,r),'head','dc896a','Skin',7,5)
# Seam and vermilion share deforming corners. The upper lip is not a fixed arc.
part('lips')
def mouthline(y):
    t=abs(y)/2.95
    return 146.358+.139*y/2.95+.024*t*t+.10*max(0,y/2.95)**3-.055*bell(y,-.41,.73)
def lips(u,v,zone):
    y=5.77*(u-.5);t=abs(2*u-1);s=1 if y>0 else -1
    width=max(.0,1.-t*t)
    seam=mouthline(y)
    if zone=='top':
        z=seam+v*width**.89*(.406+.132*bell(abs(y),.73,.55)-.084*bell(y,0,.4))
        off=.131+.127*sin(v*pi)
        c=tonu('b05b41','e28a64',v**.72)
        w=blend('head','lip.top',.77)
    elif zone=='bottom':
        z=seam-.088*width**.7-(1-v)*(.593-.124*t)*width**.84
        c=tonu('f6a67e','de805b',v**1.33)
        off=.163+.166*sin(v*pi);w=blend('jaw','lip.low',.68)
    else:
        z=seam+width**.81*(v*.54-.377)
        off=.089;c='8a4232';w=blend('jaw','lip.top',v)
    p=facepoint(y,z,off*(1-.54*t))
    return p,blend(w,on('corner',s),smooth(t,.19,.982)),c
for zone in ('back','top','bottom'):
    surf(lambda x,y:lips(x,y,zone),44,7,'Skin' if zone!='back' else 'Ink')
for s in [-1,1]:
    trip=[facepoint(s*y,mouthline(s*y)+e,.064) for y,e in [(2.67,-.008),(2.842,.006),(3.006,.116)]]
    cord(trip,lambda t:.013+(.036+.011*s)*sin(pi*t),on('corner',s),'aa5e49','Skin')

def almond(a,zdir):
    v=limit(a)
    # Rested almond. The upper rim grazes the iris, the lower rim cradles it.
    arch=(4*v*(1-v))**.778
    middle=152.444+v*1.234+.047*sin(pi*v)
    return middle+arch*((1.361-.821*v) if zdir>0 else (-.749-.343*v))
def ocular(y,z,offset=0):
    t=limit((abs(y)-2.05)/4.21)
    f=bell(abs(y),3.94,2.06)*bell(z,153.17,1.79)
    return facepoint(y,z,.086+.448*f+offset)
if not blind:
    part('eyes')
    for s in (-1,1):
        eye=on('gaze',s);lid=on('blink',s);brow=on('brow',s)
        def eyebase(u,v):
            y=s*(2.05+u*4.21)
            z=mix(almond(u,-1),almond(u,1),v)
            return ocular(y,z),'head',tonu('ffedd5','dca384',.35*v**3+.31*(2*u-1)**4)
        surf(eyebase,28,12,'Porcelain',inv=s<0)
        # The iris disk sits on its own gaze pivot and remains under the top lash.
        def iris(u,v):
            r=.012+.997*v
            y=s*(3.846+r*cos(tau*u));z=153.26+r*sin(tau*u)
            h=tonu('a56941','623926',limit(.575+(z-153.24)*.515))
            h=tonu(h,'42281f',smooth(v,.8,.972))
            h=tonu('30201a',h,smooth(v,.466,.55))
            return ocular(y,z,.105+.053*(1-v)),eye,h
        surf(iris,28,14,'Porcelain',True,inv=s>0)
        for r,dy,dz,h in [(.122,.242,.366,'fff1d2'),(.047,-.326,-.448,'f5b784')]:
            ball(ocular(s*3.846+dy,153.26+dz,.198),(.052,r,r),eye,h,'Glint',10,6)
        # An upper eyelid with its own warm edge, weighted to a translating controller.
        # The specular highlights and the iris live underneath it, not on the lid.
        def foldpos(u):
            t=limit(u)
            y=2.05+4.21*t
            high=almond(t,1)
            low=almond(t,-1)
            mid=mix(high,low,.51)
            front=max(ocular(s*y,mix(low,high,f*.2),.044)[0] for f in range(6))
            cap=front+.316*bell(y,3.904,1.35)+.074
            travel=(high-low+.076*(sin(pi*t)**.36))/2.22
            return s*y,high,low,cap,limit(travel)
        def shade_lid(u,v):
            y,hi,lo,x,h=foldpos(u)
            w=sin(pi*u)**.47
            z=hi+.024+v*(1.21*w+.046)
            xx=mix(x,headpt(y,z)-.027,smooth(v,.77,1.))+.029*sin(pi*v)
            return (xx,y,z),blend('head',lid,h*(1.-smooth(v,.42,1.))),tonu('d1886a','f3b88b',.91*v+.029*w)
        surf(shade_lid,36,11,'Skin',inv=s<0)
        # Eyeliner has a taper at both ends and flicks above the corner.
        def lash(u,v):
            t=min(1.,u*1.17)
            y=2.05+4.21*u*1.17
            z=almond(t,1)+max(0,u*1.17-1)*2.86
            w=(.128+.239*t)*sin(pi*u)**.62+.024
            _,_,_,x,h=foldpos(t)
            x=mix(x+.062,headpt(y,z)+.077,smooth(1.17*u,1.,1.17))
            return (x,s*y,z+w*(v-.42)),blend('head',lid,h),'422721'
        surf(lash,40,3,'Ink',inv=s<0)
        def lower(u,v):
            t=.11+.89*u
            return ocular(s*(2.05+t*4.21),almond(t,-1)+.126*(v-.68)*sin(pi*u)**.59,.038),'head',tonu('ac664a','4f2a20',t*t)
        surf(lower,26,2,'Ink',inv=s<0)
        def crease(u,v):
            t=.08+.86*u
            return facepoint(s*(2.05+t*4.21),almond(t,1)+.49+.096*v*sin(pi*u),.066),'head','d48866'
        surf(crease,20,2,'Skin',inv=s<0)
        # Feathered dark brows
        def arch(u,v):
            y=1.43+5.38*u
            z=155.679+.422*sin(pi*u*.842)-.172*u+.084*s+.17*bell(u,.745,.192)
            thick=(.847+.225*sin(u*pi))*smooth(u,-.012,.13)**.47*(1-.996*smooth(u,.54,1))
            return facepoint(s*y,z+v*thick,.110),brow,tonu('704634','51352a',v)
        surf(arch,27,4,'Tresses',inv=s<0)
        for j in range(3):
            a=1.39+j*.173
            cord([facepoint(s*a,155.716+.084*s,.14),facepoint(s*(a+.18),156.078+.084*s,.14),facepoint(s*(a+.44),156.645+.084*s,.14)],lambda u:.016+.052*sin(pi*u),brow,'805640','Tresses',5)
# Hair cap and flared nape under the sculpted curls.
part("bob")
def cap(u,v):
    a=(u-.5)*tau
    edge=.854+.79*(1-cos(a))+.16*abs(sin(a))+.19*bell(a,-.9,.35)+.41*bell(a,1.04,.42)
    theta=mix(.006,edge,v)
    outer=1.-.152*smooth(v,.915,1)
    y=9.68*outer*sin(theta)*sin(a)
    x=-.58+10.98*outer*cos(a)*sin(theta)
    z=155+11.8*cos(theta)
    return (x,y,z),'head',tonu('281815','4a2f27',.2+.66*abs(sin(a*3.5+theta*.35))+.053*sin(63*a))
surf(cap,82,27,'Tresses',True,inv=True,caps=True)
# Broad locks with thin colour streaks, built as closed, tapered, swept surfaces.
def lock(points,widths,depths,base='432b25',sun='684438',swing=None,ref=(1,0,0),twist=0,stripe=.5):
    p=along([(*p,w,h) for p,w,h in zip(points,widths,depths)],5)
    pts=[V(q[:3]) for q in p];size=[(q[4],q[3]) for q in p]
    def pigment(p,v,a):
        side=sin(a)
        strip=.40*bell(side,.39,.085)+.16*bell(side,.10,.32)+.19*bell(side,-.69,.057)
        tint=.15+.31*cos(a)+.12*sin(v*11+side)+.17*bell(v,.44,.17)
        return shade(tonu(base,sun,tint+strip*stripe),(.93+.24*sin(v*pi)**.6)*(.991+.009*cos(side*28)))
    def bind(p,v,a):return blend('head',swing,smooth(v,.32,.98)) if swing else 'head'
    tube(pts,size,bind,pigment,'Tresses',28,V(ref),twist)
    for ii,n in enumerate((-.58,-.436,.32,.813)):
        last=V(ref);ss=[];rr=[]
        for j,c in enumerate(pts):
            t=(pts[min(len(pts)-1,j+1)]-pts[max(0,j-1)]).normalized()
            hh=last-t*t.dot(last)
            if hh.length<.01:hh=(Y if abs(t.y)<.9 else X).cross(t)
            hh.normalize();last=hh.copy()
            vv=j/(len(pts)-1)
            hh=Quaternion(t,twist*vv)@hh
            q=t.cross(hh);rx,ry=size[j];k=n+.06*sin(vv*4+ii)
            if .10<vv<.89:
                ss.append(c+hh*rx*sqrt(1-k*k)+q*ry*k)
                rr.append(.013+.020*max(0,sin(pi*(vv-.1)/.79)))
        if len(ss)>2:tube(ss,rr,bind,tonu(base,sun,(.54,.636,.534,.608)[ii]),'Tresses',5)
run('styling')
