# Tailoring and anatomical reference in centimetres
part('vest')
def torso(p):
    z=p[2]
    primary=weights([(99.5,'pelvis'),(107.7,'spine.01'),(118.2,'spine.02'),(130,'chest')],z)
    easecap=smooth(abs(p[1]),8.23,13.03)*smooth(z,117.,128.44)*.183
    return blend(primary,on('upperarm',p[1]),easecap) if easecap>.0 else primary
def knitcol(p):
    x,y,z=p
    return limit(.95+.047*sin(1.32*z+.11*y)+.029*sin(.56*z-.19*y)-.095*abs(y)/12,.75,1.08)
def rings(table,n,w,h,m='Textile',sub=2,ex=1.,mod=None,cap=True):
    # (height, centre along face axis, sideways centre, sagittal half-depth, half width)
    rows=[]
    coords=steps(table,sub)
    for j,(z,x,y,d,r) in enumerate(coords):
        row=[]
        for i in range(n):
            a=tau*i/n
            p=V((x+d*powr(cos(a),ex),y+r*powr(sin(a),ex),z))
            if mod:p=mod(p,a)
            color=h(p,a) if callable(h) else h
            row.append(pt(p,w(p) if callable(w) else w,color,(i/n,j/(len(coords)-1))))
        rows.append(row)
    sheet(rows,m,True,cap)
vest=[(105.82,.07,0,7.18,9.19),(106.15,.21,0,7.45,9.79),
  (108.13,.28,0,7.31,9.62),(108.50,.24,0,7.51,9.42),
  (108.84,.14,0,7.8,9.67),(110.03,.03,0,8.08,10.63),(112.15,.11,0,7.8,9.55),
  (114.39,.28,0,7.59,9.52),(117.47,.78,0,8.44,10.55),(120.89,.88,0,9.08,11.16),
  (123.21,.52,0,8.54,11.68),(127.5,-.12,0,7.38,12.95),
  (131.48,-.59,0,6.38,13.36),(133.29,-.43,0,5.8,12.51),
  (134.39,-.47,0,5.29,9.2),(136.01,-.27,0,4.18,5.31),(136.4,-.35,0,3.8,4.45)]
def drape(p,a):
    x,y,z=p
    rib=.064*powr(sin(a*47),.67)*smooth(z,109.3,108.61)
    q=.47*bell(z,110.31+.19*y,1.0)-.43*bell(z,111.74+.26*y,.78)+.77*bell(z,114.37+.45*y,1.08)
    q+=.36*bell(z,118.8+.31*y,1.39)-.28*bell(z,117.11+.33*y,.76)
    q+=.37*bell(abs(y),5.31,3.87)*bell(z,121.06,2.41)
    q+=.56*bell(z,111.6-.65*y,1.)*bell(y,-6,2.58)
    return p+V((rib*cos(a)+q*powr(cos(a),1.49),rib*sin(a),.14*cos(4*a)*bell(z,109,1.3)))
def vf(y,z,push=0):
    x,_,d,r=curve(vest,z);t=limit(y/r,-1,1)
    return drape(V((x+d*sqrt(max(0,1-t*t)),y,z)),asin(t)).x+push
def vestpaint(p,a):
    x,y,z=p
    if z<=108.63:return shade('50616d',.901+.090*powr(sin(a*47),.64))
    v=.996+.036*sin(z*.65-y*.27)-.042*cos(z*.78+y*.33)+.049*cos(2*a)-.064*bell(z,112.02-.57*y,.88)
    return shade(tonu('374853','62747e',.565+(z-120)/72+.052*sin(y*.66+z*.49)),v)
def cutknit(p,a):
    v=drape(p,a)
    # Recede the top yoke inside the neckline. No fabric traverses the throat.
    v.x-=smooth(v.x,0.,3.5)*smooth(v.z,131.3,134.4)*smooth(abs(v.y),6.71,4.01)*2.46
    v.z-=.77*smooth(v.z,134.77,136.4)
    return v
run('pattern')
# Neck, clavicles and oxford collar. The opening of the knit V follows the chest.
def stemwt(p):
    return weights([(132,'chest'),(135.66,{'chest':.8,'neck':.2}),(139.7,'neck'),(145,'head')],p.z)
def clavicle(p,a):
    z=p.z
    # Extend the taper to the clavicles as a single continuous surface.
    w=smooth(z,129.8,131.48)*smooth(z,138.11,134.71)*smooth(p.x,.0,3.)
    c=smooth(abs(p.y),4.54,3.05)
    p.x=mix(p.x,vf(p.y,min(135.7,z),.411-.063*bell(p.y,0,1.14)),w*c)
    return p
