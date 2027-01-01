"""A small, separate Blender colour-check set at the puppy's scale.
No level, game data, runtime logic, imported models or textures required.
"""
import bpy as B,math,random,sys
from math import pi,sin,cos,radians,sqrt
from mathutils import Vector,Euler,Matrix
D=B.data
def cm(p):return Vector(p)*.01
def colour(text):
    return tuple(((int(text[i:i+2],16)/255.+.055)/1.055)**2.4 for i in (0,2,4))
def rot(z):return (0.,0.,radians(z))
def mkmat(label,hex,rough=.5,metal=.0,spec=.36,glaze=0.,bump=0.,velvet=.0):
    m=D.materials.new('D   ·   '+label)
    m.use_nodes=True
    m.diffuse_color=(*colour(hex),1.)
    tree=m.node_tree
    p=next(n for n in tree.nodes if n.type=='BSDF_PRINCIPLED')
    p.inputs['Base Color'].default_value=m.diffuse_color
    p.inputs['Roughness'].default_value=rough
    p.inputs['Metallic'].default_value=metal
    p.inputs['Specular IOR Level'].default_value=spec
    p.inputs['Coat Weight'].default_value=glaze
    p.inputs['Coat Roughness'].default_value=.215
    p.inputs['Sheen Weight'].default_value=velvet
    if bump>0:
        tex=tree.nodes.new('ShaderNodeTexNoise')
        tex.location=(-530.,-70.);tex.inputs['Scale'].default_value=131.
        tex.inputs['Detail'].default_value=1.56
        n=tree.nodes.new('ShaderNodeBump');n.location=(-282,-70.)
        n.inputs['Strength'].default_value=bump;n.inputs['Distance'].default_value=.0016
        tree.links.new(tex.outputs[0],n.inputs['Height']);tree.links.new(n.outputs[0],p.inputs['Normal'])
    return m
def place(name,data,loc=(0,0,0),r=None,parent=None):
    ob=D.objects.new(name,data)
    part.objects.link(ob)
    if parent:ob.parent=parent
    ob.location=cm(loc)
    if r is not None:ob.rotation_euler=r
    if not data:ob.empty_display_size=.08
    return ob
def mesh(name,v,f,mat,loc=(0,0,0),r=None,parent=None,bev=0,smooth=False):
    me=D.meshes.new(name);me.from_pydata([cm(p) for p in v],[],f);me.materials.append(mat)
    if smooth:
        for p in me.polygons:p.use_smooth=True
    me.update()
    ob=place(name,me,loc,r,parent)
    if bev:
        m=ob.modifiers.new('Fold','BEVEL');m.width=bev*.01;m.segments=4;m.harden_normals=True
    return ob
def box(name,p,dims,mat,r=None,parent=None,edge=.42):
    v=[(x*dims[0]*.5,y*dims[1]*.5,z*dims[2]*.5) for z in [-1,1] for x,y in [(-1,-1),(1,-1),(1,1),(-1,1)]]
    return mesh(name,v,[(3,2,1,0),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)],mat,p,r,parent,edge)
def roundrect(name,p,dims,corner,mat,par=None,edge=.8,a=0.,n=10):
    x,y,h=dims;v=[]
    for z in [-.5*h,.5*h]:
        for sx,sy,a0 in [(1,1,0),(-1,1,90),(-1,-1,180),(1,-1,270)]:
            for j in range(n):
                t=radians(a0+j*90./(n-1))
                v.append((sx*(x*.5-corner)+corner*cos(t),sy*(y*.5-corner)+corner*sin(t),z))
    w=len(v)//2
    f=[tuple(range(w-1,-1,-1)),tuple(range(w,w*2))]+[(i,(i+1)%w,(i+1)%w+w,i+w) for i in range(w)]
    return mesh(name,v,f,mat,p,rot(a),par,edge)
