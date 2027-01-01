"""The Blender review stage and tracking cameras. Units in centimetres.
The upper rig moves only the studio lighting and the soft horizon.
"""
from motion import *

FINAL=STILL+DISTANCE
def travel(obj,pts,name):
    a,sl,bag=new_act(obj,name)
    frames=np.arange(len(pts))+1
    for i,values in enumerate(np.asarray(pts).T):
        fcurve(bag,frames,values*S,'location','Studio',i)
    bind_act(obj,a,sl)
    return bag
def tracking(title,evaluate):
    quats0=[];coords=[];focal=[];dof=[]
    ob=link(title,D.cameras.new(title),cameras)
    ob.data.passepartout_alpha=1.
    ob.data.dof.use_dof=True;ob.data.dof.aperture_fstop=5.5 if title.startswith('A') else 3.5
    ob.data.clip_start=.008;ob.data.clip_end=105.
    ob.rotation_mode='QUATERNION';ob.data.sensor_fit='HORIZONTAL'
    for t in range(LAST+1):
        look,a,b,d,span0=evaluate(t)
        a=radians(a);b=radians(b)
        ray=d*np.array([cos(a)*cos(b),sin(a)*cos(b),sin(b)])
        pos=look+ray
        coords.append(pos)
        quats0.append(list(Vector(-ray).to_track_quat('-Z','Y')))
        focal.append(36.*d/span0);dof.append(d*S)
    frames=np.arange(1,LAST+2)
    b=travel(ob,coords,title+' | Mount')
    for i,values in enumerate(quats(np.array(quats0)).T):
        fcurve(b,frames,values,'rotation_quaternion','Studio',i)
    a=D.actions.new(title+' | Lens')
    slot=a.slots.new('CAMERA',title)
    bag=a.layers.new('Optics').strips.new(type='KEYFRAME').channelbag(slot,ensure=True)
    fcurve(bag,frames,np.array(focal),'lens','Camera')
    fcurve(bag,frames,np.array(dof),'dof.focus_distance','Camera')
    bind_act(ob.data,a,slot)
    return ob

def stage_cam(t):
    dog=master_path(t)
    # A rear tracking shot settles at the player's side for the response;
    # the key and the landing fit inside the same moving frame.
    heading=K(t,0,178.4,22.,160.,63.,145.,95.,137.5,124.,133.6,152.,130.1,198.,105.,228.,93.,248.,96.,283.,114.,325.,120.5,353.,117.)
    up=K(t,0,25.04,14.,20.8,39.,8.7,79.,6.97,122.,6.1,157.,5.7,200.,10.91,232.,8.84,283.,8.7,325.,5.86,353.,6.85)
    advance=K(t,0.,-4.6,74.,-4.,109.,-1.6,132.,.6,159.,-1.2,180.,8.,196.,43.,206.,31.,219.,-23.,227.,-19.,243.,-8.7,270.,-6.3,333.,-5.6)
    centre=K(t,0.,47.,32.,46.7,70.,48.4,109.,49.4,136.,50.56,163.,50.,185.,54.,192.,59.,212.,93.,228.,64.76,242.,59.3,267.,59.88,287.,64.4,315.,64.,353.,62.9)
    lens=K(t,0.,268.,24.,261.5,46.,247.9,75.,244.4,111.,228.,143.,226.,161.,231.,181.,295.,206.,407.,215.,402.,246.,292.,274.,251.,318.,233.,353.,240.)
    d=K(t,0.,348.,51.,393.,118.,430.,150.,421.,205.,527.,263.,489.,315.,439.,353.,446.)
    return np.array([dog[0]+advance,3.3,centre]),heading,up,d,lens
def play_cam(t):
    p=master_path(t)
    # Match the perspective scale, not the game scene. The pose of an implied
    # following player trails 318 cm behind the puppy here.
    board=smooth(62.,228.,t)
    d=748.+105.*board
    lead=K(t,0.,271.,93.,305.,151.,279.,194.,257.,222.,428.,241.,398.,321.,285.,353.,270.)
    a=K(t,0.,174.,95.,156.,142.,147.,207.,138.,236.,133.,353.,143.)
    b=25.+board*9.
    front=-np.array([cos(radians(a)),sin(radians(a)),0.])
    # Original camera boom geometry. The unseen player's foot is a proxy
    # for distance framing only. The puppy stays at its actual studio scale.
    foot=np.array([p[0],0.,.0])-front*lead
    anchor=foot+np.array([0.,0.,98.])
    look=anchor+front*min(158.,(lead+69.)*.38)+np.array([0.,0.,4.*board])
    eye=anchor-front*(d*cos(radians(b)))+np.array([0.,0.,d*sin(radians(b))])
    arm_length=length(eye-look)
    return look,a,math.degrees(math.asin((eye[2]-look[2])/arm_length)),arm_length,2.*arm_length*math.tan(radians(37.5))
def tail_cam(t):
    p=master_path(t)
    return p+np.array([-26.,0.,49.]),K(t,0.,178.,83.,136.,150.,119.,221.,91.,353.,132.),12.2,368.,182.

