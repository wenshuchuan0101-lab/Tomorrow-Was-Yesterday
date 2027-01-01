"""Miel  ·  Paper meadow.  Blender lighting and gait test, never for runtime.
This script is a factory-startup builder, not a script to run inside a working file.
Source materials and actions stay in the sibling Miel-Stride.blend.
"""
import sys
from pathlib import Path
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
from motion import *
import review,desk
from desk import box,roundrect,stroke,place,mesh,colour,section,mkmat,rot
import random
tmp=here.parent/'tmp'
libfile=(tmp/'refine' if 'refined' in sys.argv else here.parent.parent)/'Miel-Stride.blend'
def object_named(co,tag):
    return next(o for o in co.all_objects if o.name.startswith(tag))
def hero():
    for c in list(D.collections)[::-1]:
        D.collections.remove(c,do_unlink=True)
    with D.libraries.load(str(libfile),link=True,relative=True) as (src,dest):
        dest.collections=[k for k in src.collections if k.startswith('Miel  |')][:1]
    linked=dest.collections[0]
    Sc.collection.children.link(linked)
    C.view_layer.update()
    col=linked.override_hierarchy_create(Sc,C.view_layer,do_fully_editable=True)
    if Sc.collection.children.get(linked.name)==linked:Sc.collection.children.unlink(linked)
    elif any(c==linked for c in Sc.collection.children):Sc.collection.children.unlink(linked)
    C.view_layer.update()
    arm=next(o for o in col.all_objects if o.type=='ARMATURE')
    assert arm.library is None and arm.override_library
    print('Override',col,arm,len(col.all_objects),[(c.name,str(c.library)) for c in Sc.collection.children],flush=True)
    for name in ['Coat','Socket   ·   Coat','Tail','Miel']:
        ob=object_named(col,name)
        if ob.type=='MESH' and ob.data.shape_keys:
            k=ob.data.shape_keys
            print('Morphs',ob.name,'keys',len(k.key_blocks),'drivers',[(i.id.name,i.id.library) for v in k.animation_data.drivers[0].driver.variables for i in v.targets])
    for o in col.all_objects:
        if o.type=='CURVES' and 'Coat' in o.name:
            print('GROOM',o.name,'data',o.data.library,'surface',o.data.surface)
    return arm,col

# Speed ramp affects the entire exposure, the spatial path and the rig together.
# The chase is gradually allowed to float in slow motion, then returns to
# near playback speed for the transition to trot. All distances are in set cm.
DURATION=261
def clock(t):
    return (t-84.-.52*integral(t,19.,49.)+.52*integral(t,73.,110.)
           -.33*integral(t,193.,234.))
VG=DASH/14.
MATCH=21.82
def advance(u):
    if u<15.5:return VG*u-(VG-RATE)*integral(u,-1.,15.5)
    return (VG-RATE)*7.25+ground_x(u+MATCH)-RATE*MATCH
def travel(t):return np.array((advance(clock(t)),0.,0.))