part('neck')
rings([(129,0,0,4.61,4.87),(131.36,0,0,4.76,4.95),(133.2,0,0,4.8,4.84),
       (135.,0,0,4.31,4.05),(137.48,.08,0,3.94,3.66),(141.7,.72,0,3.75,3.42),
       (144.2,1.19,0,3.99,3.6),(148.3,1.39,0,4.54,4.4)],76,stemwt,
       lambda p,a:tonu('eeb182','ce7956',.49*smooth(p.z,138.85,144.95)+.17*bell(p.z,131.64,1.48)),'Skin',sub=6,mod=clavicle)
part('oxford')
def tee(u,v):
    z=124.09+v*11.9
    side=1 if u>.5 else -1
    width=6.49*v**.78*(1.-.354*smooth(v,.84,1.))
    # V-placket cut in two, open above the second button.
    gap=3.34*smooth(z,131.67,136.86)
    y=side*mix(gap,width,abs(2*u-1))
    return (vf(y,z,.506+.076*bell(y,.23,.84)),y,z),torso((0,0,z)),tonu('fae6cb','cca98f',abs(2*u-1)*.12+.213*smooth(z,129,135))
for sign in (-1,1):
    def placket(x,v):
        z=124.09+v*11.9
        width=6.49*v**.78*(1.-.392*smooth(v,.84,1.))
        gap=(3.34*lin(z,131.37,135.97))
        y=sign*mix(gap,width,x)
        return (vf(y,z,.50+.064*bell(y,.23,.84)),y,z),torso((0,0,z)),tonu('fae8cf','cca98f',x*.12+.187*smooth(z,129,135))
    surf(placket,16,36,'Cotton',inv=sign<0)
def seam(coords,r,h,m='Cotton'):
    cord([(vf(y,z,off),y,z) for y,z,off in coords],r,lambda p,v,a:torso(p),h,m)
for s in (-1,1):
    def neckband(u,v):
        z=121.97+v*12.44+u*(2.61-1.14*v)
        y=s*(6.38*v**.796+(1.-u)*.43*v)*(1-.35*smooth(v,.82,1))
        rib=cos(tau*(v*20.+.52*u))
        c=tonu('304350','607380',.48+.082*rib+.17*sin(u*pi)+.062*u)
        return (vf(y,z,.613+.092*sin(u*pi)+.027*rib),y,z),torso((0,0,z)),c
    surf(neckband,9,95,'Knit',inv=s>0)
    for u0,r,colr in ((.006,.065,'354752'),(.988,.062,'4c626f')):
        tube([neckband(u0,i/35)[0] for i in range(36)],r,lambda p,v,a:torso(p),colr,'Knit',7)
    tube([placket(0.,i/32)[0] for i in range(19,33)],.077,lambda p,v,a:torso(p),'f5dab7','Cotton',8)
    def collarwt(p):
        return blend('chest','neck',.27*smooth(p.z,133.2,138.9))
    def collar(u,v,off=0):
        # Folded, curved leaf, two faces and a narrow cotton edge.
        inner=V((6.94-3.49*v,1.885+1.07*v,133.71+4.64*v))
        outer=V((6.27-4.05*v,7.27-2.94*v,130.16+7.93*v))
        p=inner.lerp(outer,u)
        p.x+=.53*sin(pi*u)+.939*sin(pi*v)+off+.073*bell(u,.83,.16)
        p.y*=s
        return p,collarwt(p),tonu('ffe9cb','d8b69a',.21*u+.20*v**2+.15*bell(u,.925,.09))
    surf(collar,14,18,'Cotton',inv=s<0)
    surf(lambda u,v:collar(u,v,-.137),14,18,'Cotton',inv=s>0)
    for k in (0,1,2,3):
        pts=[collar(i/11 if k<2 else k-2,k if k<2 else i/11,-.057)[0] for i in range(12)]
        tube(pts,.089,lambda p,v,a:collarwt(p),'f4dec4','Cotton',8)
    def stand(u,v):
        theta=mix(.812,3.147,u)
        a=4.391+.174*sin(pi*v)+.28*(1-v)
        x=a*cos(theta)-.29+.65*bell(u,.0,.184)
        y=s*(a-.32)*sin(theta)
        z=133.41-.32*bell(u,.036,.18)+4.49*v+.26*sin(theta)+.09*cos(theta)
        return (x,y,z),collarwt(V((x,y,z))),tonu('debea3','f6dfbe',.35+.41*v+.16*sin(pi*v))
    surf(stand,44,10,'Cotton',inv=s<0)
    tube([stand(i/46,1)[0] for i in range(47)],(.16,.154),lambda p,v,a:collarwt(p),'f6e2c6','Cotton',9)