def keycap():
    # A short-travel physical test fixture, not an import of the UE level.
    base=material('Pine   ·   键座','285854',.48,spec=.33)
    shell=material('Bamboo   ·   键帽','76AFA0',.473,spec=.29,sheen=.04,coatval=.112)
    top=material('Parchment   ·   磨砂面','ACD0BB',.54,spec=.29)
    brass=material('Bronze   ·   细边','D5AC68',.32,metal=.61)
    ivory=material('Etch   ·   文字','EFEACC',.56)
    plate=new_collection('Ctrl   /   试踩键帽',stage)
    polybox('Foundation',(FINAL,18.5,2.),(133.,169.,4.8),base,None,2.,plate)
    polybox('Frame',(FINAL,18.5,4.31),(125.,161.,1.09),brass,None,.515,plate)
    polybox('Plate',(FINAL,18.5,5.4),(121.,157.,3.3),base,None,1.5,plate)
    parent=link('Press   /   回弹',None,plate)
    parent.empty_display_type='PLAIN_AXES';parent.empty_display_size=.14
    # Molded key profile, filleted rectangular plan, stepped shoulder.
    rings=[]
    for h,offset in [(-10.62,.9),(-10.11,.18),(-9.38,0.),(-8.,.15),(-2.8,1.94),(-1.3,2.78),(-.39,4.16),(-.08,5.38),(0.,7.),(0.,10.)]:
        corner=7.5-.241*offset;pts=[]
        for sx,sy,a in [(1,1,0),(-1,1,90),(-1,-1,180),(1,-1,270)]:
            for j in range(14):
                theta=radians(a+90.*j/13.)
                pts.append(((58.8-offset-corner)*sx+cos(theta)*corner,(76.8-offset-corner)*sy+sin(theta)*corner,h))
        rings.append(pts)
    w=len(rings[0])
    fs=grids(len(rings),w,True,True).tolist()
    fs.append(list(range(w*(len(rings)-1),w*len(rings))))
    ob=geom('Ctrl | keytop',np.array(rings).reshape(-1,3),fs,shell,plate)
    ob.data.materials.append(top)
    for f in ob.data.polygons:
        if f.index>=w*2*7:f.material_index=1
    ob.parent=parent
    txt=D.curves.new("Ctrl | Mark",'FONT')
    txt.body="Ctrl";txt.size=.221;txt.align_x='CENTER';txt.align_y='CENTER'
    txt.resolution_u=15
    txt.extrude=.0001
    label=link('Ctrl | lettering',txt,plate);label.data.materials.append(ivory)
    label.location=Vector3((-28.16,54.,.028));label.rotation_euler.z=pi
    label.parent=parent
    travel(parent,[(FINAL,18.5,cap_top(t-LEAVE)) for t in range(LAST+1)],'Stage | Ctrl')
    return parent

def window():
    # Long amber sunlight through a high window. Physical broken bands in
    # the light, with soft penumbrae. The shade is not composited over the coat.
    sun=D.lights.new('Window   ·   下午','SUN')
    light=link('Window   ·   下午',sun,stage)
    light.location=Vector3((979.,-142.,477.))
    point(light,(0.,0.,0.));sun.angle=radians(2.5);sun.energy=5.5
    sun.color=col('FFD09D')
    depth=276.
    drift=np.array([979.,-142.])*depth/477.
    angle=-.345
    b=new_collection('Flags   /   高窗',stage)
    for i,(u,size) in enumerate([(-661.,750.),(-252.,43.),(-169.,13.),(-78.,29.),(67.,12.),(288.,18.),(352.,9.),(486.,16.),(663.,12.),(749.,28.),(1384.,1140.)]):
        v=[]
        for x,y in [(-1,-1),(1,-1),(1,1),(-1,1)]:
            dr=u+x*size*.5;shift=y*1088.
            v.append((dr*cos(angle)-shift*sin(angle)+drift[0],dr*sin(angle)+shift*cos(angle)+drift[1],depth))
        o=geom('Mullion %02d'%(i+1),v,[[0,1,2,3]],None,b)
        o.display_type='WIRE';o.visible_camera=False;o.visible_glossy=False
        o.visible_transmission=False;o.visible_diffuse=False
    for o in b.objects:o.hide_set(True)

def studio_dolly():
    rig=link('Light rail',None,stage)
    rig.empty_display_type='CUBE';rig.empty_display_size=.02
    for o in list(stage.objects):
        if o.type=='LIGHT' and o.data.type=='AREA':o.parent=rig
    travel(rig,[(master_path(t)[0],0.,0.) for t in range(LAST+1)],'Stage | Light rail')
    m=D.materials['Celadon   ·   窗边']
    tree=m.node_tree
    node=next(n for n in tree.nodes if n.type=='VECT_MATH')
    texture=tree.nodes.new('ShaderNodeTexCoord')
    texture.object=rig;texture.location=(-836,611)
    tree.links.new(texture.outputs['Object'],node.inputs[0])
    # Limit the foreground falloff to keep the moving key in the studio.
    fade=next(n for n in tree.nodes if n.type=='MAP_RANGE')
    fade.inputs[1].default_value=1.72;fade.inputs[2].default_value=8.75
    tree.nodes.get('Principled BSDF').inputs['Base Color'].default_value=rgba('99B7B1')
    D.objects['High sky'].data.energy=32.
    D.objects['Late sun'].data.energy=147.
    D.objects['Soft window'].data.energy=51.
    D.objects['Curtain sparks'].data.energy=44.
    D.objects['Eye spark'].data.energy=8.68
    D.objects['Eye spark'].data.size=.089
    Sc.world.node_tree.nodes.get('Background').inputs[1].default_value=.379
    Sc.view_settings.exposure=-.47
    return rig
def direct(arm):
    dolly=studio_dolly()
    keycap()
    window()
    cams={'film':tracking('A   |   表演   /   Performance',stage_cam),
         'game':tracking('B   |   跟随距离   /   Distance',play_cam),
         'tail':tracking('C   |   摆尾   /   Feather',tail_cam)}
    Sc.render.use_motion_blur=True;Sc.render.motion_blur_shutter=.194
    for ob in cameras.objects:
        if ob not in cams.values():
            ob.parent=dolly
    return cams
