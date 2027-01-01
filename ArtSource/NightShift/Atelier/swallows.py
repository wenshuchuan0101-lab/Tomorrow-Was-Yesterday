"""Two siblings, formed from the folds of the return ticket. 1 unit = 1 cm.
Blender -b --factory-startup -P swallows.py. Wing and tail coloration is authored
in sRGB vertex colors, independent of the lighting and of the office portraits."""
from pathlib import Path
a=Path(__file__).resolve().parent/'atelier.py'
exec(compile(a.read_text(encoding='utf8'),str(a),'exec'),globals())
dest=here.parent/'Flight'
run('binding');run('deliver')
def side(label,s):return label+('_L' if s>0 else '_R')
def build(sis):
    reset()
    if sis:
        crown,back,cover,body,light,ink,edge,peach,ribbon=('f3ab59','d75d4f','e78754','ffe599','fff7da','ad4550','ffc963','ff9c70','ed4743')
    else:
        crown,back,cover,body,light,ink,edge,peach,ribbon=('62cbc5','326ca6','46a5c2','c5eff0','fff5d8','2c407e','8de9d1','f8997b','fb8e49')
    # An unbroken line from belly to tail, with a gently swept bib.
    def base(u,v):
        a=tau*u
        x=mix(-33.,22.,v)
        y,h,r=curve([(-33,.35,.05,.14),(-29,4.1,-.55,1.85),(-18,6.35,-.8,4.1),(-8,10.6,-.47,8.2),(2,12.5,-.3,11.93),(10,11.76,.3,12.34),(18,7.85,1,8.2),(22,.68,1.6,.88)],x)
        p=V((x,y*cos(a),h+r*sin(a)))
        mask=(sin(a)+.26-.39*smooth(x,3,20))
        tint=tonu(body,light,.24+.76*smooth(x,-16,15))
        tint=tonu(tint,cover,smooth(mask,-.29,-.18))
        tint=tonu(tint,back,smooth(mask,-.12,.35))
        tint=tonu(tint,crown,smooth(mask,.35,1)*.72)
        tint=tonu(tint,ink,.83*smooth(x,-3,-32))
        return p,blend('breast','rudder',smooth(x,-12,-25)),tint
    surf(base,48,34,'Textile',True,caps=True)
    # Round mask, cream cheeks and an apricot throat.
    c=V((16.8,0,6.28))
    def cap(p):
        a=atan2(p.y,p.x-c.x)
        height=p.z-6-2.37*cos(a)-1.93*cos(a)**2
        line=tonu(light,peach,smooth(p.x,18,28)*.55)
        line=tonu(line,back,smooth(height,-.8,0.))
        line=tonu(line,crown,smooth(height,1.,4.))
        return tonu(line,edge,smooth(height,6.,10.)*.56)
    ball(c,(12.,11.96,12.1),'head',cap,'Textile',56,38)
    def beak(v,u):
        x=mix(26.,37.,u)
        mid,rad,h=curve([(26,6.,4.6,2.4),(29,5.82,4.13,1.95),(35,5.76,1.66,1.21),(37,5.64,.13,.17)],x)
        a=v*tau
        p=V((x,rad*cos(a),mid+h*sin(a)))
        return p,'head',tonu('b3412b','ffb028',smooth(sin(a),-.2,.13))
    surf(beak,24,9,'Brass',True,caps=True)
    tube([(25,0,4.3),(28,0,4.4),(33,0,4.7),(35.7,0,5.0)],[(4,.21),(3.5,1.27),(1.68,.79),(.14,.14)],'jaw','cf572b','Brass',n=16,axis=Y)
    for s in (-1,1):
        # Inset lid, two eye glints and an expressive brow line.
        eye=side('eye',s)
        aim=RZ(49*s).to_3x3()
        q=V((24.27,s*8.71,8.15))
        def o(ax,y=0,h=0):return q+aim@V((ax,s*y,h))
        ball(o(-.49),(.91,4.76,4.63),'head',light,'Cotton',30,22,aim)
        ball(o(.24),(1.19,3.47,3.91),eye,'392c44' if sis else '172843','Ink',32,22,aim)
        ball(o(1.22,-.62,.94),(.44,.86,.9),eye,'fffbe9','Glint',16,10,aim)
        ball(o(1.16,.86,-1.54),(.27,.4,.4),eye,edge,'Glint',12,8,aim)
        cord([o(-1.51,-1.5,4.7),o(-1.3,.43,5.0),o(-1.46,2.69,4.23)],lambda x:.1+.27*sin(x*pi),'head',ink,'Ink',9,4,Z)
        ball((23.4,9.37*s,4.36),(1.21,2.53,1.36),'head',peach,'Textile',22,14,aim)
        cord([(25.12,3*s,12.35),(22.33,6.05*s,14),(19.,7.25*s,15.54)],lambda x:.17+.54*sin(x*pi),'head',light,'Textile',11,4,Z)
        for j in range(2):
            a=along([(17,1.8*s,16.42),(13,2.1*s,18.56),(9,3.0*s,18.57+2.6*j),(5-j*3,4.8*s,16.62+4.6*j)],5)
            tube(a,[(.18+1.97*sin(pi*t/(len(a)-1)),.14+1.17*sin(pi*t/(len(a)-1))) for t in range(len(a))],'crest',crown if j else edge,'Textile',14,Y)
        # Tusks of light in the plumage, repeated on wings and the forked tail.
        def wt(y):
            block=blend(side('arm',s),side('elbow',s),smooth(y,17,32))
            block=blend(block,side('hand',s),smooth(y,34,50))
            return blend('breast',block,smooth(y,5,12))
        def sail(u,v):
            y=mix(6.,63.,v); a=u*tau
            x,h,r,w=curve([(6,-.55,1.24,13.3,6.89),(13,0,2.13,15.37,5.83),(25,2.67,3.68,14.76,4.13),(39,4.05,5.25,13.9,2.95),(49,2.02,5.82,11.9,2.06),(57,-3.77,5.62,7.8,1.6),(63,-10.,4.64,.75,.72)],y)
            p=V((x+r*cos(a),s*y,h+w*sin(a)-.01*r*cos(a)**2))
            color=tonu(cover,edge, .62+.36*cos(a))
            color=tonu(color,light,smooth(cos(a),.52,.59)*.7)
            color=tonu(color,body,smooth(sin(a),-.05,-.25)*.85)
            color=tonu(color,back, .91*smooth(cos(a),-.08,-.16))
            color=tonu(color,ink, .76*smooth(y,48,63))
            return p, wt(y),color
        surf(sail,30,28,'Textile',True,inv=s==1,caps=True)
        # Each primary is its own cambered waterdrop. Inner flight feathers
        # are broader and shorter. The last pair give the wing a scythe outline.
        for j in range(13):
            f=j/12
            v0=8+f*37
            start=V((1.36+4*sin(pi*f)+5*f,s*v0,2.2+3*f))
            last=V((-25+10*f+2*sin(8*f)-8*f**6,s*(11+f*43+f**2*25),.9+3.56*f-1.1*sin(pi*f)))
            mid=start.lerp(last,.52)+V((6*f*f,1.3*s,1.85))
            def feather(u,v):
                t=v; a=tau*u
                center=start*(1-t)**2+2*t*(1-t)*mid+t*t*last
                span=(last-start).normalized()
                cross=span.cross(Z)
                w=.15+(4.61-.98*f)*sin(pi*v)**.63
                p=center+cross*(cos(a)*w)+Z*(.18+(1-v)*1.35)*sin(a)
                p.z+=.42*cos(a)*s-.18*j/12
                shade=tonu(cover,back,smooth(v,.23,.76))
                shade=tonu(shade,ink,.84*smooth(v,.57,.95))
                shade=tonu(shade,light,(.63+.37*f)*smooth(v,.44,.48)*smooth(v,.68,.65))
                shade=tonu(shade,edge,.84*smooth(v,.88,.91))
                shade=tonu(shade,ink,.42*smooth(cos(a)*s,-.4,-.99))
                bone=blend(wt(abs(p.y)),side('tip',s),smooth(abs(p.y),48,65))
                return p,bone,shade
            # positive azimuth from cross to up travels opposite to the shaft
            surf(feather,12,19,'Textile',True,inv=True,caps=True)
        for j in range(5):
            f=j/4
            a=along([(-16,s*(1+f*3),-.25),(-24,s*(2+f*4),.4),(-36-f*9,s*(3+f*8.),.84+f),(-38-21*f**1.5,s*(3+f*15.),3.21+f**2*2.23)],7)
            def shades(p,t,q):
                layer=tonu(back,ink,smooth(t,.11,.74))
                layer=tonu(layer,body,smooth(t,.42,.455)*smooth(t,.575,.55))
                return tonu(layer,edge,smooth(t,.79,.83))
            tube(a,[(.18+3.32*sin(pi*t/(len(a)-1))**.76,.17+(1-t/(len(a)-1))*.91) for t in range(len(a))],lambda p,u,t:blend('rudder',side('fork',s),smooth(u,.05,.53)),shades,'Textile',14,Y)
    return objmesh('SK_Apricot' if sis else 'SK_Lagoon')