def stroke(name,pts,r,mat,parent=None,bevel=2,closed=False):
    data=D.curves.new(name,'CURVE')
    data.dimensions='3D';data.resolution_u=6;data.bevel_depth=.01*r;data.bevel_resolution=bevel
    spline=data.splines.new('BEZIER');spline.bezier_points.add(len(pts)-1)
    for i,p in enumerate(pts):
        bp=spline.bezier_points[i];bp.co=cm(p);bp.handle_left_type='AUTO';bp.handle_right_type='AUTO'
    spline.use_cyclic_u=closed
    data.materials.append(mat)
    return place(name,data,parent=parent)
def section(name,a,b,r0,r1,mat,parent=None,n=32,edge=0):
    # radial geometry along local X
    v=[(x,max(.05,r)*cos(k*2*pi/n),max(.05,r)*sin(k*2*pi/n)) for x,r in [(a,r0),(b,r1)] for k in range(n)]
    f=[tuple(range(n-1,-1,-1)),tuple(range(n,n*2))]+[(i,(i+1)%n,(i+1)%n+n,i+n) for i in range(n)]
    return mesh(name,v,f,mat,parent=parent,bev=edge)
def ribbon(name,pts,width,mat,par=None):
    vs=[];fs=[]
    for i,point in enumerate(pts):
        tangent=Vector(pts[min(i+1,len(pts)-1)])-Vector(pts[max(0,i-1)])
        x=Vector((-tangent.y,tangent.x,0.)).normalized()
        for mul in [-.5,.5]:vs.append(Vector(point)+x*(width*mul))
        if i:fs.append((2*i-2,2*i-1,2*i+1,2*i))
    ob=mesh(name,vs,fs,mat,parent=par,smooth=True)
    m=ob.modifiers.new('Bend','SUBSURF');m.levels=m.render_levels=2
    m=ob.modifiers.new('Fold','SOLIDIFY');m.thickness=.004
    return ob
def leaf(name,parent,p,q,L,W,curl,mat,vein):
    ob=place(name,None,p,q,parent)
    rails=[-.998,-.74,-.05,0,.05,.74,.998];v=[];f=[];ridge=[]
    for j in range(21):
        t=j/20
        s=sin(t*pi)
        w=W*(.008+(s**.76)*(.77+.42*t))
        m=t*L
        y=sin(t*pi*1.22)*W*.23
        z=sin(t*pi*.9)*W*.88-curl*(t**1.6)
        ridge.append((m,y,z+.36))
        for a in rails:
            v.append((m,y+a*w,z+(.31*abs(a)**1.61+.21*a*cos(t*3.52))*w))
        if j:
            for i in range(6):
                a=(j-1)*7+i;f.append((a,a+7,a+8,a+1))
    o=mesh('Silk blade',v,f,mat,parent=ob,smooth=True)
    m=o.modifiers.new('Thin leaf','SOLIDIFY');m.thickness=.007
    stroke('Rib',ridge[:-2:3],.67,vein,ob)
    return ob
def starter(parent,title):
    col=D.collections.new(title)
    parent.children.link(col)
    return col
