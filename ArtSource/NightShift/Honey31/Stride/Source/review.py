"""Camera tools for an already built Miel. This file never builds or resets the rig."""
import bpy as B, math
from math import cos,sin,radians
from mathutils import Vector
D=B.data;C=B.context
def camera(title,col,parent):
    data=D.cameras.new(title)
    ob=D.objects.new(title,data)
    col.objects.link(ob)
    data.passepartout_alpha=1.
    data.sensor_fit='HORIZONTAL'
    data.clip_start=.005;data.clip_end=140.
    if parent:ob.parent=parent
    return ob
def pose(look,yaw,pitch,d):
    a=radians(yaw);b=radians(pitch)
    ray=.01*d*Vector((cos(a)*cos(b),sin(a)*cos(b),sin(b)))
    return .01*Vector(look)+ray,(-ray).to_track_quat('-Z','Y')
def tail_lens(arm,angles):
    """Track the character root without inheriting each flick of the tail.
    Smart end caps and a slow arc give the silhouette time to read.
    """
    ob=camera("D   |   尾巴近景   /   Plume",angles,arm)
    ob.rotation_mode='QUATERNION'
    ob.data.lens=36.*312./114.8
    ob.data.dof.use_dof=True
    ob.data.dof.aperture_fstop=6.6
    ob.data.dof.focus_distance=3.048
    last=None
    for i in range(1,355):
        t=min(1.,max(0.,(i-1.)/92.))
        f=t*t*(3-2*t)
        centre=(-52.-5.5*f,0.,53.36)
        ob.location,q=pose(centre,141.5-43.6*f,13.33-7.18*f,312.)
        if last and q.dot(last)<0.:q.negate()
        last=q.copy()
        ob.rotation_quaternion=q
        ob.keyframe_insert('location',frame=i,group='Mount')
        ob.keyframe_insert('rotation_quaternion',frame=i,group='Mount')
    ob.animation_data.action.name='D   |   Macro dolly'
    for fc in ob.animation_data.action.layers[0].strips[0].channelbags[0].fcurves:
        for k in fc.keyframe_points:k.interpolation='LINEAR'
    return ob
def library_lens(arm,angles):
    ob=camera('E   |   原地动作   /   In place',angles,arm)
    ob.rotation_mode='QUATERNION'
    ob.location,ob.rotation_quaternion=pose((-12.,0.,49.8),102.,10.,483.)
    ob.data.lens=36.*483./249.
    return ob
def preview_group(frequency=6):
    t=D.node_groups.new('Preview   ·   视口简化毛发','GeometryNodeTree')
    t.interface.new_socket(name='Geometry',in_out='INPUT',socket_type='NodeSocketGeometry')
    step=t.interface.new_socket(name='Stride',in_out='INPUT',socket_type='NodeSocketInt')
    step.default_value=frequency;step.min_value=1;step.max_value=20
    t.interface.new_socket(name='Geometry',in_out='OUTPUT',socket_type='NodeSocketGeometry')
    def mk(tp,x,y,label=None):
        ob=t.nodes.new(tp);ob.location=x,y
        if label:ob.label=label
        return ob
    wire=t.links.new
    inlet=mk('NodeGroupInput',-604,80)
    outlet=mk('NodeGroupOutput',488,170)
    idx=mk('GeometryNodeInputIndex',-591,-112)
    rem=mk('FunctionNodeIntegerMath',-396,-25,'Keep one in N')
    rem.operation='MODULO'
    wire(idx.outputs[0],rem.inputs[0]);wire(inlet.outputs[1],rem.inputs[1])
    delete=mk('GeometryNodeDeleteGeometry',-160,202,'Viewport only')
    delete.domain='CURVE'
    wire(inlet.outputs[0],delete.inputs[0]);wire(rem.outputs[0],delete.inputs[1])
    sigma=mk('ShaderNodeMath',-168,-192,'Compensate density')
    sigma.operation='POWER';sigma.inputs[1].default_value=.41
    wire(inlet.outputs[1],sigma.inputs[0])
    rad=mk('GeometryNodeInputRadius',-170,-94)
    mult=mk('ShaderNodeMath',46,-12)
    mult.operation='MULTIPLY'
    wire(rad.outputs[0],mult.inputs[0]);wire(sigma.outputs[0],mult.inputs[1])
    put=mk('GeometryNodeSetCurveRadius',264,184)
    wire(delete.outputs[0],put.inputs[0]);wire(mult.outputs[0],put.inputs['Radius'])
    wire(put.outputs[0],outlet.inputs[0])
    return t,step.identifier
