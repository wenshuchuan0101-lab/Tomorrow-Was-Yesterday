"""A single pose-library audition, loaded into a disposable copy of the studio.
All characters use the saved actions. Only the stand and camera travel.
Run one take per background instance. This script never writes to the .blend.
"""
import bpy as B,sys,math,time
import numpy as np
from pathlib import Path
from mathutils import Vector
from math import sin,cos,pi,tau,radians
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Source'))
import review,take,desk
C=B.context;D=B.data;S=C.scene
take.setup()
id=take.opt('act',1)
lib={int(a.name[:2]):a for a in D.actions if a.name[:2].isdigit()}
action=lib[id]
if 'muscles' in take.args or 'raw' in take.args:
    import surfaces
    surfaces.layer_view('base' if 'raw' in take.args else 'demo')
duration=action['Period_frames']
n=duration+(not action.use_cyclic)
print('STUDY',id,action.name,'frames',n,flush=True)
rig=next(o for o in S.objects if o.type=='ARMATURE')
assert rig.parent is None
camera=next(o for o in S.objects if o.type=='CAMERA' and o.name.startswith('E   |'))
camera.parent=None
camera.rotation_mode='QUATERNION'
S.camera=camera;S.frame_set(1)
trk=next(o for o in D.objects if o.name.startswith('Press   /'))
base=next(c for c in D.collections if c.name.startswith('Ctrl   /'))
base.hide_render=id not in [7,8,9]
if id in (1,2,10):
    for o in S.objects:
        if o.name.startswith('Mullion '):o.hide_render=True
master=lib[0]
def tracks(act):
    fs=act.layers[0].strips[0].channelbags[0].fcurves
    return [next(c for c in fs if c.data_path=='location' and c.array_index==i) for i in range(3)]
mx=tracks(master)
press=tracks(trk.animation_data.action)
trk.animation_data.action=None
def read(fr,curves):
    return 100.*Vector([f.evaluate(fr) for f in curves])
def setrig():
    rig.animation_data.action=action
    rig.animation_data.action_slot=action.slots[0]
    part=D.collections.new('Study '+str(id))
    S.collection.children.link(part)
    desk.part=part
    carriage=desk.place('Translation',None)
    rig.parent=carriage
    S.frame_start=1;S.frame_end=n
    return carriage
carriage=setrig()
def stepped(x,a,b):
    t=max(0.,min(1.,(x-a)/(b-a)))
    return t*t*(3.-2.*t)
def draw(o,name,frame):
    o.keyframe_insert(name,frame=frame,group='Dolly')
def stage2(number):
    # Tiny repeating marks on a matte paper path. The marks and camera
    # translate by exactly one stride relative to each other.
    span=76. if number==1 else 160. if number==2 and 'legacy' not in take.args else 96. if number==2 else 76.
    lead=0 if number!=3 else 304.
    m=desk.mkmat('Deck strip','DADFC6',.61,spec=.21)
    tag=desk.mkmat('Pale gold','C0C9A5',.56,spec=.19)
    for z in (-39.3,39.3):
        desk.box('Rule',(lead, z-.74, .022),(1700.,.64,.039),tag,edge=.018)
        desk.box('Rule',(lead, z+.71, .022),(1700.,.32,.039),tag,edge=.017)
    for j in range(-8,10):
        a=span*j+lead
        for s in (-1.,1.):
            desk.box('Measure',(a,s*34.46,.022),(.427,5.,.034),m,edge=.012)
            for t in (-2,-1,1,2):
                desk.box('Tick',(a+t*2.83,s*36.03,.022),(.3,1.86,.034),m,edge=.012)
        desk.box('Kiss',(a,0,.012),(.144,34.,.012),tag,edge=0)