def desk_surface():
    global part
    part=starter(room,'01   ·   桌面')
    base=mkmat('Sage','8AB7AB',.624,spec=.24,bump=.076)
    paper=mkmat('Milk glass','91BFB5',.623,spec=.28,velvet=.07,bump=.042)
    seam=mkmat('Cloud stitch','CEDCC2',.59)
    edge=mkmat('Cord','6C958A',.56)
    box('Top',(174.,0.,-15.),(4620.,4580.,23.),base,edge=11.)
    roundrect('Blotter',(108.,-63.,-2.83),(2498.,2011.,1.8),86.,edge,edge=.433,a=-6.1)
    mat=roundrect('Suede',(108.,-63.,-1.31),(2491.,2006.,2.62),85.,paper,edge=.641,a=-6.1)
    for a in [-1,1]:
        for ofs in (12.,16.):
            box('Seam',(0.,a*(1002.-ofs),1.346),(2240.,.92,.055),seam,parent=mat,edge=.022)
    # The surface remains unpatterned through the center; the dog alone
    # interrupts the light there.
    lit=mkmat('Skylight','FAE4CB',.52)
    sh=next(n for n in lit.node_tree.nodes if n.type=='BSDF_PRINCIPLED')
    sh.inputs['Emission Color'].default_value=(*colour('DCF1FF'),1.)
    sh.inputs['Emission Strength'].default_value=2.85
    pale=mkmat('High window','E5DAAF',.53,.17)
    for x,y,a in [(2740.,0.,0.),(0.,-2650.,-90.)]:
        win=place('Beyond the desk',None,(x,y,0.),rot(a))
        ob=box('Sky',(47.,0.,0.),(6.,6718.,2813.),lit,parent=win,edge=.21)
        ob.visible_shadow=False;ob.visible_diffuse=False
        ob.visible_transmission=False;ob.visible_glossy=False
        for j in range(-4,5):
            o=box('Frame',(0.,615.*j+62.,0.),(44.,32.,2150.),pale,parent=win,edge=4.)
            o.visible_shadow=False
        for z in (-19.,397.):
            o=box('Sill',(0.,0.,z),(38.,5420.,37.),pale,parent=win,edge=4.)
            o.visible_shadow=False
    # Cool, soft silhouettes below the window, clear of the lit corridor.
    blur=mkmat('Garden','C5D6DE',.77)
    tone=next(n for n in blur.node_tree.nodes if n.type=='BSDF_PRINCIPLED')
    tone.inputs['Emission Color'].default_value=(*colour('B4C9DB'),1.)
    tone.inputs['Emission Strength'].default_value=1.03
    for x,y,h in [(2450.,-1076.,131.),(2412.,-508.,174.),(2411.,-14.,237.),(2418.,428.,68.),(1497.,-2354.,122.),(792.,-2419.,88.)]:
        ob=box('Beyond',(x,y,h-575.),(370.,403.,1150.),blur,edge=5.)
        ob.visible_shadow=False
        if x>2140.:
            for j in range(3):
                panel=box('Silhouette',(x-185.,y,h-144.-61.*j),(6.,391.,32.),lit,edge=.83)
                panel.visible_shadow=False
            ob=box('Cornice',(x,y,h-61.),(388.,431.,12.),pale,edge=3.)
            ob.visible_shadow=False
def keys(final):
    global part
    part=starter(room,'02   ·   键盘试色')
    steel=mkmat('Pine green','253F4B',.53)
    inner=mkmat('Cork','243B46',.46)
    warm=mkmat('Vanilla','EFDFAE',.47,spec=.28,glaze=.086)
    cool=mkmat('Cyan','508F93',.453,spec=.31,glaze=.079)
    side=mkmat('Pale edge','B4AB92',.49)
    printmat=mkmat('Ink','3A5150',.57)
    white=mkmat('Ivory','EBE9D5',.45)
    roundrect('Board',(final+131.,12.,3.31),(405.,1210.,6.4),28.,steel,edge=1.8)
    roundrect('Bed',(final+129.,12.,6.1),(395.,1190.,4.6),27.,inner,edge=1.2)
    for dx in [0.,135.,270.]:
        for j in range(-3,4):
            if dx==0 and not j:continue
            active=(dx==135 and j in (0,1)) or (dx==0 and j==-1)
            y=18.5+160.*j;x=final+dx
            top=19.8+dx*.119+abs(j%2)*1.75
            roundrect('Well',(x,y,9.5),(128.,154.,3.4),15.,steel)
            roundrect('Stem',(x,y,(top+5.4)*.5),(122.,150.,top-6.),12.,steel if active else side,edge=2.9)
            roundrect('Cap',(x,y,top-3.),(117.5,145.5,7.8),11.,cool if active else warm,edge=3.45)
            name={(0.,1):'C',(0.,-1):'V',(135.,3):'A',(135.,2):'S',(135.,1):'D',(270.,2):'W'}.get((dx,j))
            if not name:continue
            txt=D.curves.new('Letter','FONT')
            txt.body=name;txt.size=.46;txt.align_x='CENTER';txt.align_y='CENTER'
            txt.extrude=.00046
            txt.materials.append(white if active else printmat)
            place('Cap type',txt,(x,y,top+1.3),rot(-90.))
    # Physical side bevel / face of the dancing Ctrl placed by director.py.
    # The hoods are below the cap even at the lowest press.
    key=next((c for c in D.collections if c.name.startswith('Ctrl   /')),None)
    if key is not None:room.children.link(key)
    else:roundrect('Mark',(final,18.5,11.),(115.,153.,18.),9.,cool,edge=3.)