# Landmarks for a rotary gallop -> diagonal gait. For each pad use one
# final gallop footprint and one first diagonal print. Only the back-right
# paw makes a short stuttering placement in between. A through D functions
# sample the actual ankle, wrist and toe profiles, never interpolate clips
# across two different foot locks.
def footfall(j,u):
    fore=j<2; sg=1 if j%2==0 else -1
    ga=[.0,.148,.601,.448][j]
    ta=[.0,.50,.518,.018][j]
    gstride=(.108 if fore else .103)*14.
    tstride=(.203125 if fore else .202)*16.
    last=ga*14.-(14 if not fore else 0)
    first=18.5+ta*16.-(16. if j in (1,2) else 0.)
    # Start on the exact same footprints as steps(), before any braking.
    gx=(4.31 if fore else -3.92)+(1.15 if fore else .76)*(-1 if (sg>0)==fore else 1)
    tx=1.72 if fore else -2.36
    gy=sg*(-2.35 if fore else 1.08)
    ty=sg*(-1.42 if fore else .34)
    path=[(last,gstride,last*VG+gx,gy)]
    if j==3:path.append((6.29,1.69,advance(6.29)-4.46,-1.47))
    path.append((first,tstride,advance(16.)+(first-16.)*RATE+tx,ty))
    if u<last-gstride:return steps(u,'bound')[feet[j]]
    if u>=first+tstride:return steps(u+MATCH,'brake',7.68)[feet[j]]
    for k,(a,da,xa,ya) in enumerate(path):
        if u<=a+da:return ((xa-advance(u),ya,0.),0.,0.,0.,0.)
        b,db,xb,yb=path[k+1]
        if j==1:db-=1.18
        if u>=b-db-1.e-5:continue
        h=clip((u-a-da)/(b-db-a-da))
        if j==0:h+=.097*sin(pi*min(1.,h/.81))**1.5
        f=smooth(0.,1.,h)
        weight=clip((b+3.)/25.)
        if j==3 and k==0:weight=.12
        if j==1:weight=.87
        g=steps(ga*14.+gstride+(14.-2.*gstride)*h,'bound')[feet[j]]
        r=steps(ta*16.+tstride+(16.-2.*tstride)*h,'trot')[feet[j]]
        def add(v,b0,len0,s0):
            return v[0][0]-(b0+f*len0-s0)
        ox=pairs(weight,add(g,gx,DASH,VG*(gstride+(14.-2*gstride)*h)),
                        add(r,tx,76.,RATE*(tstride+(16.-2*tstride)*h)))
        oy=pairs(weight,g[0][1]-gy,r[0][1]-ty)
        wav=join(g,r,weight)
        x=pairs(f,xa,xb)-advance(u)+ox
        y=pairs(f,ya,yb)+oy
        z=wav[0][2]
        fac=1.
        if j==1:fac=.63
        if j==3 and k==1:fac=.85
        if j==0:
            y-=2.83*cosbell(h,.31,.28)
        if j==2:
            y+=3.08*cosbell(h,.757,.231)+1.88*cosbell(h,.925,.128)
            x-=5.6*cosbell(h,.748,.25)
        return ((x,y,z*fac),*(y0*fac for y0 in wav[1:]))
    raise ValueError((j,u))

def performance(t):
    u=clock(t)
    # Use the same body and tail motion on both sides of the gait change.
    if u>22.:return roll(u+MATCH)
    r0=steps(u,'bound')
    # Unwrap both tail angles close to one another for the transition.
    amp=.26*sin(.121*t-.139)
    r0['wave']+=amp+.31
    r0['tip']+=1.84*sin(t*.133)+2.35*cosbell(t,61.,19.)
    r0['tipCurl']+=1.47*sin(.15*t-.8)
    r0['range']+=2.83*sin(.11*t)
    r0['yaw']+=4.*cosbell(t,23.,23.)-6.17*cosbell(t,61.,22.)+4.52*cosbell(t,88.,17.)
    r0['eye']+=2.1*cosbell(t,20.,21.)-2.6*cosbell(t,57.,21.)+3.75*cosbell(t,85.,15.)
    r0['tilt']+=2.05*cosbell(t,20.,22.)-1.56*cosbell(t,67.,21.)
    r0['nod']-=5.86*cosbell(t,26.,23.)+3.49*cosbell(t,87.,24.)
    r0['neck']-=2.5*cosbell(t,25.,20.)
    r0['jaw']+=1.39*sin(.13*t)
    r0['earFlick.L']+=4.1*cosbell(t,71.,5.)
    r0['blink']=lookblink(t,78.4)
    if u< -6.5:return breeze(r0)
    r1=roll(u+MATCH)
    r1['wave']+=round((r0['wave']-r1['wave'])/tau)*tau
    r1['caudal']=(0.,r0['caudal'][1],0.,0.)
    a=smooth(1.,18.,u)
    out=blend_pose(r0,r1,a)
    for j,k in enumerate(feet):out[k]=footfall(j,u)
    # Couple the change in contact to the shoulder and haunch shapes, with
    # load transfer happening as the shorter fore step catches the chest.
    h=cosbell(u,10.48,3.14)
    out['Absorb.R']=max(out['Absorb.R'],.81*h)
    out['Glide.R']=max(out['Glide.R'],.69*cosbell(u,7.56,3.96))
    out['Drive.L']=max(out['Drive.L'],.62*cosbell(u,11.1,4.36))
    out['Fold.L']=max(out['Fold.L'],.62*cosbell(u,5.1,4.51))
    out['foreHeight']-=h*1.93
    out['shoulder']-=1.61*h
    return breeze(out)
