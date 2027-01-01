"""The notebook opens onto a meadow. Cut leaves, silk-paper flowers and a window.
All meshes and materials in this set are new. Units in this builder are centimetres.
"""
import math,random
import bpy as B
from mathutils import Vector,Matrix,Euler
from math import radians,sin,cos,pi,sqrt
import desk
from desk import box,roundrect,stroke,place,mesh,colour,section,mkmat,rot,cm
from collections import defaultdict
D=B.data
R=random.Random(3017)
tau=2.*pi
rand=R.uniform
def part(parent,name):
    co=D.collections.new(name)
    parent.children.link(co)
    desk.part=co
    return co
def tissue(label,color,through=.24,shine=.22,rough=.69):
    m=mkmat(label,color,rough,spec=shine)
    tree=m.node_tree
    bs=next(n for n in tree.nodes if n.type=='BSDF_PRINCIPLED')
    out=next(n for n in tree.nodes if n.type=='OUTPUT_MATERIAL')
    tr=tree.nodes.new('ShaderNodeBsdfTranslucent');tr.location=(2.,-582.)
    tr.inputs[0].default_value=m.diffuse_color
    mix=tree.nodes.new('ShaderNodeMixShader');mix.location=(336.,-55.)
    out.location=(600.,-.0)
    mix.inputs[0].default_value=through
    tree.links.new(bs.outputs[0],mix.inputs[1]);tree.links.new(tr.outputs[0],mix.inputs[2]);tree.links.new(mix.outputs[0],out.inputs['Surface'])
    return m
def atmosphere(name,col,strength):
    m=mkmat(name,col,rough=.796)
    n=next(n for n in m.node_tree.nodes if n.type=='BSDF_PRINCIPLED')
    n.inputs['Emission Color'].default_value=(*colour(col),1.)
    n.inputs['Emission Strength'].default_value=strength
    return m
def palette():
    global page,deckle,cream,ink,honey,pine,teal,canvas,jade,copper,coral,plum,slate,metal,paperleaves,grasses,pollen,rosebuds,florets,shadow,rails,thread,dist,petals,reflection
    page=mkmat('Coton ivoire','ECDCAD',.748,spec=.23,bump=.124)
    deckle=mkmat('Deckle','BFA684',.8,spec=.18)
    cream=mkmat('Page edges','FFF3DC',.74,spec=.23)
    ink=mkmat('Printed rule','BCD0BF',.697,spec=.225)
    honey=mkmat('Saffron','E7AB49',.49,spec=.35)
    pine=mkmat('Juniper','1D5354',.56,spec=.24)
    teal=mkmat('Celadon','72B6AD',.594,spec=.24)
    canvas=mkmat('Cover','264F55',.61,spec=.28,velvet=.09)
    jade=mkmat('Spring','A5BD76',.56,spec=.22)
    copper=mkmat('Foil','D69950',.387,.77,spec=.53)
    coral=mkmat('Coral ribbon','CF5442',.65,spec=.29,velvet=.13)
    plum=mkmat('Prune','715877',.59,spec=.25)
    slate=mkmat('Pencil lead','243445',.426,.31,spec=.385)
    metal=mkmat('Small glints','F2D1A2',.216,.85,spec=.42)
    paperleaves=[tissue('Leaf '+str(i),c,.294) for i,c in enumerate(['628B59','24634C','94A83D','CBCA5B','32836F','306F59','9CC46B','16836D'])]
    grasses=[tissue('Grass '+str(i),c,.35) for i,c in enumerate(['E8C15E','B19857','DACA74','9B9C36','509369','4C6C50','236F5C','CAD273','72AA55','D4A95A'])]
    pollen=tissue('Pollen','FFC34B',.22)
    shadow=mkmat('Seed','3B2631',.67,spec=.17)
    rails=mkmat('Sun bleached wood','F6D5AC',.429,spec=.31)
    thread=mkmat('Binding twine','99724E',.74,spec=.205)
    petals=[tissue('Poppy '+str(i),c,.275) for i,c in enumerate(['DC3424','EB432D','FF6541','B72325','F26329'])]
    rosebuds=[tissue('Cosmos '+str(i),c,.271) for i,c in enumerate(['B66899','DB81A5','F39AA4'])]
    florets=[tissue('Daisy '+str(i),c,.243) for i,c in enumerate(['FBF0C7','FFF7E4','FFE2AF'])]
    dist=[atmosphere('Distant light '+str(i),c,e) for i,(c,e) in enumerate([('7E9EAF',.615),('90B99F',.46),('84BEBE',.47),('83AEC0',.5),('EAD9B9',.68),('FDE7BD',1.72),('FFF5D1',3.15),('A19DB2',.43)])]
    reflection=atmosphere('Ivoire','F1EDE2',1.28)

