"""Blender 5.2 / Cycles. No image planes or external shaders."""
from paint import *
import bpy
from mathutils import Vector, Matrix, Quaternion, Euler
from math import atan, degrees,acos
S=.01
B=bpy
D=B.data
C=B.context
Sc=C.scene
Vector3=lambda p: Vector(p)*S
def new_collection(name,parent=None):
    collection=D.collections.new(name)
    (parent or Sc.collection).children.link(collection)
    return collection
def reset():
    if C.object and C.object.mode!='OBJECT':B.ops.object.mode_set(mode='OBJECT')
    B.ops.object.select_all(action='SELECT')
    B.ops.object.delete(use_global=False)
    for co in list(D.collections):D.collections.remove(co)
    for m in list(D.materials):
        if not m.users or m.name=='Material':D.materials.remove(m,do_unlink=True)
    for a in list(D.actions):
        if not a.users:D.actions.remove(a)
reset()
group=new_collection("Miel  |  金毛幼犬")
body=new_collection("01   ·   Skin   /   身体",group)
features=new_collection("02   ·   Expression   /   五官和爪垫",group)
collar=new_collection("03   ·   Russet   /   项圈",group)
coat=new_collection("04   ·   Groom   /   被毛",group)
guides=new_collection("05   ·   Roots   /   毛根随动",group)
controls=new_collection("06   ·   Rig   /   骨架",group)
stage=new_collection("Studio   /   柔光棚")
cameras=new_collection("Angles   /   机位",stage)
def link(name,data,c):
    o=D.objects.new(name,data); c.objects.link(o)
    return o
def nodeset(mat):
    mat.use_nodes=True
    tree=mat.node_tree;tree.nodes.clear()
    def make(name,x,y):
        n=tree.nodes.new(name)
        n.location=(x,y)
        return n
    def wire(a,b):tree.links.new(a,b)
    return make,wire
def rgba(h):
    c=col(h) if isinstance(h,str) else h
    return (*c,1.)
cache={}
def material(name,color,rough=.52,metal=0,attr=False,sheen=0.,sss=0.,bump=None,spec=.4,coatval=0.):
    if name in cache:return cache[name]
    m=D.materials.new(name);cache[name]=m
    m.diffuse_color=rgba(color)
    make,wire=nodeset(m)
    out=make('ShaderNodeOutputMaterial',500,80)
    p=make('ShaderNodeBsdfPrincipled',180,80)
    wire(p.outputs[0],out.inputs[0])
    p.inputs['Base Color'].default_value=rgba(color)
    p.inputs['Roughness'].default_value=rough
    p.inputs['Metallic'].default_value=metal
    p.inputs['Sheen Weight'].default_value=sheen
    p.inputs['Sheen Roughness'].default_value=.64
    p.inputs['Subsurface Weight'].default_value=sss
    p.inputs['Subsurface Scale'].default_value=.00145
    p.inputs['Specular IOR Level'].default_value=spec
    p.inputs['Coat Weight'].default_value=coatval
    p.inputs['Coat Roughness'].default_value=.118
    if attr:
        a=make('ShaderNodeAttribute',-168,204); a.attribute_name=attr
        wire(a.outputs[0],p.inputs[0])
    if bump:
        tc=make('ShaderNodeTexCoord',-825,-80)
        n=make('ShaderNodeTexNoise',-580,-80);n.inputs['Scale'].default_value=bump[0]
        n.inputs['Detail'].default_value=2.26
        wire(tc.outputs['Generated'],n.inputs[0])
        q=make('ShaderNodeBump',-83,-100)
        q.inputs['Strength'].default_value=bump[1];q.inputs['Distance'].default_value=bump[2]
        wire(n.outputs[0],q.inputs['Height']);wire(q.outputs[0],p.inputs['Normal'])
    return m