def simplify():
    g,id=preview_group()
    for ob in D.objects:
        if ob.type!='CURVES':continue
        # Only used for viewport playback. F12 and animation renders see 100%.
        m=ob.modifiers.new('Preview   /   仅视口','NODES')
        m.node_group=g
        getattr(m.properties.inputs,id).value=4 if 'Tail' in ob.name else 8 if 'Coat' in ob.name else 6
        m.show_render=False;m.show_expanded=False
        ob.modifiers.move(len(ob.modifiers)-1,0)
def screen_setup(sc,arm,shot,check):
    for o in D.objects:
        if o.type=='CURVES':
            o.color=(*((.78,.465,.227) if 'Ear' not in o.name else (.659,.328,.143)),1.)
            if 'Tail' in o.name:o.color=(.892,.567,.288,1.)
            if 'Head' in o.name or 'Jaw' in o.name:o.color=(.872,.548,.281,1.)
        elif o.active_material:
            o.color=o.active_material.diffuse_color
            if o.name in ('Head','Coat','Jaw','Tail'):o.color=(.693,.339,.154,1.)
            if o.active_material.name.startswith('Glass'):o.color=(.045,.014,.008,1.)
    t=C.evaluated_depsgraph_get()
    p=arm.evaluated_get(t).matrix_world.translation.copy()+Vector((-.087,.0,.51))
    for win in D.screens:
        for a in win.areas:
            if a.type=='VIEW_3D':
                area=a.spaces.active
                if not area.region_3d:continue
                region=area.region_3d
                region.view_location=p
                region.view_distance=2.8
                region.view_rotation=shot.rotation_quaternion
                region.view_perspective='PERSP'
                area.clip_start=.009;area.clip_end=308.
                if win.name not in ('Layout','Animation','Modeling'):continue
                area.overlay.show_overlays=False
                area.show_gizmo=False
                area.shading.type='SOLID'
                area.shading.light='STUDIO';area.shading.studio_light='paint.sl'
                area.shading.color_type='OBJECT'
                area.shading.background_type='WORLD'
                area.shading.show_cavity=False
                area.shading.show_object_outline=False
                area.shading.show_specular_highlight=True
                area.shading.show_shadows=True
                area.shading.shadow_intensity=.128
                if win.name=='Animation' and a.width>700: # volume/action close-up
                    area.use_local_camera=True;area.camera=check
                    region.view_perspective='CAMERA'
                    region.view_camera_zoom=19.
                elif win.name=='Modeling':continue
                else:
                    area.use_local_camera=False
                    area.camera=shot
                    region.view_perspective='CAMERA'
                    region.view_camera_zoom=14. if win.name=='Layout' else 18.
            if a.type=='DOPESHEET_EDITOR' and win.name=='Animation':
                area=a.spaces.active
                if area.mode!='TIMELINE':
                    area.mode='ACTION'
                    area.show_region_ui=False
    for o in sc.objects:o.select_set(False)
    C.view_layer.objects.active=arm;arm.select_set(True)
def note(name,text):
    t=D.texts.get(name) or D.texts.new(name)
    t.clear();t.write(text)
    for scr in D.screens:
        if scr.name=='Scripting':
            for area in scr.areas:
                if area.type=='TEXT_EDITOR':
                    space=area.spaces.active;space.text=t
                    space.show_line_numbers=False
                    space.show_word_wrap=True;space.top=0
    t.cursor_set(0,character=0)
    return t
def packed_preview(path):
    if not path.is_file():return None
    image=D.images.load(str(path))
    image.name='Miel    /    追逐与回望'
    image.pack()
    image.filepath='//Render/'+path.name
    for scr in D.screens:
        for area in scr.areas:
            if scr.name=='Rendering' and area.type=='IMAGE_EDITOR':
                area.spaces.active.image=image
                area.spaces.active.show_region_ui=False
                area.spaces.active.show_region_toolbar=False
                region=next(r for r in area.regions if r.type=='WINDOW')
                with C.temp_override(window=C.window,screen=scr,area=area,region=region):
                    if B.ops.image.view_zoom_ratio.poll():
                        B.ops.image.view_zoom_ratio(ratio=.3125)
    return image

