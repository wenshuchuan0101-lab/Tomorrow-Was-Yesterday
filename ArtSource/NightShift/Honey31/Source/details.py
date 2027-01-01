from studio import *
from math import radians
lids=[];orbital={}
EYE= (44.97,6.235,84.58)
JAW=(41.,0,72.7)
R=2.938

def turnX(a):return np.array([[1,0,0],[0,cos(a),-sin(a)],[0,sin(a),cos(a)]])
def turnY(a):return np.array([[cos(a),0,sin(a)],[0,1.,0],[-sin(a),0,cos(a)]])
def turnZ(a):return np.array([[cos(a),-sin(a),0],[sin(a),cos(a),0],[0,0,1.]])
def dark():
    return material('Lash  ·  深栗','341E17',.51,spec=.25)
def add_key(ob,pts,suffix):
    ob.shape_key_add(name='Open')
    k=ob.shape_key_add(name='Blink')
    k.data.foreach_set('co',(np.asarray(pts,dtype='f').reshape(-1)*S))
    k.value=0.
    lids.append((k,suffix))
def velvet_lids(nm,v0,vb,count,p,side,s,k,O,brown):
    # Fine tapered tufts on each lid follow both blink poses.
    rng=np.random.default_rng(4168+s*8+k)
    n=1570
    t=rng.uniform(.046,.69,n);a=rng.uniform(.027,.966,n)
    u=a*(count-1);row=t*16
    i=u.astype(int);j=row.astype(int)
    short=step(.02,.62,t)
    cl=np.repeat(np.arange(n),5)
    lengths=rng.uniform(.19,.38,n)*(.53+.62*short)
    direction=unit(vec(-.12,.26*s+1.35*(a-.49),k*(.64-short*.24))+rng.standard_normal((n,3))*.129)@O.T
    def make(v):
        h=v.reshape(17,count,3)
        w=(u-i)[:,None]
        q=mix(mix(h[j,i],h[j,i+1],w),mix(h[j+1,i],h[j+1,i+1],w),(row-j)[:,None])
        F=unit(q-p)
        tangent=unit(direction-dot(direction,F)[:,None]*F)
        N=unit(np.cross(F,tangent))
        P=q-F*.016
        U=q+F*.052+tangent*(.38*lengths)[:,None]
        V=q+F*.081+tangent*lengths[:,None]
        return np.stack([P-.017*N,P+.017*N,U-.013*N,U+.013*N,V],axis=1).reshape(-1,3)
    f=np.array([[0,1,2],[2,1,3],[2,3,4]])[None,:,:]+5*np.arange(n)[:,None,None]
    obj=geom(nm+' velour'+side,make(v0),f.reshape(-1,3),brown,bone='Head',flip=True)
    colors=tint(col('713824'),'F4BA7E',step(.018,.47,t))
    colors*=rng.uniform(.71,1.1,(len(t),1))
    colorattr(obj.data,'Lids',colors[cl])
    add_key(obj,make(vb),side)
