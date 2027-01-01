# Shared deform rig. All the action keys live on this skeleton, including the face.
T=Matrix.Translation
I4=Matrix.Identity(4)
def rot(axis,deg):return Matrix.Rotation(radians(deg),4,axis)
def RX(a):return rot('X',a)
def RY(a):return rot('Y',a)
def RZ(a):return rot('Z',a)
def axes(yaw=0,pitch=0,roll=0):return RZ(yaw)@RY(pitch)@RX(roll)
def pivot(pt,R):return T(pt)@R@T(-pt)
def frame(n,pos,R):return T(pos)@R@T(-bind[n])
def axes3(a,b,c):return Matrix((a,b,c)).transposed().to_4x4()
def rail(n,s):return V((0,s*n,0))
def shift(pos,p,yaw=0,pitch=0,roll=0):
    return T(pos)@axes(yaw,pitch,roll)@T(-p)
def fixaxis(v,up):
    dv=v.normalized();b=up.cross(dv).normalized()
    return axes3(dv,b,dv.cross(b))
def apply(b,delta):
    return delta@rest[b]
def aim(n,p,q,up=None):
    a=tail[n]-bind[n]
    r=a.rotation_difference(q-p).to_matrix().to_4x4() if up is None else fixaxis(q-p,up[1])@fixaxis(a,up[0]).transposed()
    return frame(n,p,r)
def dual(a,b,c,l0,l1):
    # two-segment limb with a moving pole, slightly bent at maximum reach
    h=b-a;den=h.length;h.normalize();d=limit(den,abs(l0-l1)+.03,l0+l1-.045)
    perp=(c-h*c.dot(h)).normalized()
    r=(d*d+l0*l0-l1*l1)/(2*d)
    return a+h*r+perp*sqrt(max(.0,l0*l0-r*r)),a+h*d
def slerp(a,b,t):
    if t<=0:return a
    if t>=1:return b
    return a.lerp(b,t)
def mkarm(name):
    a=bpy.data.armatures.new(name)
    ob=bpy.data.objects.new('Armature',a);sc.collection.objects.link(ob)
    ob.show_in_front=False
    ob.data.display_type='STICK'
    bpy.context.view_layer.objects.active=ob;ob.select_set(True)
    bpy.ops.object.mode_set(mode='EDIT')
    return ob
def bn(n,p,t,parent=None):
    b=rig.data.edit_bones.new(n)
    b.head=p;b.tail=t
    if parent:b.parent=rig.data.edit_bones[parent]
    b.use_deform=True
    b.use_connect=False
    return b
def finishrig(obs):
    global bind,tail,rest,pinv,parent
    bpy.ops.object.mode_set(mode='OBJECT')
    bb=rig.data.bones
    bind={b.name:b.head_local.copy() for b in bb}
    tail={b.name:b.tail_local.copy() for b in bb}
    rest={b.name:b.matrix_local.copy() for b in bb}
    pinv={n:m.inverted() for n,m in rest.items()}
    parent={b.name:b.parent.name if b.parent else None for b in bb}
    for ob in obs:
        if ob is None:continue
        assert all(v.name in bind for v in ob.vertex_groups), [v.name for v in ob.vertex_groups if v.name not in bind]
        assert all(.9997<=sum(g.weight for g in v.groups)<=1.0003 for v in ob.data.vertices)
        ob.parent=rig
        m=ob.modifiers.new('Armature','ARMATURE');m.object=rig
        # Deform with the same four-weight LBS as the imported version.
        m.use_deform_preserve_volume=False
    rig.animation_data_create()
    for b in rig.pose.bones:b.rotation_mode='QUATERNION'
    print('Weighted and bound',len(bind),'bones',flush=True)
def fac(n,pt,p='head',k=1):
    bn(n,pt,V(pt)+Y*k,p)