def attrib(data,name,arr,kind='FLOAT',domain='POINT'):
    target=data.attributes.get(name) or data.attributes.new(name=name,type=kind,domain=domain)
    arr=np.asarray(arr)
    target.data.foreach_set({'FLOAT_VECTOR':'vector','FLOAT_COLOR':'color','FLOAT':'value','INT':'value','BOOLEAN':'value'}[kind],np.ascontiguousarray(arr,dtype='i' if kind=='INT' else 'f').ravel())
    return target
def colorattr(data,name,arr,domain='POINT'):
    if arr.shape[1]==3:arr=np.column_stack([arr,np.ones(len(arr),'f')])
    return attrib(data,name,arr,'FLOAT_COLOR',domain)
attach={}
skin={}
def geom(name,v,f,mat=None,collection=features,bone=None,smooth=True,sub=0,flip=False):
    v=np.array(v,dtype='f')
    me=D.meshes.new(name)
    if isinstance(f,np.ndarray) and len(f)>0:
        if flip:f=f[:,::-1]
        n=len(f);m=f.shape[1]
        me.vertices.add(len(v));me.vertices.foreach_set('co',np.ascontiguousarray(v*S).ravel())
        me.loops.add(n*m);me.loops.foreach_set('vertex_index',np.ascontiguousarray(f,dtype='i').ravel())
        me.polygons.add(n);me.polygons.foreach_set('loop_start',np.arange(0,n*m,m,dtype='i'))
        me.update(calc_edges=True)
    else:
        me.from_pydata((v*S).tolist(),[],f if not flip else [k[::-1] for k in f]); me.update()
    if smooth and len(f):
        me.polygons.foreach_set("use_smooth",np.ones(len(me.polygons),dtype=bool))
    ob=link(name,me,collection)
    if mat is not None:ob.data.materials.append(mat)
    if bone is not None:attach[ob]=bone
    if sub:
        mod=ob.modifiers.new('Soft finish','SUBSURF');mod.levels=sub;mod.render_levels=sub
    return ob
def orient(d):
    d=np.array(d,float);d=unit(d)
    aux=np.array([0,0,1.]) if abs(d[2])<.96 else np.array([.0,1.,0])
    p=unit(np.cross(d,aux));q=np.cross(d,p)
    return np.array([p,q,d]).T
def solid(name,p,r,mat,bone='Head',rot=None,warp=None,seg=32,rings=19,collection=features):
    th=np.linspace(-pi/2+.0001,pi/2-.0001,rings)
    u=np.arange(seg)*2*pi/seg
    vs=vec((np.cos(th)[:,None]*np.cos(u)[None,:]).ravel(),(np.cos(th)[:,None]*np.sin(u)[None,:]).ravel(),np.repeat(np.sin(th),seg))
    if warp is not None:vs=warp(vs)
    vs=vs*r
    if rot is not None:vs=vs@np.array(rot).T
    vs+=p
    f=grids(rings,seg,True,True)
    return geom(name,vs,f,mat,collection,bone)
def path_tube(name,points,radii,mat,bone='Head',sides=9,count=18,closed=False,collection=features,taper=None,up=None):
    pts=np.array(points,dtype='f')
    if np.isscalar(radii):rr=pts[:,0]*0+radii
    else:rr=np.asarray(radii)
    if closed:pts=np.vstack([pts,pts[0]]);rr=np.r_[rr,rr[0]]
    ts=np.linspace(0.,len(pts)-1,count,endpoint=not closed)
    sp=CubicSpline(np.arange(len(pts)),pts,bc_type='periodic' if closed else 'natural')
    h=sp(ts);tan=unit(sp(ts,1));rs=PchipInterpolator(np.arange(len(rr)),rr)(ts)
    e1=[];e2=[]
    vec0=orient(tan[0])[:,0] if up is None else np.array(up,float)
    for d in tan:
        vec0=unit(vec0-np.dot(vec0,d)*d)
        e1.append(vec0);e2.append(np.cross(d,vec0))
    e1=np.array(e1);e2=np.array(e2)
    if taper is not None:e1*=taper[0];e2*=taper[1]
    phase=np.linspace(0,2*pi,sides,endpoint=False)
    v=h[:,None,:]+rs[:,None,None]*(e1[:,None,:]*np.cos(phase)[None,:,None]+e2[:,None,:]*np.sin(phase)[None,:,None])
    f=grids(count+(1 if closed else 0),sides,True,True)% (count*sides)
    return geom(name,v.reshape(-1,3),f,mat,collection,bone)