def block(arm):
    a=bake(arm,('11  |  Catch the sun   ·   追光',DURATION,False,performance,
            'A moving, time-ramped lighting study for Blender only. All body and foot positions are baked.'),
            travel_fn=travel,dense=True)
    bind_act(arm,a,a.slots[0])
    print('PATH',[(t+1,round(clock(t),2),round(travel(t)[0],2)) for t in [0,24,50,63,82,98,116,127,146,173,189,202,228,261]])
    Sc.frame_start=1;Sc.frame_end=DURATION+1
    Sc.sync_mode='FRAME_DROP'
    Sc.render.fps=30;Sc.render.fps_base=1.
    Sc.frame_set(1)
def main():
    arm,col=hero()
    block(arm)
    cycles(48,False)
    Sc.name="03    |    追光    ·    窗边试镜"
    if 'block' not in sys.argv:location(arm,col)
    Sc.render.resolution_percentage=100
    Sc.render.resolution_x=1920
    Sc.render.resolution_y=1080
    Sc.render.use_motion_blur=True
    Sc.render.motion_blur_shutter=.21
    Sc.frame_set(236)
    cam=Sc.camera
    for ob in Sc.objects:
        ob.select_set(False)
        if ob.type=='LIGHT' or ob.display_type=='WIRE':
            ob.hide_set(True)
        if not ob.override_library and ob.type=='MESH' and ob.active_material:
            ob.color=ob.active_material.diffuse_color
    C.view_layer.objects.active=arm
    arm.select_set(True)
    for screen in (D.screens if cam else []):
        for a in screen.areas:
            if a.type!='VIEW_3D':continue
            panel=a.spaces.active
            panel.clip_start=.008;panel.clip_end=158.
            panel.overlay.show_overlays=False
            panel.shading.type='SOLID';panel.shading.light='STUDIO'
            panel.shading.color_type='OBJECT';panel.shading.studio_light='paint.sl'
            panel.shading.show_cavity=False;panel.shading.show_object_outline=False
            panel.shading.show_shadows=True;panel.shading.shadow_intensity=.12
            panel.show_gizmo=False
            reg=panel.region_3d
            reg.view_location=Vector((3.68,.0,.462))
            reg.view_distance=2.85
            reg.view_rotation=cam.rotation_quaternion
            if screen.name in {'Layout','Animation','Rendering'}:
                panel.use_local_camera=False
                panel.camera=cam
                reg.view_perspective='CAMERA';reg.view_camera_zoom=13.
    review.note('00   |   窗边试拍',"""实习生007   /   金毛幼犬 Miel   /   窗边追光

这是 262 帧连续镜头。摄影机沿着小狗的左侧从正面跟到背后。播放器和源文件一致，均有一次随跑姿放慢的变速。

第 1 帧从笔记本的一端跑来，第 96 帧看伸展。
第 118 至 137 帧从追赶的四拍过渡到对角小跑。
第 156 帧从背后看尾毛和抬起的右后爪。第 205 帧听到动静，第 236 帧回望，抬起左前爪。

保持本文件和 Miel-Stride.blend 在同一文件夹。小狗只链接一次。
这条试镜有自己的镜头、脚步和路径，单独的游戏动作保留在 Miel-Stride.blend 里。
视口用稀疏毛发提高播放速度。F12 渲染完整毛发。完整的成片见 Render/Stride/Miel-Light.mp4。
纸花、纸页、草地和窗光仅供 Blender 试拍。""")
    Sc.view_settings.view_transform='AgX'
    Sc.view_settings.look='AgX - Medium High Contrast'
    Sc.render.filepath='//Render/Stride/Window_'
    C.preferences.filepaths.save_version=0
    file=libfile.with_name('Miel-Light.blend') if 'final' in sys.argv else tmp/'sun.blend'
    B.ops.wm.save_as_mainfile(filepath=str(file),relative_remap=True,compress=True)