def humanrig():
    global rig
    rig=mkarm('Rin | Office / deformation rig')
    bn('root',(0,0,0),(0,0,12))
    bn('pelvis',(0,0,90.75),(-.93,0,101),'root')
    bn('spine.01',(-.93,0,101),(-.6,0,111.4),'pelvis')
    bn('spine.02',(-.6,0,111.4),(-.81,0,122.1),'spine.01')
    bn('chest',(-.81,0,122.1),(-1.,0,133.84),'spine.02')
    bn('neck',(-1.,0,133.84),(-.60,0,143.31),'chest')
    bn('head',(-.60,0,143.31),(1.2,0,163.8),'neck')
    bn('jaw',(1.63,0,149.12),(7.,0,143.39),'head')
    fac('lip.low',(9.87,0,146.29),'jaw')
    fac('lip.top',(9.9,0,147))
    bn('bob.back',(-7.29,0,158.7),(-9.3,0,144.1),'head')
    for s in (1,-1):
        f=lambda n:on(n,s)
        bn(f('clavicle'),(-1.,s*2.5,131.48),shoulder(s),'chest')
        bn(f('upperarm'),shoulder(s),elbow(s),f('clavicle'))
        bn(f('forearm'),elbow(s),wrist(s),f('upperarm'))
        bn(f('hand'),wrist(s),hb(s,7.68,0,0),f('forearm'))
        for n in fingers:
            for j in range(3):
                bn(fbone(n,j,s),fingerp(n,j,s),fingerp(n,j+1,s),f('hand') if j==0 else fbone(n,j-1,s))
        bn(f('thigh'),hip(s),knee(s),'pelvis')
        bn(f('shin'),knee(s),ankle(s),f('thigh'))
        bn(f('foot'),ankle(s),(13.9,s*9.22,2.92),f('shin'))
        fac(f('corner'),(8.8,2.89*s,146.54))
        fac(f('brow'),(9.3,4.05*s,155.9))
        fac(f('blink'),(9.8,s*3.96,153.38))
        fac(f('gaze'),(10.33,s*3.96,153.38),f('blink'),.74)
        bn(f('bob'),(0.,s*8.7,157.08),(.51,s*11.55,145.85),'head')
    finishrig([staff,other])
def localstate(d,n,prev=None):
    # Convert world targets relative to each link, including independent eyelids.
    c=parent[n]
    m=pinv[n]@(d[c].inverted() if c else I4)@d[n]@rest[n]
    v,r,s=m.decompose()
    if prev is not None and r.dot(prev)<0:r.negate()
    return v,r,s
def livepose(d):
    for n,pb in rig.pose.bones.items():
        pb.location,pb.rotation_quaternion,pb.scale=localstate(d,n)
    bpy.context.view_layer.update()
def newclip(name,nframes,fn,loop=False):
    import numpy as np
    a=bpy.data.actions.new(name)
    a.use_fake_user=True
    slot=a.slots.new('OBJECT','Armature')
    strip=a.layers.new('Author').strips.new(type='KEYFRAME')
    bag=strip.channelbags.new(slot)
    table={n:np.zeros((10,nframes+1),np.float32) for n in bind}
    previous={}
    for i in range(nframes+1):
        d=fn(i)
        for n in table:
            v,q,scale=localstate(d,n,previous.get(n))
            previous[n]=q
            table[n][:,i]=*v,*q,*scale
    for n,pb in rig.pose.bones.items():
        if loop:assert np.max(np.abs(table[n][:,0]-table[n][:,-1]))<.001,n
        idx=0
        for member,width,default in [('location',3,(0,0,0)),('rotation_quaternion',4,(1,0,0,0)),('scale',3,(1,1,1))]:
            for j in range(width):
                row=table[n][idx];idx+=1
                if np.max(np.abs(row-default[j]))<.00012:continue
                if np.ptp(row)<.00008:row=np.array([row[0],row[0]],np.float32)
                fc=bag.fcurves.new(data_path=pb.path_from_id(member),index=j,group_name=n)
                kf=fc.keyframe_points;kf.add(len(row));arr=np.empty((len(row),2),np.float32)
                arr[:,0]=np.linspace(0,nframes,len(row))
                arr[:,1]=row
                kf.foreach_set('co',arr.ravel())
                for k in kf:k.interpolation='LINEAR'
                fc.update()
    print('Baked',name,nframes,'f',len(bag.fcurves),'curves',flush=True)
    return a
def active(clip):
    rig.animation_data.action=None
    for p in rig.pose.bones:p.matrix_basis=I4
    if clip:
        rig.animation_data.action=clip
        rig.animation_data.action_slot=clip.slots[0]
        sc.frame_start=0;sc.frame_end=int(clip.frame_range[1])
    sc.frame_set(0)
    bpy.context.view_layer.update()