def pencil(parent,origin,yaw):
    auburn=mkmat('Brick','AB5040',.322,spec=.33,glaze=.17)
    cedar=mkmat('Cedar','ECB377',.55)
    graphite=mkmat('Point','343039',.31,.36)
    brass=mkmat('Alloy','D9A865',.37,.72)
    resin=mkmat('Rose','BE7963',.63)
    col=place('Hexagonal pencil',None,origin,rot(yaw),parent)
    section('Point',-407.,-369.,1.66,10.25,graphite,col,n=18,edge=.56)
    section('Sharpened',-369.,-271.,10.25,35.,cedar,col,n=12,edge=.56)
    section('Lacquer',-284.,362.,36.1,36.1,auburn,col,n=6,edge=.83)
    section('Ferrule',331.,380.,33.4,33.4,brass,col,n=44,edge=1.21)
    for x in [334.,339.,370.,375.]:section('Ring',x,x+2.6,34.25,34.25,brass,col,n=44,edge=.98)
    section('Eraser',378.,421.,31.95,31.95,resin,col,n=42,edge=6.9)
def binding(book,width,depth,h,wrap,gold,pages,spine):
    x=width;y=depth
    for z in (4.7,h-4.7):roundrect('Cloth cover',(0.,0.,z),(x,y,9.4),7.,wrap,book,1.7)
    box('Book block',(2.33,0.,h*.5),(x-23.,y-23.,h-19.6),pages,parent=book,edge=2.27)
    for j in range(3):
        box('Page deckle',(3.,0.,14.+(h-31.)*(.2+j*.29)),(x-21.,y-21.,.64),spine,parent=book,edge=.11)
    box('Spine',(0.,-y*.5+3.7,h*.5),(x+1.38,23.,h),wrap,parent=book,edge=6.51)
    for j in [-1,1]:
        for dx in (46.,55.):
            box('Foil',(j*(x*.5-dx),-y*.5-7.83,h*.5),(1.73,1.14,h-13.6),gold,parent=book,edge=.34)
    for j in [-1,1]:
        box('Foil',(0.,j*(y*.5-22.),h+.06),(x-44.,.91,.15),gold,parent=book,edge=.03)
        box('Foil',(j*(x*.5-22.),0.,h+.06),(.91,y-44.,.15),gold,parent=book,edge=.03)
def props():
    global part
    part=starter(room,'03   ·   纸与书')
    pearl=mkmat('Paper','EDE9CA',.75,spec=.19,bump=.061)
    leaves=mkmat('Cream pages','E8CCA6',.71,spec=.16,bump=.04)
    seam=mkmat('Deckle','B6916E',.68)
    gold=mkmat('Gold leaf','D8AC63',.344,.53)
    bay=mkmat('Indigo','334F63',.54,velvet=.15)
    blue=mkmat('Thyme','366764',.63,spec=.25,velvet=.16)
    orange=mkmat('Sienna','A95940',.62,spec=.23)
    rule=mkmat('Rule','B4C3B1',.66)
    string=mkmat('Silk tag','B25538',.64)
    clip=mkmat('Wire','A97642',.245,.73)
    for x,y,z,a,w,h in [(-281.,480.,.3,16.,759.,496.),(-263.,458.,1.02,9.5,732.,431.),(-251.,456.,1.88,12.,752.,444.)]:
        obj=box('Paper',(x,y,z),(w,h,.69),pearl if z>1.1 else leaves,rot(a),edge=.17)
    for j in range(-4,5):
        box('Faint rule',(0.,j*39.,.374),(673.,1.,.03),rule,parent=obj,edge=.008)
    pencil(None,(-197.,458.,33.71),202.)
    # wire folder clip with a clean long loop, inset in paper
    base=place('Paperclip',None,(-310.,247.,1.8),rot(-27.))
    stroke('Clip',[(-50,-19,1.7),(38,-19,1.7),(62,-2.,1.7),(43.,18.,1.7),(-61,18,1.7),(-80,-6,1.7),(-65,-32,1.7),(25,-32,1.7)],2.1,clip,base)
    for x,y,z,a,w,h,thick,c in [
        (457.,884.,0.,-12.,572.,483.,76.,blue),
        (464.,885.,76.,-7.,561.,489.,56.,bay),
        (-63.,-740.,0.,166.,696.,513.,64.,bay),
        (-11.,-734.,64.,160.,686.,484.,67.,blue),
        (962.,-1034.,0.,202.,596.,498.,173.,blue),
        (1377.,931.,0.,26.,693.,646.,154.,bay),
        (1373.,954.,154.,20.,647.,611.,72.,orange),
        (1349.,994.,226.,23.,576.,553.,107.,blue),
        (1642.,-195.,-.15,87.,636.,488.,130.,blue)]:
        obj=place('Binding',None,(x,y,z),rot(a))
        binding(obj,w,h,thick,c,gold,leaves,seam)
    ribbon('Bookmark',[(365.,735.,43.),(343.,687.,43.),(325.,660.,44.),(308.,642.,39.),(306.,635.,16.),(303.,628.,2.),(306.,594.,1.8),(350.,411.,2.)],25.,string)