def lens(t):
    x,y,z=travel(t)
    a=K(t,0,8.3,21,14.7,43,25.9,73,53.2,100,94.7,128,134.5,164,165.3,187,162.9,220,148.7,261,134.8)
    elevation=K(t,0,2.67,35,1.81,61,1.19,111,1.98,157,4.31,190,6.7,226,3.16,261,2.27)
    length=K(t,0,547.,52,401.,91,373.,145,416.,188,437.,261,384.)
    width=K(t,0,337.,27,236.,51,224.,74,232.,97,249.,132,251.,166,248.,192,243.,219,237.,261,207.)
    dx=K(t,0,11.,45,14.,83,13.2,126,11.7,163,9.8,212,5.,261,1.3)
    dy=K(t,0,-2.,39,-2.,77,0.,168,0.,195,0.,231,3.,261,4.5)
    h=K(t,0,43.,36,44.,75,44.5,128,44.3,174,46.,204,47.3,236,49.5,261,48.3)
    loc,q=review.pose((x+dx,dy,h),a,elevation,length)
    focus=K(t,0,-38.,34,-30.,60,-25.,94,-8.,139,3.,171,7.,198,10.,225,-13.,261,-11.)
    stop=K(t,0,.718,60,.633,100,.66,163,.683,202,.738,238,.835,261,.981)
    if 'prelock' not in sys.argv:
        # During a back view the plumed tail moves 70-90 cm nearer the lens
        # than the neck. A motivated rack moves toward the fur, then back to
        # the eyes when the puppy looks over her shoulder.
        focus=K(t,0,-38.,34,-30.,60,-25.,94,-8.,110,-10.,123,-24.,142,-38.,163,-46.,176,-44.,190,-39.,203,-31.,220,-13.,239,-9.,261,-9.)
        stop=K(t,0,.726,60,.674,94,.79,122,1.17,146,1.68,169,1.84,188,1.62,205,1.38,219,1.12,241,1.045,261,1.11)
    return loc,q,36.*length/width,.01*(length+focus),stop
def set_camera(parent):
    cam=review.camera('L   |   追光',parent,None)
    cam.rotation_mode='QUATERNION'
    cam.data.dof.use_dof=True
    cam.data.dof.aperture_blades=9
    cam.data.dof.aperture_ratio=1.02
    times=np.arange(0.,DURATION+.01,.25)
    frames=times+1.
    pts=[lens(t) for t in times]
    v=np.array([p[0] for p in pts]);q=quats(np.array([p[1] for p in pts]))
    a,sl,bag=new_act(cam,'Through the petals   /   运镜')
    for i in range(3):fcurve(bag,frames,v[:,i],'location','Camera',i)
    for i in range(4):fcurve(bag,frames,q[:,i],'rotation_quaternion','Camera',i)
    bind_act(cam,a,sl)
    a=D.actions.new('Pull focus   /   焦点')
    sl=a.slots.new('CAMERA',cam.data.name)
    bag=a.layers.new('Optics').strips.new(type='KEYFRAME').channelbag(sl,ensure=True)
    for j,k in enumerate(['lens','dof.focus_distance','dof.aperture_fstop']):
        fcurve(bag,frames,[p[j+2] for p in pts],k,'Optics')
    bind_act(cam.data,a,sl)
    Sc.camera=cam
    for i,m in [(1,'晨光'),(35,'飞奔'),(76,'浮空'),(101,'掠过'),(118,'换步'),(151,'跟着她'),(184,'慢下来'),(205,'听见你'),(229,'回头'),(253,'等你')]:
        Sc.timeline_markers.new(m,frame=i)
    return cam
def location(arm,col):
    import meadow
    room=meadow.set_up(Sc)
    meadow.breathe(room);meadow.on_air(room)
    cam=set_camera(room)
    Sc.view_settings.exposure=-.80
    C.view_layer.update()
if __name__=='__main__':main()