def eyes():
    brown=material('Chestnut  ·  眼睑','BC7844',.74,attr='Lids',sheen=.12,spec=.20,bump=(62,.155,.000123))
    glint=material('Glass  ·  眼底','4D2518',.181,attr='Iris',spec=.46,coatval=.198)
    for s,side in ((1,'.L'),(-1,'.R')):
        p=np.array([EYE[0],s*EYE[1],EYE[2]])
        O=turnZ(s*.318)
        bone='Iris'+side
        # The iris is a caustic-flecked bowl under a glossy cap, not a white ball.
        phase=np.arange(96)*pi*2/96
        bands=np.r_[np.linspace(.0005,.465,12,endpoint=False),np.linspace(.465,.874,26,endpoint=False),np.linspace(.874,pi-.008,22)]
        u,v=np.meshgrid(phase,bands)
        r=R+.092*step(.783,.03,v)
        l=np.array([np.cos(v),np.cos(u)*np.sin(v),np.sin(u)*np.sin(v)]).transpose(1,2,0)
        pts=(l*r[:,:,None]).reshape(-1,3) @ (turnZ(s*.224)@turnY(.018)).T+p
        radial= v.ravel()
        st=u.ravel()
        light=.47-.347*np.sin(st)+.067*np.sin(st*31+.61*np.sin(21*radial))+.11*np.cos(st*52.25-.96*np.sin(2.22*st))
        iris=tint(col('281315'),'A56B45',sat(.104+light)*step(.924,.746,radial))
        iris=tint(iris,'271310',step(.724,.872,radial))
        iris=tint(iris,'110C0B',step(.566,.532,radial))
        iris=tint(iris,'50312A',step(.864,1.18,radial)*.62)
        ob=geom('Iris  '+side,pts,grids(len(bands),len(phase),True),glint,bone=bone)
        colorattr(ob.data,'Iris',iris)
        # Patches close on an arc over the cornea. Expressive rising inner
        # brow, a darker tear line, no white oval pasted on to the face.
        # Elliptic eyelid bed, swept out from the opening to meet the skull.
        uu=np.arange(112)*pi/56
        xx=np.cos(uu);yy=np.sin(uu)
        v=np.linspace(0.,1.,18)[:,None]
        a0=2.31*xx
        z0=(-.123+.082*xx-.01*xx*xx)+np.where(yy>0,1.895,-1.679)*(yy*yy)**.72
        inner=np.sqrt(np.maximum(.05,(R+.1)**2-a0*a0-z0*z0))
        dx=inner+.06+.102*np.sin(v*pi)-v*1.95-v*v*.75
        ya=(1.-v)*a0+v*4.65*xx
        za=(1.-v)*z0+v*4.27*yy
        fv=np.maximum(.0,(R+.104)**2-ya*ya-za*za)**.5
        dx=np.maximum(fv,dx)-.12*v**5
        vecs=np.stack([dx,s*ya,za],-1).reshape(-1,3)@O.T+p
        cup=geom('Orbital surround'+side,vecs,grids(18,len(xx),True,s<0),brown,bone='Head')
        shade=tint(col('432419'),'C38046',step(0.,.71,np.repeat(v[:,0],len(xx))))
        colorattr(cup.data,'Lids',shade)
        orbital[side]=(cup,vecs.reshape(18,112,3),s)
        count=63
        u=np.linspace(-1,1,count)
        a=2.31*u
        line=-.123+.082*u-.01*u*u
        for top in (True,False):
            nm='Upper' if top else 'Lower'
            k=1 if top else -1
            e=(1.895 if top else -1.679)*np.maximum(.001,1.-u*u)**.72+line
            e+=k*gauss(u-.17,.5)*.065
            def patch(blink,lash=False):
                zz=mix(e,line-.235*(1-u*u),blink)
                if lash:
                    t=np.linspace(-.80,1.,7)
                    spread=.158 if top else .118
                    vz=zz[None,:]+k*t[:,None]*spread*(.33+.67*(1-u*u)**.4)
                    vy=np.tile(a,(7,1))
                    dx=np.sqrt(np.maximum(.0001,(R+.094)**2-vy**2-vz**2))+.105*np.cos(t[:,None]*1.16)+.136
                else:
                    t=np.linspace(0,1,17)[:,None]
                    vy=a[None,:]*(1+t*.86)
                    vz=(1.-t)*zz[None,:]+t*(k*(4.35-.8*u*u)+.27*u)
                    rr=(R+.18)**2-vy**2-vz**2
                    dx=np.sqrt(np.maximum(.0,rr))+.063
                    surround=1.03+.31*step(-.7,.86,-u)+.3*k
                    dx=np.maximum(dx,surround-.29)
                    dx+=.08*np.sin(t*pi)
                    dx-=step(.72,1.,t)*.92
                    dx-=step(.87,1.04,abs(u))[None,:]*.37
                pts=np.stack([dx,s*vy,vz],axis=-1).reshape(-1,3) @O.T+p
                return pts.astype('f')
            for lash in (False,True):
                v0=patch(0,lash);vb=patch(1,lash)
                n=len(v0)//count
                f=grids(n,count,False,(s*k)>0)
                o=geom(nm+(' rim' if lash else ' lid')+side,v0,f,dark() if lash else brown,bone='Head')
                if not lash:
                    xx=np.repeat(np.linspace(0,1,n),count)
                    cc=tint(col('6A3523'),'E9B374',step(.00,.651,xx))
                    colorattr(o.data,'Lids',cc)
                    velvet_lids(nm,v0,vb,count,p,side,s,k,O,brown)
                add_key(o,vb,side)
        for j in range(4):
            ey=1.15+.245*j; b=np.interp(ey/2.34,u,2.174*np.maximum(.001,1.-u*u)**.72+line)
            xx=sqrt((R+.1)**2-b*b-ey*ey)
            end=(.46-.019*j,.21+.075*j,.51-.056*j)
            if j>2:continue
            def fl(t):
                return np.array([[xx+end[0]*(v**.68),s*(ey+v*end[1]),b+end[2]*v*v] for v in [0,.5,1]])@O.T+p
            # very fine guard hairs, anchored above eyelid at the outer end
        # Small triangular wet corner inset in the eyeliner.
        c=p+O@np.array([1.74,-s*2.27,-.21])
        solid('Tear'+side,c,(.23,.17,.14),material('Lacrimal','67352A',.28),seg=18,rings=11)

