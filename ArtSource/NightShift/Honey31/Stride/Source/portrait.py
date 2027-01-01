"""Two views of the very same Blender character on one three-dimensional set.
A turntable proof, evaluated in the same file. No photographs, billboards
or post layers. The extra instance lives only for the contact-sheet render.
"""
from action import *
import sys,json
states={}
def remember(arm,title):
    props={}
    for b in arm.pose.bones:
        if b.name=='Root':continue
        prefix='pose.bones["'+b.name+'"]'
        props[prefix+'.location']=list(b.location)
        props[prefix+'.rotation_quaternion']=list(b.rotation_quaternion)
        if b.name in ('Head','Tail.10'):
            for key in ('Blink.L','Blink.R','Drift','Rise'):
                if key not in b:continue
                props[prefix+'["'+key+'"]']=[float(b[key])]
    states[title]=props

def freeze(arm,label,offset,yaw):
    col=new_collection(label)
    C.view_layer.update();dg=C.evaluated_depsgraph_get()
    xform=Matrix.Translation(Vector3(offset))@Matrix.Rotation(radians(yaw),4,'Z')@arm.matrix_world.inverted()
    for o in list(group.all_objects):
        if o.hide_render or o.type not in ('MESH','CURVES'):continue
        ev=o.evaluated_get(dg)
        if o.type=='MESH':
            data=D.meshes.new_from_object(ev,depsgraph=dg)
        else:
            data=ev.data.copy()
            print('POSE',ev.name,len(data.curves),len(data.position_data),flush=True)
        dupe=link(o.name+' | '+label,data,col)
        dupe.matrix_world=xform@ev.matrix_world
    return col
def lighting():
    D.objects['Late sun'].data.energy=105
    D.objects['High sky'].data.energy=30
    D.objects['Curtain sparks'].data.energy=45
    D.objects['Soft window'].data.energy=44
    D.objects['Eye spark'].data.energy=9.
    D.objects['Eye spark'].data.size=.076
    D.objects['Eye spark'].location=Vector3((48.,121.,139.))
    soft('Cream   ·   眼神光',(109.,28.,130.),(-32.,-26.,73.),37.5,62.,'FFD8AD',82.)
    D.objects['Silk bounce'].data.energy=14.6
    # Amber, collimated light passes through an opening, leaving an
    # interrupted diagonal on the stage. Retain darker ambient shadows.
    sun=D.lights.new('Late light','SUN')
    light=link('Late light',sun,stage)
    light.location=Vector3((1080.,-231.,402.))
    point(light,(0.,0.,0.));sun.angle=radians(2.4);sun.energy=6.87
    sun.color=col('FFD7A3')
    theta=radians(-27.)
    depth=282.
    d=np.array([1080.,-231.])*depth/402.
    for i,(u,w) in enumerate([(-803,954),(-135,14),(-122,4),(-73,26),(-45,5),(67,14),(89,8),(199,165)]):
        v=[]
        for a,b in [(-1,-1),(1,-1),(1,1),(-1,1)]:
            dx=u+a*w*.5;dy=b*530.
            v.append((cos(theta)*dx-sin(theta)*dy+d[0],sin(theta)*dx+cos(theta)*dy+d[1],depth))
        shade=geom('Window | %s'%i,v,[[0,1,2,3]],None,stage)
        shade.visible_camera=shade.visible_glossy=shade.visible_diffuse=shade.visible_transmission=False
    ground=D.materials['Celadon   ·   窗边']
    fade=next(n for n in ground.node_tree.nodes if n.type=='MAP_RANGE')
    fade.inputs[1].default_value=2.38;fade.inputs[2].default_value=5.16
    ground.node_tree.nodes.get('Principled BSDF').inputs['Base Color'].default_value=rgba('94B1AD')
    Sc.world.node_tree.nodes.get('Background').inputs[1].default_value=.405
    Sc.view_settings.exposure=-.543
def pose_pair(arm):
    lighting()
    h=136.
    right=np.array([-sin(radians(h)),cos(radians(h)),0.])
    along=np.array([-right[1],right[0],0.])
    camera=angle('Two beats   ·   追逐与回望',(0.,0.,47.7),h,5.71,1046.,264.)
    # Cameras in Blender look along local -Z. A little parallax prevents
    # flattening the feathers and the hind quarters into a single plane.
    back=pose_proof(10)
    back.update(wave=2.36,tip=-23.5,tipCurl=18.7,range=39.1,neck=12.9,
        nod=11.34,Drift=.25,Rise=-.14,swing=(4.58,14.63,13.58),flop=(7.2,14.,20.1),
        **{'Fore.L':((-15.7,5.32,12.51),67.,76.),'Hind.L':((6.15,-.4,0.),),'Hind.R':((-17.6,1.1,18.44),74.5,81.6,-5.),'Fore.R':((13.4,1.76,17.75),14.6,19.52)})
    apply_pose(arm,back)
    remember(arm,'Pose  A   |   奔跑的背影')
    freeze(arm,'I  /  Stride',-68.53*right-1.1*along,h-180.+3.3)
    head=pose_proof(9)
    head.update(Drift=.58,Rise=-.21,tip=-4.31,tipCurl=3.31,wave=.88,range=19.64,eye=8.86,eyepitch=-3.96,tilt=-20.1,jaw=16.3,nod=-1.1)
    head['Fore.L']=((13.41,5.8,25.35),60.35,70.25,-1.66,1.21)
    apply_pose(arm,head)
    remember(arm,'Pose  B   |   回望与抬爪')
    if 'archive' in sys.argv:
        (DIR/'tmp'/'poses.json').write_text(json.dumps(states,ensure_ascii=False,indent=1),encoding='utf-8')
    freeze(arm,'II  /  Listen',45.3*right+.9*along,-3.21)
    group.hide_render=True
    return camera