seam([(.35,124.95,.6),(.35,128.96,.60),(.31,131.28,.606)],.067,'caa685')
for y,z in [(0,128.5),(2.81,133.68)]:
    block((vf(y,z,.76),y,z),(.135,.518,.518),'chest','d0b08c','Textile',expn=.87)
    ball((vf(y,z,.91),y,z),(.139,.421,.43),'chest','f6e3c3','Textile')
    for off in (-.127,.127):ball((vf(y,z,1.04),y+off,z),(.025,.061,.077),'chest','ad8d71','Ink',7,5)
# ID holder on the left chest. Oxblood stripe and miniature profile on vellum.
part('badge')
c=V((vf(6.59,124.63,.50),6.59,124.63))
badgeRot=Matrix.Rotation(.548,3,'Z')@Matrix.Rotation(-.31,3,'Y')@Matrix.Rotation(-.052,3,'X')
def badge(p,rad,tint,mat='Textile',e=.14):
    block(c+badgeRot@V(p),rad,torso,tint,mat,badgeRot,e)
badge((-.07,0,0),(.22,3.23,1.99),'362e29','Hide')
badge((.18,0,0),(.112,3.13,1.83),'f5dabb')
badge((.29,0,1.23),(.059,3.14,.54),'b44f39')
badge((.31,0,2.04),(.14,.4,.72),'c2b8a2','Brass')
badge((.32,-1.73,-.025),(.07,.64,.65),'5b4031','Ink',1)
badge((.32,-1.73,-.953),(.07,.93,.41),'5b4031','Ink',.45)
for j in range(3):badge((.31,.969-.14*j,.003-.395*j),(.03,1.22-.215*j,.082),'bb926e','Textile')
# Sculpted trousers. At the seat there is a rounded pelvic yoke beneath both thighs.
part('pants')
pants='47454e'
rings([(88.31,-.53,0,7.6,10.57),(89.55,-.31,0,9.46,13.55),(92.7,-.29,0,10.14,14.18),
       (97.16,-.83,0,9.81,13.03),(100.0,-.47,0,8.57,11.25),(103.25,0,0,7.62,9.886),(104.42,.05,0,7.57,9.68)],
       66,'pelvis',lambda p,a:shade(pants,.91+.054*cos(4*a)+.073*bell(p.z,98,3)),sub=4,ex=.9)
rings([(102.64,.16,0,7.71,9.99),(102.90,.16,0,7.96,10.03),(105.52,.12,0,7.63,9.79),
       (105.77,.12,0,7.52,9.49),(106.31,.12,0,7.21,9.38)],64,'pelvis',
       lambda p,a:tonu('432d25','6e4732',.55+.17*cos(8*a)+.14*sin(5*p.z)),'Hide',ex=.91)
for s in (-1,1):
    for t in (.64,1.43,2.35):
        block((.12+8.07*powr(cos(t),.91),s*10.16*powr(sin(t),.91),104.07),(.27,.47,1.74),'pelvis',pants,rot=Matrix.Rotation(s*t,3,'Z'))
for z in (102.96,105.33):block((8.29,.22,z),(.21,2.19,.172),'pelvis','d19a50','Brass')
for y in (-1.78,2.22):block((8.31,y,104.15),(.197,.173,1.23),'pelvis','ca9556','Brass')
block((8.49,-1.17,104.19),(.173,.76,.102),'pelvis','deb47b','Brass')
for j in range(3):
    a=.41+.12*j
    ball((.28+7.84*powr(cos(a),.91),-9.93*powr(sin(a),.91),104.1),(.191,.128,.155),'pelvis','251a19','Ink',8,5)
# Front darts, welt pockets and belt stitching
for s in (-1,1):
    cord([(7.92,s*3.22,102.65),(8.45,s*4.18,99.28),(8.76,s*5.61,95.44),(8.41,s*6.7,92.5)],
      lambda u:.109*(1-u)+.034,'pelvis','302b33')
    cord([(5.17,s*8.34,102.72),(4.26,s*10.22,99.32),(3.3,s*12.53,96.82),(1.45,s*14.04,93.69)],
       .159,'pelvis','2f2933')
hipz=90.75
def hip(s):return V((-.31,7.05*s,hipz))
def knee(s):return V((1.69,8.34*s,50.05))
def ankle(s):return V((-.34,8.56*s,8.32))
legdef=[(15.94,.10,8.79,4.55,4.06),(16.31,.06,8.79,4.61,4.18),(18.28,.07,8.78,4.51,4.12),
    (32.27,-.56,8.7,5.08,4.68),(40.66,-.37,8.48,5.49,5.12),(47.1,.29,8.45,5.31,5.24),
    (49.5,.52,8.41,5.39,5.28),(51.28,.82,8.36,5.33,5.29),(54.3,.71,8.19,5.61,5.32),
    (65.1,.48,8.03,6.33,6.09),(79.62,-.11,7.61,7.73,7.28),(85.93,-.33,7.39,8.32,7.46),
    (90.76,-.61,7.22,8.65,7.22),(94.3,-.97,6.68,8.12,6.51),(97.32,-.96,6.15,6.69,5.60),
    (99.5,-.71,5.72,6.02,4.51)]