def sprigs():
    global part
    part=starter(room,'04   ·   叶片')
    dark=mkmat('Leaf shade','397B60',.54,spec=.26,glaze=.043)
    light=mkmat('Leaf sun','739F56',.58,spec=.26,glaze=.047)
    spine=mkmat('Ribs','8BA559',.6,spec=.21)
    stem=mkmat('Stem','537746',.54)
    glaze=mkmat('Glaze','487E74',.42,spec=.28,glaze=.28)
    clay=mkmat('Earth','433A3C',.93,spec=.11)
    for center,phi in [((915.,-936.,173.),47.),((1319.,946.,333.),-39.)]:
        pot=place('Pot',None,center,(0.,radians(-90),radians(phi)))
        section('Slip',0.,141.,84.,111.,glaze,pot,n=58,edge=7.)
        section('Lip',121.,143.,117.,117.,glaze,pot,n=60,edge=4.)
        section('Loam',136.,143.3,103.,103.,clay,pot,n=56,edge=2.)
        plant=place('Cutting',None,(center[0],center[1],center[2]+143.3),rot(phi))
        for x,y,h,d,w,angle in [(-136,44,177,278,71,-16),(-76,90,302,214,68,-55),
                    (-44.,-30.,247.,337.,83.,31.),(105.,71.,330.,262.,94.,156.),(62.,-72.,194.,266.,73.,92.)]:
            p=(x,y,h)
            stroke('Stem',[(x*.06,y*.05,-1.),(x*.39,y*.51,h*.79),p],4.77,stem,plant)
            leaf('Blade',plant,p,(radians(13.),radians(5.6),radians(180.+angle)),d,w,97.,dark if angle>0 else light,spine)
        # Small shoots fall below the raised foliage and lead the eye back
        # toward the key. Keep their shadows clear of the stopping position.
        for j,(yaw,length) in enumerate([(105.,170.),(336.,136.),(186.,161.)]):
            offset=(-21.+12.*j,0.,12.)
            blade=leaf('Curl',plant,offset,(radians(-16.+j*13.),radians(-12.),radians(yaw)),length,43.+j*6.,139.,light if j%2 else dark,spine)
        stem_p=[(0.,0.,4.),(-94.,-43.,36.),(-153.,-46.,-42.),(-136.,-34.,-115.),(-149.,-6.,-193.)]
        stroke('Vine',stem_p,2.9,stem,plant)
        for j in range(1,5):
            leaf('Drape',plant,stem_p[j],(radians(29.),radians(3.8),radians(115.+j%2*115.)),109.-11.*j,34.-j,58.,dark if j%2 else light,spine)