def polybox(name,p,dims,mat,bone,bevel,collection=collar,orient=None):
    v=np.array([[-1,-1,-1],[1,-1,-1],[1,1,-1],[-1,1,-1],[-1,-1,1],[1,-1,1],[1,1,1],[-1,1,1]],float)*np.array(dims)[None,:]*.5
    if orient is not None:v=v@np.asarray(orient).T
    f=[[3,2,1,0],[4,5,6,7],[0,1,5,4],[1,2,6,5],[2,3,7,6],[3,0,4,7]]
    ob=geom(name,v+p,f,mat,collection,bone,False)
    m=ob.modifiers.new('Turned edges','BEVEL');m.width=bevel*S;m.segments=4;m.harden_normals=True
    return ob
def point(o,at):
    o.rotation_euler=(Vector3(at)-o.location).to_track_quat('-Z','Y').to_euler()
def camera(name,loc,at,span=172,lens=None):
    cam=link(name,D.cameras.new(name),cameras);cam.location=Vector3(loc);point(cam,at)
    d=(np.linalg.norm(np.array(loc)-np.array(at)))
    cam.data.lens=lens or 36.*d/span
    cam.data.clip_start=.008;cam.data.clip_end=90
    cam.data.dof.focus_distance=d*S
    cam.data.passepartout_alpha=1.
    return cam
def angle(name,at,deg,elev,dist,span):
    a=radians(deg);b=radians(elev)
    return camera(name,np.array(at)+dist*np.array([cos(a)*cos(b),sin(a)*cos(b),sin(b)]),at,span)
def soft(name,loc,at,energy,size,color,hsize=0):
    m=D.lights.new(name,'AREA');ob=link(name,m,stage);ob.location=Vector3(loc);point(ob,at)
    m.energy=energy;m.size=size*S
    m.shape='RECTANGLE' if hsize else 'DISK'
    if hsize:m.size_y=hsize*S
    m.color=col(color)
    return ob
def cycles(samples=10,gpu=True):
    Sc.render.engine="CYCLES"
    Sc.cycles.device='CPU'
    if gpu:
        try:
            prefs=C.preferences.addons['cycles'].preferences
            prefs.compute_device_type='OPTIX';prefs.refresh_devices()
            for d in prefs.devices:d.use=d.type=='OPTIX'
            if any(d.use for d in prefs.devices):Sc.cycles.device='GPU'
        except Exception as err:print('GPU disabled',err)
    Sc.render.resolution_x=1260;Sc.render.resolution_y=840;Sc.render.resolution_percentage=100
    Sc.render.image_settings.file_format='PNG'
    Sc.render.image_settings.color_mode='RGB';Sc.render.image_settings.compression=18
    Sc.render.fps=30
    Sc.cycles.samples=samples;Sc.cycles.use_denoising=True
    Sc.cycles.denoiser='OPENIMAGEDENOISE'
    Sc.cycles.denoising_input_passes='RGB_ALBEDO_NORMAL'
    Sc.cycles.max_bounces=7;Sc.cycles.diffuse_bounces=2;Sc.cycles.glossy_bounces=3
    Sc.cycles.transmission_bounces=5;Sc.cycles.transparent_max_bounces=8
    Sc.cycles.sample_clamp_indirect=6.0
    Sc.cycles.use_adaptive_sampling=True;Sc.cycles.adaptive_threshold=.02
    Sc.cycles.pixel_filter_type='BLACKMAN_HARRIS'
    Sc.cycles.filter_width=1.42
    Sc.view_settings.view_transform='AgX'
    Sc.view_settings.look='AgX - Medium High Contrast'
    Sc.view_settings.exposure=-.5