if id in (1,2,3):stage2(id)
def skiff():
    S.objects['Quiet floor'].hide_render=True
    foam=desk.mkmat('Water','5AB7B5',.225,spec=.485,glaze=.25)
    p=next(x for x in foam.node_tree.nodes if x.type=='BSDF_PRINCIPLED')
    p.inputs['IOR'].default_value=1.336
    p.inputs['Coat Roughness'].default_value=.128
    # Two pairs of quadrature shape keys give moving ripples with identical
    # values and velocities at the beginning and end of a 96-frame cycle.
    g=np.linspace(-1.,1.,193)
    g=g*395.+3900.*g**7
    xx,yy=np.meshgrid(g,g);x=xx.ravel();y=yy.ravel()
    w=len(g);ii=np.arange(w*w).reshape(w,w)[:-1,:-1].ravel()
    quads=np.stack([ii,ii+1,ii+1+w,ii+w],axis=1)
    z=-9.06+.22*np.sin(x*.26+np.sin(y*.23))+.18*np.cos(x*.14-y*.15)
    pts=np.stack([x,y,z],axis=1)
    ocean=desk.mesh('Shallows',pts,quads.tolist(),foam,smooth=True)
    ocean.shape_key_add(name='Calm')
    r=np.hypot(.68*x,y)
    forms=[(.494,.081*x+.144*y+.632*np.sin(x*.097-.142*y),2),
           (.812,.066*y-.044*x+np.sin(.044*y+.037*x),1),
           (1.16*np.exp(-((r-71.)*.029)**2),-.242*r-.04*x,3)]
    for j,(amp,f,freq) in enumerate(forms):
        for k,q in enumerate((np.cos(f),np.sin(f))):
            a=ocean.shape_key_add(name='Current %d.%d'%(j,k))
            a.slider_min=-1.;a.slider_max=1.
            coords=pts.copy();coords[:,2]+=q*amp
            a.data.foreach_set('co',np.asarray(coords*.01,dtype='f').ravel())
            for t in range(-1,duration+2,1):
                a.value=cos(t*tau*freq/duration-k*pi*.5)
                a.keyframe_insert('value',frame=t+1)
    web=desk.mkmat('Vellum','FFF0D2',.521,spec=.224,bump=.08)
    verso=desk.mkmat('Apricot','F3A25C',.55,spec=.25,bump=.043)
    paper=desk.mkmat('Cream','FFF9DD',.566,spec=.222,bump=.064)
    coral=desk.mkmat('Folds','DF6350',.52,spec=.23)
    ink=desk.mkmat('Inlay','305F62',.49,spec=.27)
    def fold(pts,mat,flipped=False):
        face=list(range(len(pts)))
        ob=desk.mesh('Fold',pts,[face[::-1] if flipped else face],mat,parent=carriage)
        mo=ob.modifiers.new('Folded paper','SOLIDIFY');mo.thickness=.0026;mo.offset=-1.
        mo=ob.modifiers.new('Paper edge','BEVEL');mo.width=.00095;mo.segments=2
    deck=[(-81.,0.,0.),(-58.,-35.,0.),(58.,-35.,0.),(81.,0.,0.),(58.,35.,0.),(-58.,35.,0.)]
    fold(deck,paper)
    # The bow and stern are folded wings. A shallow crease under the paws
    # anchors the boat to the water, leaving the puppy's feet visible above it.
    for s in (-1,1):
        L=(-58.,s*35.,0.);R=(58.,s*35.,0.);O=(0.,s*40.,4.)
        u=(-55.,s*22.,-18.);v=(55.,s*22.,-18.)
        fold([L,R,O],paper,s>0)
        fold([L,u,O],web,s>0)
        fold([O,u,v],paper,s>0)
        fold([R,O,v],web,s>0)
        for k in (-1,1):
            p=(k*108.,0.,31.5);q=(k*81.,0.,0.);d=(k*53.,0.,-19.)
            low=(55.*k,s*22.,-18.);pt=(k*58.,s*35.,0.)
            invert=s*k<0
            fold([q,pt,p],web,invert)
            fold([pt,low,p],verso,invert)
            fold([low,d,p],paper,invert)
            ridge=(k*65.,s*16.,8.6)
            fold([p,ridge,pt],paper,invert)
            fold([p,(k*76.,s*19.,16.92),pt],coral if k==1 else ink,invert)
            # crisp secondary fold running from waist to prow
            top=(k*108.55,.1*s,32.)
            inr=(k*52.,s*35.46,8.)
            fold([O,top,inr],paper,invert)
            fold([O,pt,inr],verso,invert)
            fold([pt,top,inr],web,invert)
            fold([O,(k*37.,s*38.9,8.11),(k*47.,s*37.1,5.75)],coral if k==1 else ink,invert)
    fold([(-55.,22.,-18.),(55.,22.,-18.),(55.,-22.,-18.),(-55.,-22.,-18.)],paper)
if id==10:skiff()