def daylight():
    global part
    part=starter(room,'05   ·   窗光')
    def light(name,p,target,col,energy,r,size):
        data=D.lights.new(name,'AREA' if size else 'SUN')
        ob=place(name,data,p)
        ob.rotation_euler=(cm(target)-ob.location).to_track_quat('-Z','Y').to_euler()
        data.energy=energy;data.color=colour(col)
        if size:
            data.shape='RECTANGLE';data.size=.01*size;data.size_y=.01*r
        else:data.angle=radians(r)
        return ob
    light('Morning',(930.,-747.,831.),(0.,0.,.0),'FFDA9D',9.6,1.51,0.)
    light('Window',(267.,-224.,626.),(245.,0.,7.),'FFF0CE',439.,510.,966.)
    light('Sill',(250.,720.,751.),(250.,6.,49.),'D7EDFF',363.,550.,781.)
    light('Cool fill',(-189.,81.,371.),(286.,6.,58.),'FFEDD6',168.,371.,281.)
    light('White page bounce',(376.,349.,217.),(462.,5.,66.),'FFEDD8',86.,163.,401.)
    light('Window catch',(359.,284.,281.),(422.,3.,69.),'FFF3DA',18.,69.,81.)
    # A few long shadows through a window grate, with a quiet pool on the path.
    plane=1340.;drift=Vector((930.,-747.,0.))*plane/831.
    a=radians(10.8)
    for loc,w in [(-1643,2320),(-374,102),(-232,37),(-130,16),(186,23),(283,10),(643,25),(714,81),(940,12),(1326,531)]:
        x=cos(a)*loc+drift.x;y=sin(a)*loc+drift.y
        o=box('Window bar',(x,y,plane),(w,6390.,11.),D.materials['D   ·   Pine green'],rot(10.8),edge=0.)
        o.visible_camera=False;o.visible_glossy=False;o.visible_diffuse=False;o.hide_set(True) if o.name in B.context.view_layer.objects else None
        o.display_type='WIRE'
    env=D.worlds.new('Late spring   /   亮部与蓝紫反光');env.use_nodes=True
    p=next(n for n in env.node_tree.nodes if n.type=='BACKGROUND')
    p.inputs[0].default_value=(*colour('B8DAFF'),1.)
    p.inputs[1].default_value=.73
    return env
def distance_scene(with_rig=True):
    global room,part
    s=D.scenes.new('02    |    跟随距离    ·    桌面试色')
    room=starter(s.collection,'Desk    /    距离试色布景')
    desk_surface();keys(664.);props();sprigs()
    s.world=daylight()
    if with_rig:
        puppy=next(c for c in D.collections if c.name.startswith('Miel  |'))
        s.collection.children.link(puppy)
    cam=next((o for o in D.objects if o.type=='CAMERA' and o.name.startswith('B   |')),None)
    if cam:
        room.objects.link(cam);s.camera=cam
        if with_rig:
            arm=next(o for o in puppy.all_objects if o.type=='ARMATURE')
            f=place('Puppy   ·   焦点',None,(0,0,48.),None,arm)
            angles=next(c for c in D.collections if c.name.startswith('Angles   /'))
            angles.objects.link(f)
            cam.data.dof.focus_object=f
            cam.data.dof.use_dof=True
            cam.data.dof.aperture_fstop=.172
    s.render.engine='CYCLES'
    s.render.resolution_percentage=100;s.render.resolution_x=1920;s.render.resolution_y=1080
    s.render.image_settings.file_format='PNG'
    s.render.image_settings.color_mode='RGB';s.render.image_settings.compression=21
    s.render.fps=30
    s.frame_start=1;s.frame_end=354
    s.render.use_motion_blur=True;s.render.motion_blur_shutter=.18
    s.cycles.samples=40;s.cycles.max_bounces=7;s.cycles.diffuse_bounces=2;s.cycles.glossy_bounces=3
    s.cycles.denoiser='OPENIMAGEDENOISE';s.cycles.use_denoising=True
    s.cycles.use_adaptive_sampling=True;s.cycles.adaptive_threshold=.02
    s.view_settings.view_transform='AgX';s.view_settings.look='AgX - Medium High Contrast';s.view_settings.exposure=-.60
    s.render.filepath='//Render/Desk_'
    s.render.hair_type='STRAND';s.render.hair_subdiv=0
    s.sync_mode='FRAME_DROP'
    s.frame_set(134)
    return s