def lips():
    shadow=material('Velvet mouth','2A121B',.66,spec=.18)
    lips=material('Lip line','3E2126',.42,spec=.29)
    rose=material('Tea rose  ·  舌面','C77376',.392,attr='Blush',spec=.42,sss=.081,bump=(59,.07,.00016))
    # oral roof and the inside of the lower jaw
    solid('Roof',(49.,0.,72.63),(6.9,6.87,1.79),shadow)
    solid('Inner cheek',(44.63,0.,71.93),(5.24,7.,3.96),shadow)
    solid('Lower palate',(48.85,0.,72.56),(7.54,6.59,1.14),shadow,'Jaw')
    solid('Gum',(46.74,0.,73.),(5.,6.39,2.1),shadow,'Jaw')
    path_tube('Cupid',[(60.,0,78.9),(59.,0.,77.08),(57.56,0.,75.75),(57.03,0.,74.54),(56.34,0.,73.72),(55.52,0.,72.8),(55.34,0.,72.54)],[.014,.119,.11,.10,.088,.066,.016],material('Nose crease','643E2D',.63))
    for s in [-1,1]:
        # upper lip billows gently then turns towards the cheek
        pts=[(54.6,0.,72.83),(54.51,2.14*s,72.37),(52.,4.77*s,72.18),(49.18,s*6.57,72.5),(46.41,s*7.9,73.41),(44.9,s*8.98,74.16),(43.95,s*9.4,74.74)]
        path_tube('Smile',pts,[.28,.41,.55,.52,.37,.18,.05],lips,count=27)
        pts=[(56.,0,72.12),(55.4,s*3.1,72.14),(53.,5.55*s,72.18),(49.,6.42*s,72.14),(44.1,6.47*s,72.17),(41.93,5.26*s,71.89)]
        path_tube('Lower lip',pts,[.38,.325,.394,.45,.48,.28],lips,'Jaw',count=32)
        # dark lining anchored towards mouth corner rather than filled with a rigid sphere
        v=[];w=[]
        for j in range(18):
            t=j/17
            for i in range(33):
                u=i/32
                # doubled-over lip returns inside the mouth; no cut corner
                fold=step(.54,.99,u)
                bow=1.-(t*2.-1.)**2
                x=41.95+11.46*u-1.6*bow*step(.00,.69,u)-5.15*fold
                y=5.+1.7*np.sin(u*2.9+.27)-.67*t-.08*bow-4.1*fold
                z=74.52-3.32*t-.43*u
                v.append([x,s*y,z])
                w.append(t)
        obj=geom('Inside commissure',v,grids(18,33,False,s<0),shadow)
        w=np.array(w);skin[obj]={'Jaw':w,'Head':1-w}
    def warp(v):
        a,b,c=v.T
        q=step(.3,.99,a)
        return vec(a,b*(1+.27*q),c+.36-.31*gauss(b,.087)*step(-.4,.9,c)-.82*q**1.7)
    o=solid('Tongue',(51.45,0,73.56),(5.77,3.55,1.04),rose,None,warp=warp,seg=54,rings=32)
    v=np.empty(len(o.data.vertices)*3,'f');o.data.vertices.foreach_get('co',v);v=v.reshape(-1,3)/S
    w=step(51.1,56.5,v[:,0]);skin[o]={'Tongue':w,'Jaw':1-w}
    colorattr(o.data,'Blush',tint(col('8D3D43'),'D48382',step(50.,57.,v[:,0])*.87))
    ivory=material('Pearl  ·  乳牙','FFF0D1',.31)
    for s in [-1,1]:
        solid('Tooth',(51.73,5.24*s,72.64),(.341,.25,.55),ivory,warp=lambda v:vec(v[:,0]*(1.+v[:,2]*.45),v[:,1],v[:,2]))
def decoration():
    nose=material('Sepia   ·   鼻孔','1B1015',.52)
    freckle=material('Pores  ·  须孔','845133',.6)
    wh=material('Sun threads  ·  胡须','FFD49D',.54)
    for s in (-1,1):
        solid('Naris',(58.53,s*1.69,78.77),(.33,.69,.47),nose,rot=turnZ(.48*s),seg=36)
        # roots sit inside the upper lip; fine tapered whiskers
        for j,(x,y,z) in enumerate([(55.56,6.55,77.46),(54.03,7.46,76.75),(52.42,7.87,76.12),(54.82,7.05,75.58),(53.25,7.44,74.8),(56.61,5.96,76.64),(51.68,7.96,77.42)]):
            solid('Vibrissa root',(x,s*y,z),(.199,.203,.183),freckle,seg=14,rings=7)
            if j in (0,1,2,3,6):
                q=3.7-j*.81
                path_tube('Filament',[(x,s*(y-.81),z),(x+.27,s*(y+2),z+.26*q),(x-.18,s*(y+4.81),z+.42*q),(x-.93,s*(y+6.56+j*.13),z+.361*q-.46)], [.049,.038,.019,.0025],wh,sides=5,count=10)