# Lens is chosen for the action. Normally the entire outline, stance and
# tail must be in the gate. The caller's portrait is a deliberate close shot.
def eyeline(t):
    pts={
        1:(-8.,50.,151.,10.,245.),
        2:(-12.2,49.7,67.5,7.64,241.),
        3:(-9.,43.6,30.,10.,248.),
        4:(.9,47.3,9.3,9.16,230.),
        5:(-4.,49.1,135.,7.43,239.),
        6:(23.6,74.4,25.6,5.32,136.),
        7:(-7.,76.,108.,10.,361.),
        8:(-11.,80.,79.2,8.67,343.),
        9:(-8.2,60.5,118.,10.1,247.),
        10:(-2.,36.,61.33,14.72,262.7)
    }
    x,z,yaw,elev,width=pts[id]
    if 'side' in take.args:x,z,yaw,elev,width=(-9.,46.5,92.,4.5,225.)
    if 'readback' in take.args:x,z,yaw,elev,width=(-4.,44.,-159.,8.42,217.)
    if 'front' in take.args:x,z,yaw,elev,width=(-1.,45.5,6.,5.27,217.)
    delta=Vector((0.,0.,0.))
    pressframe=1.
    if id==1:delta.x=t*76./16.
    if id==2:delta.x=t*(96. if 'legacy' in take.args else 160.)/14.
    if id==3:delta.x=read(t+65.,mx).x
    if id==5:
        yaw+=6.07*sin(t*tau/duration)
    if id==6:
        z+=2.*sin(pi*t/11.)**2
    if id in (7,8):
        pressframe=t+(190. if id==7 else 205.)
        delta=read(pressframe,mx)
        x+=((read(211.,mx).x-delta.x)*.59 if id==7 else 0.)
        z+=4.8*sin(t*pi/duration)
    if id==9:
        delta=read(250.,mx)
        pressframe=250.
    if id==10:
        a=t*tau/duration
        delta.z=.81*sin(a*2.-.3)+.49*cos(a-.81)
        # Counter-motion already present in the baked Boat action.
        carriage.rotation_euler=(radians(-3.73*sin(a+.813)),radians(2.31*cos(a*2.-.2)),radians(-1.28*sin(a+.93)))
        draw(carriage,'rotation_euler',t+1.)
    carriage.location=.01*delta
    draw(carriage,'location',t+1.)
    trk.location=read(pressframe,press)*.01
    draw(trk,'location',t+1.)
    look=(x+delta.x,0.,z)
    distance=446. if id not in (7,8,10) else 596.
    loc,q=review.pose(look,yaw,elev,distance)
    camera.location=loc;camera.rotation_quaternion=q
    draw(camera,'location',t+1.)
    draw(camera,'rotation_quaternion',t+1.)
    camera.data.lens=36.*distance/width
    camera.data.dof.use_dof=True
    camera.data.dof.focus_distance=distance*.01-({3:.18,4:.285,6:.145,10:.125}.get(id,.051))
    camera.data.dof.aperture_fstop=6.66 if id!=6 else 12.8
for t in range(-1,duration+2):eyeline(t)
for obj in (trk,carriage,camera):
    for c in obj.animation_data.action.layers[0].strips[0].channelbags[0].fcurves:
        for k in c.keyframe_points:k.interpolation='LINEAR'
S.frame_set(1)
if 'phases' in take.args:
    import phasemap
    phasemap.write(camera,rig,id,2,duration)
elif 'gates' in take.args:
    obs=['Coat','Head','Ear.L','Ear.R','Tail','Nose','Jaw','Silk   ·   Head','Silk   ·   Coat','Silk   ·   Tail','Silk   ·   Ear.R','Silk   ·   Ear.L']
    gates=[];yrange=[]
    for t in range(1,n+1):
        S.frame_set(t)
        dg=C.evaluated_depsgraph_get()
        q=[]
        for name in obs:
            ob=D.objects[name].evaluated_get(dg)
            data=ob.data.position_data if ob.type=='CURVES' else ob.data.vertices
            a=np.empty(len(data)*3,'f')
            data.foreach_get('vector' if ob.type=='CURVES' else 'co',a)
            m=camera.matrix_world.inverted()@ob.matrix_world
            q.append(a.reshape(-1,3)[::15]@np.array(m.to_3x3()).T+np.array(m.translation))
        v=np.concatenate(q)
        uv=.5+v[:,:2]/(-v[:,2:])*np.array((1.,S.render.resolution_x/S.render.resolution_y))*camera.data.lens/36.
        gates.append(np.r_[uv.min(axis=0),uv.max(axis=0)])
    a=np.array(gates)
    print('GATE',id,n,'min',a[:,:2].min(0).round(4),'max',a[:,2:].max(0).round(4),
          'low',np.argmin(a[:,:2],axis=0)+1,'high',np.argmax(a[:,2:],axis=0)+1,flush=True)
else:
    sampling=take.opt('sub',1)
    n=duration*sampling+(not action.use_cyclic)
    folder=root/take.opt('out','tmp/bank')/('%02d'%id)
    folder.mkdir(exist_ok=True,parents=True)
    if 'best' in take.args:series=[(2,7,32,25,39,6,25,9,19,59)[id-1]]
    elif 'all' in take.args:series=range(1,n+1)
    else:series=take.frames()
    t0=time.perf_counter()
    for f in series:
        assert f>0 and f<=n
        dest=folder/f'f_{f:04d}.png'
        if dest.exists() and 'update' not in take.args:continue
        real=1.+(f-1)/sampling
        S.frame_set(int(real),subframe=real%1.)
        S.render.filepath=str(dest)
        B.ops.render.render(write_still=True)
        if not dest.exists() or dest.stat().st_size<4200:raise RuntimeError(dest)
        if f==1 or f==n or not f%10:print('ACTION',id,f,n,'%.1fs'%(time.perf_counter()-t0),flush=True)