chestnut=build(True)
lagoon=build(False)
rig=mkarm("TwoSwallows")
bn('root',(0,0,0),(0,0,7))
bn('breast',(0,0,0),(11,0,4),'root')
bn('head',(11,0,4),(28,0,6),'breast')
bn('jaw',(25.,0,5.34),(35,0,5.32),'head')
bn('crest',(17.,0,16.5),(7.,0,18.55),'head')
bn('rudder',(-15,0,0),(-32,0,0),'breast')
for s in (-1,1):
    bn(side('eye',s),(24.27,s*8.71,8.15),(26.,s*8.71,8.15),'head')
    bn(side('fork',s),(-23.,3*s,.14),(-51.,13*s,2.),'rudder')
    bn(side('arm',s),(0,7.6*s,2.16),(2.,25*s,3.62),'breast')
    bn(side('elbow',s),(2.,25*s,3.62),(4.,42*s,5.54),side('arm',s))
    bn(side('hand',s),(4.,42*s,5.54),(-4.,55*s,4.1),side('elbow',s))
    bn(side('tip',s),(-4.,55*s,4.1),(-24.,78*s,2.1),side('hand',s))
finishrig([chestnut,lagoon])
def horizon(i,sis):
    t=i/30
    d={'root':I4}
    def pose(n,local):
        d[n]=d[parent[n]]@pivot(bind[n],local)
    def window(a,b,c,e):return smooth(t,a,b)*smooth(t,e,c)
    # Catch the lift, coast side by side and look, then turn for the sea.
    offset=0.63 if sis else 0.
    coast=window(4.3+offset,6.3+offset,9.4,11.4+offset)+window(16.2+offset,17.52+offset,21.71+offset,24.3+offset)+window(26,27.8,42,43)
    meet=window(.51+offset,1.46+offset,2.2+offset,2.9+offset)+window(5.6+offset,6.8+offset,8.4,9.8)+window(15.5,17.8,20.7,22.7)
    pitch=(10.94 if sis else 12.09)*t+.5*sin(t*1.6)+(1.6 if sis else 0)
    gain=1.-.962*coast
    def beat(lead):
        a=pitch-lead
        return gain*sin(a+.116*sin(2*a))
    # Slight counter-rotation of torso against wrist, head stabilized.
    d['breast']=T(V((0,0,-1.68*beat(.58))))@axes(1.36*sin(t*2.),2.31*beat(.4),1.91*sin(t*1.97+offset))
    pose('head',axes((32*meet+3.36*sin(2*t+offset))*(1 if sis else -1),-2.85*beat(.4)+4.7*sin(t*2)*meet,5.4*sin(t*2.12)*meet))
    pose('crest',RY(7.8*beat(1.36)+4*sin(t*2.52)))
    open_beak=sum(window(x,x+.08,x+.145,x+.29) for x in ([1.76,2.16,6.65,11.85,20.22] if sis else [2.47,7.13,7.47,12.43,12.73,19.14]))
    pose('jaw',RY(14.5*open_beak))
    pose('rudder',axes(4.9*sin(t*1.12),4.3*beat(1.79)+3.3*coast,-3.24*sin(t*1.26)))
    shut=sum(window(x,x+.1,x+.136,x+.23) for x in [1.13+offset,4.83-offset,7.75+offset,10.41,13.82+offset,18.06+offset,22.9+offset])
    for s in (-1,1):
        def on(n,q):pose(side(n,s),q)
        on('eye',Matrix.Diagonal((1.,1.,1.-.965*shut,1.)))
        on('fork',RZ(-s*(2.4*beat(2.)+5.4*coast-4.1*meet)))
        tilt=4.6*sin(t*1.71+offset)+6*coast*sin(t*1.22+offset)
        on('arm',axes(s*(1.25-4.5*beat(1.6)),1.54*beat(.41),tilt+s*(4+31*beat(0)+2.86*coast)))
        on('elbow',axes(s*(6.15*beat(.48)),3.36*beat(1.37),s*(14*beat(.74)-2.38)))
        on('hand',axes(s*(-3.41+6*beat(.25)),6*beat(1.4),s*(20.7*beat(1.9)+2.3+3.*coast)))
        on('tip',axes(s*(2.5+2.2*beat(.77)),1.33*beat(1.62),s*(9.2*beat(2.61)+.84+6.*coast)))
    return d
drift=newclip('Horizon',966,lambda i:horizon(i,True))
wind=newclip('Headwind',966,lambda i:horizon(i,False))
if 'action' not in opt:
    ship('SK_Apricot',chestnut)
    ship('SK_Lagoon',lagoon)
ship('AN_Horizon',clip=drift)
ship('AN_Headwind',clip=wind)
save_source(dest/'Swallows.blend',drift,chestnut,lagoon,(0,0,2),122)