for s in (-1,1):
    thigh=on('thigh',s);calf=on('shin',s);foot=on('foot',s)
    def legwt(p):
        z=p[2]
        return weights([(43.85,calf),(47.14,{calf:.91,thigh:.09}),(50.06+limit(p.x*.32,-1.32,1.32),{calf:.51,thigh:.49}),(53.17,{calf:.086,thigh:.914}),(57.52,thigh),(83.,thigh),
             (91.56,{thigh:.38,'pelvis':.62}),(97,'pelvis')],z)
    def crease(p,a):
        x,y,z=p
        x+=.32*bell(y,s*(8.44+.01*(32-z)),.58)*smooth(x,1,4)*smooth(z,90,72)
        x+=.37*bell(z,49.-.396*y*s,1.48)*cos(a)-.33*bell(z,48.72-.23*y*s,.74)*cos(a)
        return V((x,y,z+.42*sin(a+.46)*bell(z,16,3)))
    def trousers(p,a):
        x,y,z=p
        f=.94+.069*cos(4*a+.42)+.03*sin(a*3+z*.35)+.083*powr(sin(15*a),.29)*bell(a,0,.4)
        return shade(tonu(pants,'221f26',.52*bell(z,88,8)*bell(y,0,7)),f)
    rings([(z,x,y*s,d,r) for z,x,y,d,r in legdef],40,legwt,trousers,ex=.863,mod=crease)
    cord([(4.71,s*8.77,16.28),(4.63,s*8.78,19.11),(4.83,s*8.68,32.6),(5.24,s*8.45,40.6),
          (5.91,s*8.39,47.26),(6.1,s*8.33,50.4),(6.58,s*8.2,55.52),(7.11,s*8.03,65.22),(7.99,s*7.62,79.35)],
          .076,lambda p,u,a:legwt(p),'47414b','Textile',6,4)
    yz=8.56*s
    rings([(4,-.15,yz,3.82,3.12),(6.14,-.47,yz,4.24,3.43),(9.1,-.27,yz,3.63,2.94),
           (15.,-.24,yz,3.61,2.96),(21.,-.33,yz,3.86,3.46)],32,
          lambda p:blend(foot,calf,smooth(p.z,6,11)),lambda p,a:shade('ad5640',.89+.10*sin(a*22)))
    # Penny loafers with stacked sole, burnished uppers and stitched moc seams.
    def shoe(p,a):return V((p.x,p.y+.18*s+.07*s*p.x,p.z))
    rings([(.15,5.11,yz,11.47,5.112),(.31,5.09,yz,11.57,5.249),(1.1,5.11,yz,11.61,5.28),(1.83,5.12,yz,11.57,5.25),
           (2.12,5.09,yz,11.58,5.32),(2.32,5.12,yz,11.41,5.14)],36,foot,
           lambda p,a:tonu('261e21','744f3a',.74*bell(p.z,1.87,.17)),'Hide',2,.68,shoe)
    rings([(2.23,5.11,yz,11.12,5.01),(2.7,5.15,yz,11.15,5.08),(4.03,5.2,yz,10.91,5.02),
        (5.36,4.72,yz,10.40,4.86),(6.23,2.41,yz,7.98,4.42),
        (8.13,.92,yz,6.22,4.11),(9.37,.51,yz,5.6,3.89),(9.65,.48,yz,5.51,3.82)],
        38,foot,lambda p,a:tonu('4d2b28','773f34',.29+.49*bell(p.z,4.63,2.53)+.03*sin(3*a)),'Hide',3,.65,shoe)
    def strap(u,v):
        a=(u-.5)*pi
        x=mix(7.1,9.62,v)+.63*sin(a)**2
        return shoe(V((x,yz+4.76*sin(a),4.94+(3.85-v*1.33)*cos(a))),a),foot,tonu('653830','7c4535',smooth(v,.96,1))
    surf(strap,25,7,'Hide',inv=True)
    cord([shoe(V((10.22+4.93*cos(a),yz+4.11*sin(a),5.68-.38*cos(a))),a) for a in [-1.66,-1.22,-.7,-.3,0,.3,.7,1.22,1.66]],
         .106,foot,'8d5544','Hide',6)
run('sleeves')
run('alteration')