def pads():
    pad=material('Warm cocoa  ·  爪垫','563830',.56,bump=(39,.12,.00013),spec=.24)
    inner=material('Cocoa  ·  趾垫','65453A',.61,spec=.26)
    for s,si in ((1,'.L'),(-1,'.R')):
        for front,x,y in ((True,22.4,10.84),(False,-26.75,11.85)):
            b='Fore' if front else 'Hind'
            bone=b+'Paw'+si
            def shape(v):
                u,z,w=v.T
                return vec(u+.209*np.cos(z*5.12)*(1.-u)*.44,z*(1.-u*.194),w)
            solid('Heart pad '+bone,(x+1.5,s*(y+.03),.774),(2.49,3.21,.781),pad,bone,warp=shape)
            for j in range(4):
                a=j-1.5;cx=7.2 if abs(a)<1 else 5.6
                solid('Bean '+bone,(cx+x,s*(y+.052*cx+2.51*a),.59),(1.84,1.092,.59),inner,b+'Toe'+si,rot=turnZ(.107*s*a),seg=22,rings=12)
            if front:
                solid('Stopper '+bone,(x-4.00,y*s,11.93),(.58,1.27,.75),inner,b+'Arm'+si,seg=22,rings=14)
def leather():
    strap=material('Russet   ·   赤茶皮革','77301D',.51,spec=.36,bump=(86,.125,.00028))
    turned=material('Piping   ·   植鞣皮边','6F3020',.59,spec=.28)
    brass=material('Antique brass   ·   黄铜扣','C68E48',.32,metal=.74)
    stitch=material('Thread   ·   线','CE8452',.68)
    hole=material('Perforation','472220',.7)
    co=np.array([28.,0.,65.])
    m=turnY(.342)
    def at(a,d=0.,z=0.):
        return co+m@np.array([(13.53+d)*np.cos(a),(12.21+d)*np.sin(a),z])
    # rolled section catches sidelight, a second layer passes through keeper
    section=[(-.45,-.98),(-.31,-1.19),(-.07,-1.208),(.041,-1.073),(.06,-.87),(.06,.90),(.028,1.08),(-.065,1.211),(-.32,1.21),(-.49,.98)]
    for low,high,shift in [(-pi,pi,0.),(-.69,.41,.43)]:
        count=185 if shift==0 else 46
        locs=[at(a,d+shift,h) for a in np.linspace(low,high,count) for d,h in section]
        ob=geom('Folded russet' if shift else 'Russet collar',locs,grids(count,len(section),True),strap,collar,'Collar')
    for z in [-1.04,1.04]:
        path_tube('Edge binding',[at(q,.014,z) for q in np.linspace(0,2*pi,54,endpoint=False)],.063,turned,'Collar',6,127,True,collar)
        for a in np.arange(-pi,pi,.057):
            offset=.48 if -.66<a<.36 else .06
            path_tube('Saddle stitch',[at(q,offset,z*.827) for q in (a,a+.034)],.022,stitch,'Collar',4,2,False,collar)
    # oval-cornered, open metal tang buckle
    def buck(z,a,r):return at(a-.2,r,z)
    outline=[]
    for y,z,a,b in [(1.47,1.33,0,90),(-1.47,1.33,90,180),(-1.47,-1.33,180,270),(1.47,-1.33,270,360)]:
        for t in np.linspace(radians(a),radians(b),6,endpoint=True):
            outline.append(buck(z+.27*sin(t),(y+.27*cos(t))/12.85,.83))
    path_tube('Tang frame',outline,.204,brass,'Collar',10,72,True,collar)
    path_tube('Buckle pin',[buck(.015,-.126,.61),buck(0,-.008,.814),buck(0,.091,1.02),buck(0,.14,.93)],[.19,.134,.117,.068],brass,'Collar',8,18,False,collar)
    for a in [.056,.245,-.604]:
        solid('Punch',at(a,.489,0.),(.04,.153,.16),hole,'Collar',rot=m@turnZ(a),seg=16,rings=10,collection=collar)
    polybox('Keeper',at(-.456,.51),(.43,.68,2.64),turned,'Collar',.105,collar,m@turnZ(-.456))
def details():
    eyes();lips();decoration();pads();leather()