# Each tuft is a set of folded tapered strips and each flower is a little cup
# of independent, wrinkled sheets. They share only their colours, not a sprite.
class Block:
    def __init__(self):
        self.v=[];self.f=[];self.i=[];self.materials=[];self.n={}
    def emit(self,mat,points,tris):
        new=len(self.v)
        if mat not in self.n:
            self.n[mat]=len(self.materials);self.materials.append(mat)
        m=self.n[mat]
        self.v.extend(points)
        self.f.extend([tuple(j+new for j in face) for face in tris]);self.i.extend([m]*len(tris))
    def strip(self,mat,p,w):
        self.emit(mat,p,[(i,j,j+w,i+w) for y in range(len(p)//w-1) for x in range(w-1) for i,j in [(y*w+x,y*w+x+1)]])
    def make(self,label,loc=(0.,0.,0.)):
        ob=mesh(label,self.v,self.f,self.materials[0],loc,smooth=True)
        for m in self.materials[1:]:ob.data.materials.append(m)
        ob.data.polygons.foreach_set('material_index',self.i)
        ob.data.update()
        return ob
def vec(a):return Vector((cos(a),sin(a),0.))
Z=Vector((0.,0.,1.))
def blade(b,base,L,W,angle,splay,fold,m,detail=4,off=.13):
    base=Vector(base)
    f=vec(angle)
    n=vec(angle+.5*pi)
    curl=rand(-.49,.49)
    lean=rand(-.365,.36)
    pts=[]
    for j in range(detail+1):
        u=j/detail
        span=W*(.023+.5*(1.-u)**.54*(.34+.91*sin((u**.772)*pi)**.56))
        a=(1.-u)*lean+u*curl
        P=base+L*(f*(splay*(.21*u+.79*u*u))+Z*(u-fold*u**3)+n*(.086*sin(u*pi)))
        side=span*(cos(a)*n+sin(a)*Z)
        pts.extend((P-side,P+Z*(span*off),P+side))
    b.strip(m,pts,3)
def tube(b,mat,points,rad,sides=4):
    pts=[]
    p=list(map(Vector,points))
    for i,a in enumerate(p):
        d=(p[min(len(p)-1,i+1)]-p[max(i-1,0)]).normalized()
        x=d.orthogonal().normalized() if not i else (x-d*x.dot(d)).normalized()
        y=d.cross(x)
        for j in range(sides+1):
            t=tau*j/sides
            pts.append(a+rad*(x*cos(t)+y*sin(t)))
    b.strip(mat,pts,sides+1)
def pod(b,ctr,r,h,up,m,n=10,steps=5):
    a=up.orthogonal().normalized();d=up.cross(a)
    pts=[]
    for j in range(steps+1):
        v=-pi*.498+.996*pi*j/steps
        for i in range(n+1):
            t=tau*i/n
            pts.append(ctr+(a*cos(t)+d*sin(t))*(r*cos(v))+up*(h*sin(v)))
    b.strip(m,pts,n+1)
def petal(b,c,a,n,depth,w,extent,crinkle,mat):
    side=n.cross(a)
    pts=[]
    roll=rand(-.11,.165)
    bias=rand(-.117,.113)
    for i in range(6):
        f=i/5.
        for j in range(8):
            u=j*(2./7.)-1.
            d=f*(1.-f*f*(.22-.045*cos(10.*u))*u*u)
            g=u*w*(.175+.97*sin(f*pi*.697)**.78)
            z=depth*(f*.39+.56*f*f)+(roll*u+.18*u*u+.033*crinkle*sin(u*11.-.3))*(.54*f+.46*f*f)+bias*g
            x=d*.988+.036*cos(9.2*u)*crinkle*f**3
            pts.append(c+extent*(a*x+side*g+n*z))
    b.strip(mat,pts,8)
def flower(b,c,r,face,paint,n=5,center=True):
    normal=Vector(face).normalized()
    x=normal.orthogonal().normalized()
    y=normal.cross(x)
    depth=rand(.23,.49) if n<7 else rand(-.09,.176)
    spin=rand(0.,tau)
    for j in range(n):
        a=spin+tau*j/n+rand(-.16,.16)
        ray=x*cos(a)+y*sin(a)
        petal(b,c,ray,normal,depth+(j%2)*.16,rand(1.1,1.34)*2.18/n,rand(.89,1.09)*r,1. if n<7 else .54,R.choice(paint))
    pod(b,c+normal*.14*r,r*.239,r*.195,normal,pollen if n>=7 else shadow)
    if center and n<7:
        for i in range(9):
            a=i*tau/9
            pod(b,c+normal*r*.279+(x*sin(a)+y*cos(a))*.201*r,r*.054,r*.073,normal,pollen,5,3)
        pod(b,c+normal*.347*r,r*.118,r*.073,normal,pollen,7,4)
def bloom(b,pos,H,r,pal,broad=False):
    base=Vector(pos)
    drift=rand(-.17,.27)*H
    wind=rand(-.124,.11)*H
    tip=base+Vector((drift,wind,H))
    ar=rand(.17,.67)
    normal=(rand(-.42,.44),rand(.36,.99),rand(.54,1.))
    stem=R.choice([pine,paperleaves[0],paperleaves[1],paperleaves[4]])
    tube(b,stem,[base,base+Vector((drift*.17+.91,wind*.35,H*.387)),base+Vector((drift*.62-1.55,wind*.91,H*.79)),tip],r*.041,6)
    blade(b,base+(tip-base)*.36,H*.323,r*.52,ar,.95,.289,R.choice(paperleaves),5)
    blade(b,base+(tip-base)*.52,H*.244,r*.39,ar+pi,.97,.261,R.choice(paperleaves),5)
    flower(b,tip,r,normal,pal,9 if broad else 5)
def hill(x,y):
    return -7.5+max(0.,min(1.,(-y-99.)/212.))*(31.+14.*sin(x*.016)+4.3*cos(x*.021))
def bed(s):
    part(s,'02   /   草叶与薄纸花')
    # Darker back layer and gold fringe. Leave room in the middle of each shot.
    field=Block();fl=Block();b=Block()
    for i in range(120):
        x=-1690.+i*22.
        for j in range(8):
            y=-94.-49.*j
            field.v.append((x,y,hill(x,y)))
            if i and j:
                k=i*8+j;field.f.append((k-9,k-1,k,k-8))
    mesh('Turning endpaper',field.v,field.f,paperleaves[4],smooth=True)
    for j in range(1180):
        x=rand(-1480.,848.);y=rand(-325.,-103.)
        p=Vector((x,y,hill(x,y)-1.3))
        H=rand(29.,58.)*(1.+.225*sin(x*.032)+.113*sin(.128*x-.037*y))
        for k in range(R.randint(3,7)):
            blade(b,p+Vector((rand(-2.,2.),rand(-2.,2.),.0)),rand(.736,1.24)*H,rand(.63,3.16),rand(0.,tau),rand(.14,.81),rand(.055,.31),R.choice(grasses))
        if j%6==0:
            blade(b,p,H*1.43,rand(6.,13.),rand(0.,tau),rand(.35,.74),rand(.17,.35),R.choice(paperleaves),6,.18)
    for x0,h in [(-1218,1.),(-1066,1.),(-860,.83),(-722,.89),(-548,.69),(-413,.96),(-265,.84),(-104,1.21),(46,.86),(127,1.06),(308,.73),(485,.87),(615,1.21),(772,1.01)]:
        for j in range(R.randint(3,6)):
            x=x0+rand(-44.,44.);y=rand(-209.,-92.)
            q=j%3==1
            pal=florets if q else petals
            bloom(fl,(x,y,hill(x,y)-.15),(.67 if -179.<x<-50. else 1.)*h*rand(42.,72.),rand(3.4,5.6) if q else rand(5.1,8.96),pal,q)
    b.make('Meadow   /   folded blades')
    fl.make('Poppies   /   crepe and pollen')
    near=Block();ff=Block()
    for x0,y0,scale in [(-1319,51.,1.32),(-1096,78.,1.04),(-854,98.,.7),(-631,132.,.63),(-492,134.,.41),(-339,124.,.71),(-93,118.,.54),(114,102.,.46),(238,94.,.48),(443,103.,.58),(618,107.,.79),(760,128.,1.52)]:
        for j in range(20):
            x=x0+rand(-35.,43.);y=y0+rand(-17.,22.)
            for k in range(6):
                blade(near,(x,y,-4.7),scale*rand(16.,51.),rand(.84,3.1),rand(0.,tau),rand(.28,.91),rand(.034,.281),R.choice(grasses))
        for j in range(3):
            x=x0+rand(-39.,39.);y=y0+rand(-7.,16.)
            bloom(ff,(x,y,-4.1),rand(29.,54.)*scale,rand(3.36,7.)*scale,petals if j==1 else florets,j!=1)
    near.make('Fringe   /   near')
    ff.make('Soft paper   /   near')
    for cx,cy,sz in [(-1234.,-207.,.7),(-880.,-289.,.82),(-458.,-279.,.69),(-55.,-313.,.7),(421.,-281.,.78),(710.,-220.,.56)]:
        b=Block()
        for i in range(19):
            a=tau*(i+rand(-.22,.34))/19.
            blade(b,(cx+rand(-8.,8.),cy+rand(-8.,8.),.0),sz*rand(69.,150.),rand(12.,34.),a,rand(.33,1.11),rand(.14,.51),R.choice(paperleaves),10,.22)
        b.make('Large paper plant')

def journal(s):
    part(s,'01   /   巨型笔记本')
    c=-360.;length=2134.;depth=189.
    roundrect('Clothbound',(c,0.,-39.),(length+27.,depth+9.,12.),8.21,canvas,edge=2.1)
    roundrect('Page block',(c,0.,-17.5),(length-4.,depth-5.,31.6),6.73,deckle,edge=.849)
    for i,z in enumerate([-30.,-21.,-18.,-12.,-6.]):
        roundrect('Page seam',(c,0.,z),(length-rand(2.,4.),depth-rand(2.32,4.),.92),5.81,cream,edge=.176)
    roundrect('Writing paper',(c,0.,-1.),(length,depth,2.),7.4,page,edge=.35)
    for i in range(35):
        a=-1388.+i*61.
        box('Printed rule',(a,-3.,.017),(.365,depth-25.,.036),ink,edge=.0)
    box('Ruling',(c,67.,.018),(length-42.,.44,.036),deckle,edge=.0)
    box('Ruling',(c,69.,.018),(length-42.,.17,.036),deckle,edge=.0)
    for i in range(20):
        x=-1360.+i*104.
        # Paired wire loops sit well off the running line.
        for dx in [-3.23,3.23]:
            roundrect('Pierced paper',(x+dx,-83.,.033),(3.81,7.26,.067),1.18,thread,edge=.0,n=5)
            stroke('Wire binding',[(x+dx,-83.,-9.),(x+dx,-83.,7.),(x+dx,-89.,15.),(x+dx,-112.,17.4),
                (x+dx,-121.,4.),(x+dx,-115.,-36.),(x+dx,-84.,-42.)],.945,copper,bevel=1)
    box('Backing',(-311.,0.,-76.),(4116.,2704.,60.),pine,edge=3.)
    # A few coloured fragments on the edges. Never under a paw.
    resting=Block()
    for x,y,w in [(-1045,-61,6.),(-855,49.,4.),(-811,61.,6.),(-639,-72.,5.),(-427,56.,7.),(-414,55.,4.),(-281,-65.,6.),(-121,53.,4.2),(-16,47.,5.),(160,-40.,5.5),(288,54.,4.3),(399,-67.,7.),(481,61.,7.),(482,53.,4.),(543,-41.,7.)]:
        petal(resting,Vector((x,y,.47)),vec(rand(0.,tau)),Z,rand(.08,.27),.62,w,.62,R.choice(petals if rand(0.,1.)<.72 else florets))
    resting.make('Fallen petals')
def background(s):
    part(s,'04   /   远景')
    # Hazy colours are applied only to the distant miniature city outside.
    # The puppy and paper remain lit geometry, without any screen-space filter.
    for i in range(3):
        x=-2200.
        while x<1670.:
            w=rand(156.,408.)
            h=rand(501.,863.)+i*185.
            y=-853.-i*352.+rand(-76.,43.)
            box('Distant volumes',(x,y,h*.5-520.),(w-2.,291.,h),R.choice(dist[:4]+[dist[7]]),edge=9.)
            if i<2:
                box('Light edge',(x,y-3.,h-518.),(w-5.,285.,14.),R.choice(dist[:3]),edge=1.)
                for z in [.0,53.,106.]:
                    box('Reflected sky',(x,y+146.,h-578.-z),(w-49.,8.,19.),R.choice([dist[4],dist[5],dist[2],dist[0]]),edge=.0)
            x+=w+rand(-12.,41.)
    for y in [-800.,-415.,-61.,380.]:
        for x in [-2040.,1755.]:
            h=rand(391.,671.)
            box('End wall',(x,y,.5*h-143.),(200.,460.,h),R.choice([dist[2],dist[1],dist[5],dist[3]]),edge=2.)
    for x in [-1896.,-1417.,-627.,-134.,401.,1077.,1824.]:
        box('Cream mullion',(x,-631.,409.),(26.,36.,1355.),rails,edge=2.19)
        box('Glint',(x+12.,-619.,407.),(2.,4.,1348.),reflection,edge=.62)
    for z in (-96.,485.,704.):
        box('Transom',(-280.,-628.,z),(4211.,39.,24.),rails,edge=2.2)
    for x,y,h,a,swatches in [(-1612.,-528.,77.,24.,[canvas,pine,teal,honey]),(-1127.,-518.,37.,6.,[teal,plum,canvas]),
            (-712.,-521.,46.,-5.,[teal,honey,plum]),(-225.,-590.,38.,12.,[canvas,teal,honey]),
            (221.,-485.,59.,7.,[teal,plum]),(732.,-502.,37.,-4.,[teal,pine,honey]),(1354.,-556.,41.,-27.,[teal,plum,canvas])]:
        level=-86.
        for j,m in enumerate(swatches):
            par=place('Volume',None,(x+rand(-10.,19.),y+rand(-17.,18.),level),rot(a+rand(-8.,7.)))
            desk.binding(par,rand(316.,423.),rand(214.,286.),h,m,copper,cream,deckle)
            level+=h
    for x,y,z,slant in [(-1430.,-319.,210.,4.),(-612.,-501.,186.,-8.),(173.,-509.,123.,14.),(1565.,-261.,16.,11.)]:
        root=place('Pencil pot',None,(x-45.,y-8.,-42.),rot(slant))
        def cup(title,a,b,r,mat,edge):
            o=section(title,a,b,r,r,mat,root,n=48,edge=edge)
            o.rotation_euler.y=-.5*pi
        cup('Stoneware',0.,148.,69.,teal,3.)
        cup('Inner lip',147.,148.2,61.,pine,0.)
        cup('Rim',139.,143.,69.5,copper,.09)
        cup('Ivory band',135.,138.,69.5,cream,.09)
        for i in range(5):
            holder=place('Pencil',None,(rand(-37.,39.),rand(-32.,32.),37.),
                (radians(rand(-17.,12.)),radians(rand(-97.,-74.)),radians(rand(-14.,14.))),root)
            L=rand(164.,243.)
            section('Barrel',0.,L,13.,13.,R.choice([teal,plum,pine,honey,coral]),holder,n=6,edge=1.04)
            section('Wood',L,L+38.,13.,3.42,rails,holder,n=6)
            section('Point',L+38.,L+46.,3.42,.21,slate,holder,n=8)
    # Books at both ends keep the perspective lanes open.
    for i in range(3):
        xx=(-1816.,1225.,1536.)[i];yy=(39.,21.,0.)[i]
        par=place('Album',None,(xx,yy,-101.),rot((-28.,-16.,6.)[i]))
        desk.binding(par,271.,258.,115.,[teal,pine,plum][i],copper,cream,deckle)

def sunlight(s):
    part(s,'05   /   斑驳窗影')
    def light(name,p,target,col,energy,r,size):
        data=D.lights.new(name,'AREA' if size else 'SUN')
        ob=place(name,data,p)
        ob.rotation_euler=(cm(target)-ob.location).to_track_quat('-Z','Y').to_euler()
        data.energy=energy;data.color=colour(col)
        if size:
            data.shape='RECTANGLE';data.size=.01*size;data.size_y=.01*r
        else:data.angle=radians(r)
        return ob
    # A warm sun, cool sky and two sheets of bounce. The coat itself is not emissive.
    A=(269.,-990.,437.)
    light('Sun   /   late spring',A,(0.,0.,0.),'FFD79A',14.7,1.61,0.)
    light('Broad sky',(-247.,-368.,539.),(-302.,0.,36.),'FFF0C5',1251.,451.,2120.)
    light('Skylight',(-133.,749.,568.),(-157.,-44.,51.),'BACBFF',1284.,464.,1898.)
    light('Bounce   /   ivory',(-95.,520.,158.),(-16.,.0,64.),'F9F0FF',331.,216.,1440.)
    light('Eye light',(-37.,373.,261.),(372.,0.,71.),'FFEDDA',169.,142.,187.)
    light('Inner leaf',(-546.,132.,289.),(-803.,0.,64.),'FFEFDA',185.,251.,211.)
    def shade(ob):
        ob.visible_camera=False;ob.visible_diffuse=False;ob.visible_glossy=False;ob.visible_transmission=False
        ob.display_type='WIRE'
    H=352.
    drift=Vector(A)*H/A[2]
    a=radians(-.0+17.)
    for px,w in [(-1481.,183.),(-1231.,61.),(-1044.,15.),(-862.,36.),(-589.,22.),(-556.,6.),(-349.,24.),(-191.,81.),(-19.,9.),(56.,21.),(186.,34.),(237.,8.),(545.,34.),(613.,7.),(843.,60.)]:
        shade(box('Louvre',(px+drift.x,drift.y,H),(w,1360.,13.),pine,rot(-24.),edge=0.))
    # Leaf shadows get a little softer with distance.
    b=Block()
    for x0,w in [(-1257.,164.),(-914.,92.),(-603.,95.),(-278.,186.),(56.,121.),(201.,69.),(585.,106.)]:
        for i in range(33):
            x=drift.x+x0+rand(-w,w);y=drift.y+rand(-251.,271.)
            blade(b,(x,y,H),rand(24.,93.),rand(6.,35.),rand(-.4,2.1),rand(.75,1.61),rand(.71,1.16),pine,6)
    shade(b.make('Gobo   /   branches'))
    world=D.worlds.new('Sky   ·   air');world.use_nodes=True
    n=next(n for n in world.node_tree.nodes if n.type=='BACKGROUND')
    n.inputs[0].default_value=(*colour('B8CAFF'),1.)
    n.inputs[1].default_value=.683
    return world
def set_up(s):
    R.seed(3017)
    palette()
    room=part(s.collection,'Window   |   风从纸间来')
    journal(room);bed(room);background(room);carpet(room)
    s.world=sunlight(room)
    return room

def carpet(s):
    part(s,'03   /   暖风与亮斑')
    glint=Block();rim=Block();tops=Block()
    # Run a second, lower endpaper along the foreground. The paper path is the brightest shape.
    box('Endpaper',(-228.,274.,-19.),(2710.,397.,16.),paperleaves[4],edge=1.)
    for i in range(1454):
        x=rand(-1521.,859.)
        far=i%2==0
        y=rand(-223.,-98.) if far else rand(109.,226.)
        h=rand(11.,31.)+sin(x*.021)*5.
        for k in range(3 if far else 2):
            blade(rim,(x,y,-11.8 if not far else hill(x,y)-1.9),h,rand(5.,12.),rand(0.,tau),rand(.66,1.14),rand(.12,.66),R.choice(paperleaves),4,.26)
    for j in range(7):
        for i in range(7):
            x=-1224.+j*271.+rand(-101.,85.)
            y=rand(-137.,-99.)
            if 75.<x<175.:continue
            bloom(tops,(x,y,hill(x,y)-2.),(.72 if -179.<x<-50. else 1.)*rand(29.,52.),rand(4.3,7.5),petals if i%7!=0 else rosebuds)
    for i in range(68):
        x=rand(-1265.,811.)
        y=rand(-260.,-129.)
        p=Vector((x,y,hill(x,y)-2.))
        d=vec(rand(0.,tau))
        h=rand(34.,76.)
        axis=(d*rand(.17,.55)+Z).normalized()
        tube(tops,paperleaves[0],[p,p+axis*h],.226,4)
        pod(tops,p+axis*h,.85,4.1,axis,pollen)
    for x0 in [-1033.,-651.,-452.,-318.,92.,282.,554.]:
        for j in range(5):
            bloom(tops,(x0+rand(-46.,51.),rand(111.,149.),-13.),rand(26.,39.),rand(4.33,8.4),petals if j%4!=1 else florets,j%4==1)
    tops.make('Colour at the edges');rim.make('Fringe   /   roots')
    # Stacks of matte leaves like torn swatches, at a lower contrast than the subject.
    c=[atmosphere('Frosted leaf '+str(i),a,b) for i,(a,b) in enumerate([('7DA47E',.7),('81A7BA',.69),('76989B',.57),('BCBFA8',.87),('A4B1C2',.75),('B6CECA',.91),('D2C78C',.81)])]
    spot=[atmosphere('Sun fleck '+str(i),a,b) for i,(a,b) in enumerate([('FFDC8F',1.91),('FFECC0',2.97),('B5EBDA',1.44),('FAF5D4',2.3)])]
    glint=Block()
    for j in range(32):
        if j<20:
            x=-1854.+j*173.;y=rand(-633.,-528.);high=rand(172.,316.)
        else:x=rand(-1731.,-1580.) if j%2 else rand(1380.,1542.);y=-726.+(j-20)//2*179.;high=rand(160.,265.)
        for i in range(17):
            a=rand(0.,tau)
            length=rand(.5,1.4)*high
            blade(glint,(x,y,-82.),length,rand(29.,89.),a,rand(.39,.89),rand(.18,.58),R.choice(c),5,.159)
        for i in range(17):
            ang=rand(0.,tau);r=rand(3.,141.)
            p=Vector((x+r*cos(ang),y+r*sin(ang),rand(46.,302.)))
            axis=Vector((rand(-1.,1.),rand(-1.,1.),rand(.027,.78))).normalized()
            pod(glint,p,rand(.96,3.99),.64,axis,R.choice(spot),8,2)
    # Give the little dog's ears a clean silhouette over the sunlit pane.
    for point in glint.v:
        if point.x>982. and point.y<-284.:
            point.z-=.585*max(0.,point.z+61.)
    fx=glint.make('Memory of a garden')
    fx.visible_shadow=False;fx.visible_diffuse=False;fx.visible_glossy=False
    if hasattr(fx,'visible_transmission'):fx.visible_transmission=False
    for mat in c+spot:
        mat.cycles.emission_sampling='NONE'
        bs=next(n for n in mat.node_tree.nodes if n.type=='BSDF_PRINCIPLED')
        bs.inputs['Base Color'].default_value=tuple(e*.47 for e in mat.diffuse_color[:3])+(1.,)
    for m in dist:m.cycles.emission_sampling='NONE'

def breathe(room):
    """A shared gust crosses the foreground; the low edge of each sheet stays anchored."""
    import numpy as np
    targets={'Meadow   /   folded blades','Poppies   /   crepe and pollen','Fringe   /   near','Soft paper   /   near','Colour at the edges','Fringe   /   roots'}
    for obj in list(room.all_objects):
        if obj.name not in targets:continue
        pts=obj.data.vertices
        xyz=np.empty((len(pts),3),'f')
        pts.foreach_get('co',xyz.ravel())
        x,y,z=xyz.T
        angle=x*.978+y*.359+.36*np.sin(x*1.79)
        height=np.square(np.clip(z+.03,0.,.913))
        obj.shape_key_add(name='Basis')
        for j,phase in enumerate([0.,pi*.5]):
            d=obj.shape_key_add(name='Wind   ·   '+('A' if not j else 'B'),from_mix=False)
            d.slider_min=-1.
            diff=np.column_stack([.071*height*np.sin(angle+phase),
                                  .032*height*np.sin(angle+phase+.86),-.0082*height*np.cos(angle+phase)])
            d.data.foreach_set('co',(xyz+diff).astype('f').ravel())
            for k in range(-6,274,6):
                swell=.45+.16*sin(.054*k-.72)+.346*math.exp(-((k-98.)/39.)**2)+.252*math.exp(-((k-227.)/24.)**2)
                d.value=swell*cos(phase+.087*k+.255*sin(.054*k))
                d.keyframe_insert(data_path='value',frame=k)
def on_air(room):
    """Five folded petals at different depths. Flight is in world space, no overlays."""
    part(room,'06   /   风里的纸片')
    def curl(title,origin,peak,radius,drift,spread,lift,delay,spin,hue):
        b=Block();p=Vector((0.,0.,0.))
        petal(b,p,Vector((1.,0.,0.)),Z,.307,.58,radius,1.1,hue)
        obj=b.make(title)
        obj.rotation_mode='XYZ'
        for i in range(-6,274,3):
            t=(i-peak)/delay
            # No infinitely looping flakes. After the gust carries a petal
            # clear of the camera it settles into the grass at the tape edge.
            f=max(-1.,min(1.,t));u=pi*f
            w=.5-.5*cos(pi*.5*(f+1.))
            x=origin[0]+drift*(w-.5)+10.*sin(u)
            y=origin[1]+spread*f+4.3*sin(u*2.)
            z=origin[2]+(lift+.136*lift*sin(u*1.43))*(1.-w)+10.*sin(u*2.)*sin(pi*w)
            obj.location=cm((x,y,z))
            obj.rotation_euler=(radians(22.+91.*sin(1.18*u))*sin(pi*w),.94*sin(3.11*u+.7)*sin(pi*w),spin+7.5*w)
            obj.keyframe_insert(data_path='location',frame=i)
            obj.keyframe_insert(data_path='rotation_euler',frame=i)
    curl('Poppy   /   welcome',(-827.,63.,.379),16.,6.83,82.,21.,113.,29.,.72,petals[2])
    curl('Light in the grass',(-557.,-111.,6.),53.,6.9,121.,17.,157.,42.,1.37,florets[1])
    curl('Petal   /   across the path',(-256.,-72.,.37),80.,7.35,86.,31.,103.,33.,2.3,petals[2])
    curl('Butter yellow',(-64.,128.,6.),102.,5.5,112.,22.,64.,38.,2.1,florets[2])
    curl('A final breath',(462.,-101.,.43),207.,6.4,71.,43.,101.,46.,1.2,petals[1])