def studio():
    w=Sc.world or D.worlds.new('Daylight');Sc.world=w
    make,wire=nodeset(w)
    bg=make('ShaderNodeBackground',0,0);out=make('ShaderNodeOutputWorld',220,0);wire(bg.outputs[0],out.inputs[0])
    bg.inputs[0].default_value=rgba('E6F5FF')
    bg.inputs[1].default_value=.445
    # camera-only horizon matched to the far stage
    path=make('ShaderNodeLightPath',-298,-215)
    cool=make('ShaderNodeBackground',-53,-115)
    skyval=(.395,.565,.526,1.)
    cool.inputs[0].default_value=skyval
    joint=make('ShaderNodeMixShader',393,-33)
    wire(path.outputs['Is Camera Ray'],joint.inputs[0])
    wire(bg.outputs[0],joint.inputs[1]);wire(cool.outputs[0],joint.inputs[2]);wire(joint.outputs[0],out.inputs[0])
    m=material('Celadon   ·   窗边','94B4AB',.85,spec=.15)
    n=m.node_tree.nodes;ln=m.node_tree.links.new
    g=n.new('ShaderNodeNewGeometry');g.location=(-790,390)
    length=n.new('ShaderNodeVectorMath');length.operation='LENGTH';length.location=(-570,390);ln(g.outputs[0],length.inputs[0])
    fade=n.new('ShaderNodeMapRange');fade.location=(-360,441);fade.interpolation_type='SMOOTHSTEP'
    ln(length.outputs['Value'],fade.inputs[0]);fade.inputs[1].default_value=.61;fade.inputs[2].default_value=4.95
    sky=n.new('ShaderNodeEmission');sky.location=(34,438);sky.inputs[0].default_value=skyval
    comb=n.new('ShaderNodeMixShader');comb.location=(530,345)
    ln(fade.outputs[0],comb.inputs[0]);ln(n.get('Principled BSDF').outputs[0],comb.inputs[1]);ln(sky.outputs[0],comb.inputs[2])
    out=n.get('Material Output');out.location=(812,316);ln(comb.outputs[0],out.inputs[0])
    ground=geom('Quiet floor',[[-7000,-7000,0],[7000,-7000,0],[7000,7000,0],[-7000,7000,0]],[[0,1,2,3]],m,stage)
    # Wide warm source to one side of the animal, with a smaller back source
    # to catch the distal hair. No emission in the coat materials.
    soft('Soft window',(145,113,177),(13,0,48),39,160,'FFE1B8',108)
    soft('High sky',(-57,34,260),(0,0,27),31,170,'DAEEFF')
    soft('Garden bounce',(-193,144,132),(0,0,46),21,152,'FAEEE0')
    soft('Late sun',(153,-147,153),(0,0,51),219,35,'FFD093',59)
    soft('Curtain sparks',(-79,-152,125),(0,0,53),52,50,'FFE1B1',63)
    soft('Silk bounce',(-83.,136.,98.),(39.,0.,79.),16.4,98.,'FFE8D1',127)
    soft('Eye spark',(42.,183.,167.),(33.,0.,81.),7.3,13.,'FFF6EC')
    soft('Pearl',(-125.,-82.,132.),(31.,0.,84.),4.3,9.,'FFF8E4')
    # contrast flag to give a gentle gradation to the far floor
    return ground
def save_render(n,w=1050,h=810,s=10):
    Sc.render.resolution_x=w;Sc.render.resolution_y=h;Sc.cycles.samples=s
    Sc.render.filepath=str(DIR/'Tests'/(n+'.png'))
    print('PHOTO',n,flush=True);B.ops.render.render(write_still=True)