def preview_clip(a,image):
    if not image.exists():return
    with C.temp_override(id=a):
        result=B.ops.ed.lib_id_load_custom_preview(filepath=str(image))
        assert 'FINISHED' in result
    print('Preview',a.name,tuple(a.preview.image_size),flush=True)
def pose_library(root,rig,thumbs):
    import json
    jsonpath=root/'Source'/'poses.json'
    if not jsonpath.exists():return
    by_name=json.loads(jsonpath.read_text(encoding='utf-8'))
    for i,(title,data) in enumerate(by_name.items()):
        from layers import channels
        for chan,joint,prop,_ in channels():
            data['pose.bones["'+joint+'"]["'+prop+'"]']=[0.]
        a=D.actions.new(title);a.use_fake_user=True
        slot=a.slots.new('OBJECT',rig.name)
        bag=a.layers.new('Pose').strips.new(type='KEYFRAME').channelbag(slot,ensure=True)
        for path,arr in data.items():
            assert rig.path_resolve(path) is not None
            bone=path.split('"')[1]
            for channel,value in enumerate(arr):
                fc=bag.fcurves.new(path,index=channel,group_name=bone)
                kp=fc.keyframe_points.insert(1.,value)
                kp.interpolation='CONSTANT';fc.update()
        a.asset_mark()
        a.asset_data.description='双姿态图的单帧原始姿势。只含骨骼。'
        if thumbs:preview_clip(a,root.parent/'tmp'/'icons'/f'pose_{i}.png')

def clean_sight_line(cam,rig):
    # Follow the same game boom and 75-degree lens. Move to the side in time
    # to keep the deck of the keyboard from running through the waiting face.
    def ramp(t,a,b):
        u=min(1.,max(0.,(t-a)/(b-a)))
        return u*u*(3.-2.*u)
    def tracks(o):
        curves=o.animation_data.action.layers[0].strips[0].channelbags[0].fcurves
        return {(fc.data_path,fc.array_index):fc for fc in curves}
    orig=tracks(cam)
    lens=tracks(cam.data)
    arm=tracks(rig)
    sheet=[]
    prev=None
    for j in range(1,355):
        t=j-1.
        prior=ramp(t,62.,228.)
        d_old=748.+105.*prior
        pos=Vector([orig['location',i].evaluate(j)*100. for i in range(3)])
        px=arm['location',0].evaluate(j)*100.
        forward=Vector((px-pos.x,-pos.y,0.))
        gap=forward.length-d_old*cos(radians(25.+prior*9.))
        angle=math.atan2(-forward.y,-forward.x)
        board=ramp(t,37.,119.)
        d=748.+105.*board
        f=ramp(t,32.,115.)*(1.-ramp(t,158.,243.))
        angle=angle*(1.-f)+radians(119.-3.72*ramp(t,103.,165.))*f
        forward=Vector((-cos(angle),-sin(angle),0.))
        pivot=Vector((px,0.,98.))-forward*gap
        pitch=radians(25.+board*9.)
        eye=pivot-forward*(d*cos(pitch))+Vector((0.,0.,d*sin(pitch)))
        target=pivot+forward*min(158.,(gap+69.)*.38)+Vector((0.,0.,board*4.))
        q=(target-eye).to_track_quat('-Z','Y')
        if prev and prev.dot(q)<0.:q.negate()
        prev=q.copy()
        sheet.append((eye*.01,q,(target-eye).length*.01))
    def update(curve,vals):
        assert len(curve.keyframe_points)==len(vals)
        for kp,v in zip(curve.keyframe_points,vals):kp.co.y=v
        curve.update()
    for x in range(3):update(orig['location',x],[l[x] for l,r,d in sheet])
    for x in range(4):update(orig['rotation_quaternion',x],[r[x] for l,r,d in sheet])
    update(lens['dof.focus_distance',0],[d for l,r,d in sheet])
    cam.update_tag();cam.data.update_tag()
