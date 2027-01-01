"""Miel · neutral bind. +X forward, +Z up. Positive Y is the dog's left."""
from details import *
from mathutils import Matrix,Vector,Quaternion
import math
from math import sin,cos,atan2,acos,sqrt,pi,radians,floor
BONES={}
CHAINS={}
def add(k,a,b,parent=None,family='Axis'):
    BONES[k]=(np.array(a,dtype=float),np.array(b,dtype=float),parent,family)
add('Root',(0,0,0),(21,0,0))
add('Pelvis',(-22.6,0,46.4),(-6,0,46.2),'Root')
add('Spine',(-6,0,46.2),(11.,0,47.5),'Pelvis')
add('Chest',(11.,0,47.5),(21.,0,49.),'Spine')
add('Neck',(21.,0,49.),(28,0,65),'Chest')
add('Collar',(28,0,65),(30.2,0,71.12),'Neck')
add('Head',(30.2,0,71.12),(53,0,79.2),'Collar')
add('Jaw',JAW,(55.,0.,71.7),'Head','Face')
add('Tongue',(51.1,0.,73.21),(57.,0.,73.64),'Jaw','Face')
for s,si in ((1,'.L'),(-1,'.R')):
    add('Iris'+si,(EYE[0],EYE[1]*s,EYE[2]),(49.,EYE[1]*s,EYE[2]),'Head','Face')
    ear=[(31.97,s*11.84,90.8),(30.5,s*16.87,82.6),(29.65,s*19.32,73.82),(30.33,s*18.58,65.31)]
    for i in range(3):
        add('Ear'+str(i+1)+si,ear[i],ear[i+1],'Ear'+str(i)+si if i else 'Head','Ears')
    for pre in ('Fore','Hind'):
        if pre=='Fore':
            p=[(16.73,8*s,56.7),(22.5,s*10.55,46.7),(15.85,s*10.55,29.32),(22.4,s*10.84,9.7),(26.9,s*11.08,3.1),(32.62,s*11.31,2.48)]
            name=['Scapula','Upper','Arm','Paw','Toe']
            par='Chest'
        else:
            p=[(-22.6,s*10.85,46.4),(-14.87,s*11.13,30.92),(-29.27,s*11.96,15.24),(-26.75,s*11.85,6.24),(-22.25,s*12.06,3.13),(-16.61,s*12.37,2.41)]
            name=['Upper','Shin','Hock','Paw','Toe']
            par='Pelvis'
        for j,part in enumerate(name):
            add(pre+part+si,p[j],p[j+1],par,pre)
            par=pre+part+si
        CHAINS[pre+si]=np.array(p)
Tails=['Tail.%02d'%(i+1) for i in range(len(TAIL)-1)]
for i,n in enumerate(Tails):add(n,TAIL[i],TAIL[i+1],Tails[i-1] if i else 'Pelvis','Feather')
def body_weights(k,v):
    x,y,z=v.T
    if k=='Tail':
        t=curveT(v)
        d={name:np.exp(-1.24*(t-(.5+i))**2) for i,name in enumerate(Tails)}
    elif k.startswith('Ear'):
        si=k[-2:]
        hi=step(76.4,88.15,z);lo=step(80.,68.,z)
        d={'Ear1'+si:hi,'Ear2'+si:1.-hi-lo,'Ear3'+si:lo}
    elif k=='Coat':
        u,w=tilt(x,z,(28,65),.342)
        a=np.abs(y)
        # Allow the shoulder to slide along the chest and the front of the
        # thigh to swing through without pulling the full belly with it.
        # Legs carry the silhouette and the ventral midline remains with
        # the spine. Leave room for the stifle to fold past the hanging ribcage.
        lower=step(32.1,23.95,z)
        sidewall=step(2.1,11.15,a)
        toFront=step(1.64,14.87,x)*step(38.2,24.,x)
        toRear=step(-3.6,-16.45,x)*step(-41.,-29.2,x)
        arm=step(3.,9.,x)*(lower+(1.-lower)*sidewall*toFront*step(56.4,29.3,z))
        hip=step(-3.,-9.,x)*(lower+(1.-lower)*sidewall*toRear*step(55.6,30.4,z))
        # More of the upper thigh rises with the knee than with the rib wall.
        arm=np.maximum(arm,step(44.,30.,z)*step(4.6,12.,x)*step(32.,23.,x)*step(2.,7.63,a)*.88)
        hip=np.maximum(hip,step(48.6,29.,z)*step(-6.,-14.,x)*step(-39.,-30.,x)*step(2.,7.75,a)*.92)
        wBody=1.-arm-hip
        chest=step(-1.3,18.,x)
        pelvic=step(-.5,-20.,x)
        neck=step(-23.,-6.,w)*step(3.,18.,x)
        lanyard=step(-6.6,-1.16,w)
        head=step(1.41,11.1,w)
        spine=wBody*(1.-neck)
        d={'Pelvis':spine*pelvic,'Spine':spine*(1.-chest-pelvic),'Chest':spine*chest,
           'Neck':wBody*neck*(1.-lanyard),'Collar':wBody*neck*(lanyard-head),'Head':wBody*neck*head}
        for s,si in ((1,'.L'),(-1,'.R')):
            side=step(-1.52,1.52,y*s)
            upperFore=arm*side;rear=hip*side
            scap=step(36.,51.,z)
            upper=step(23.57,35.69,z)
            lower=step(6.27,13.1,z)
            tip=step(25.,29.,x)*step(7.,3.1,z)
            d.update({'ForeScapula'+si:upperFore*scap,'ForeUpper'+si:upperFore*(upper-scap),
                'ForeArm'+si:upperFore*(lower-upper),'ForePaw'+si:upperFore*(1.-lower)*(1.-tip),'ForeToe'+si:upperFore*(1.-lower)*tip})
            thigh=step(25.5,37.,z)
            shin=step(11.97,19.,z)
            ankle=step(3.42,9.3,z)
            pad=step(-24.,-20.,x)*step(6.5,3.2,z)
            d.update({'HindUpper'+si:rear*thigh,'HindShin'+si:rear*(shin-thigh),'HindHock'+si:rear*(ankle-shin),'HindPaw'+si:rear*(1.-ankle)*(1.-pad),'HindToe'+si:rear*(1.-ankle)*pad})
    else:
        return {k if k!='Nose' else 'Head':np.ones(len(v),'f')}
    d={name:np.where(a<.006,0.,a) for name,a in d.items() if a.max()>.006}
    base=sum(d.values())
    if np.min(base)<.001:raise RuntimeError('skin '+k+' unbound')
    return {name:(a/base).astype('f') for name,a in d.items()}
def joint(arm,o,k):
    bone=arm.data.bones[k]
    o.parent=arm;o.parent_type='BONE';o.parent_bone=k
    o.matrix_parent_inverse=(bone.matrix_local@Matrix.Translation((0,bone.length,0))).inverted()
    o.matrix_basis=Matrix.Identity(4)
def skinned(arm,obj,weights):
    for name,a in weights.items():
        if name not in BONES:raise ValueError(name)
        group=obj.vertex_groups.new(name=name)
        weight=np.clip(np.round(a*768.),0,768).astype(int)
        ids=np.where(weight>0)[0]
        if not len(ids):continue
        order=ids[np.argsort(weight[ids])]
        val,split=np.unique(weight[order],return_index=True)
        for n,indices in zip(val,np.split(order,split[1:])):
            group.add(indices.tolist(),float(n)/768.,'REPLACE')
    obj.parent=arm; obj.matrix_parent_inverse=Matrix.Identity(4)
    mod=obj.modifiers.new('Miel   ·   Skin','ARMATURE')
    mod.object=arm;mod.use_deform_preserve_volume=True
    return obj
def rigging(pieces,data,skin,attach,lids):
    arm=link('Miel  /  金毛幼犬',D.armatures.new('Miel   ·   四足骨骼'),controls)
    C.view_layer.objects.active=arm;arm.select_set(True)
    ad=arm.data;ad.display_type='OCTAHEDRAL';arm.show_in_front=False
    B.ops.object.mode_set(mode='EDIT')
    for k,(a,b,par,fam) in BONES.items():
        p=ad.edit_bones.new(k);p.head=Vector3(a);p.tail=Vector3(b)
        if par:p.parent=ad.edit_bones[par]
        p.use_deform=k!='Root'
        p.align_roll(Vector((0.,0.,1.)) if abs(unit(b-a)[2])<.86 else Vector((0.,-1.,0.)))
    B.ops.object.mode_set(mode='OBJECT')
    for fam,color in zip(('Axis','Face','Ears','Feather','Fore','Hind'),('THEME04','THEME02','THEME03','THEME09','THEME10','THEME01')):
        coll=ad.collections.new(fam)
        for k,(_,_,_,f) in BONES.items():
            if f==fam:coll.assign(ad.bones[k]);ad.bones[k].color.palette=color
    for k,obj in pieces.items():skinned(arm,obj,body_weights(k,data[k][0]))
    for o,k in attach.items():joint(arm,o,k)
    for obj,w in skin.items():skinned(arm,obj,w)
    for side in ('.L','.R'):
        name='Blink'+side
        h=arm.pose.bones['Head'];h[name]=0.
        h.id_properties_ui(name).update(min=0.,max=1.,default=0.,description="闭眼  /  Blink")
    for shape,si in lids:
        d=shape.driver_add('value').driver;d.type='AVERAGE'
        var=d.variables.new();var.name='shut';var.type='SINGLE_PROP'
        var.targets[0].id=arm;var.targets[0].data_path='pose.bones["Head"]["Blink'+si+'"]'
    arm.select_set(False)
    arm['Forward']='X forward, Z up. Pads on ground. No travel keys on Root.'
    arm['Timing']='30 fps, actions in place. Transport belongs to the partner logic.'
    C.view_layer.update()
    return arm

def XYZ(a=0.,b=0.,c=0.):
    return turnZ(radians(c))@turnY(radians(b))@turnX(radians(a))
def aim(a,b):
    return np.asarray(Vector(a).rotation_difference(Vector(b)).to_matrix(),float)
def ik(A,C,a,b,pole):
    vec=C-A;n=np.linalg.norm(vec)
    axis=vec/max(.001,n);n=min(n,a+b-.0001)
    x=(a*a+n*n-b*b)/(2.*max(n,.001))
    y=sqrt(max(0.,a*a-x*x))
    d=unit(pole-np.dot(pole,axis)*axis)
    return A+axis*x+d*y
def length(a):return np.linalg.norm(a)
def comp(k):return BONES[k][0]
def end(k):return BONES[k][1]
def spin(p,origin,R):return origin+R@(p-origin)
def origin(key,pose):
    a,b,par,f=BONES[key]
    if par:
        h,r=pose[par]
        return h+r@(a-comp(par))
    return a.copy()
def vector_at(key,pose,pt):
    h,r=pose[key];return h+r@(pt-comp(key))
def solve_front(pose,si,plant,curl=0.,toe=0.,swivel=0.,drag=0.,tip=0.):
    scap,up,mid,wr,to=[a+si for a in ('ForeScapula','ForeUpper','ForeArm','ForePaw','ForeToe')]
    root=origin(scap,pose)
    claw=XYZ(0,toe,swivel);paw=XYZ(0,curl,swivel)
    target=comp(to)+plant;target[2]+=tip
    wrist=target-paw@(comp(to)-comp(wr))
    shoulder=origin(up,{scap:(root,pose['Chest'][1])})
    off=wrist-shoulder
    raised=float(step(7.,23.,plant[2])*step(6.,14.,plant[0]))
    out=1 if si=='.L' else -1
    shoulder+=np.array([drag+.295*off[0],.34*off[1]+out*1.63*raised,-.023*abs(off[0])])
    l=length(comp(mid)-comp(up));u=length(comp(wr)-comp(mid))
    delta=wrist-shoulder
    if length(delta)>l+u-.47:shoulder+=unit(delta)*(length(delta)-(l+u-.47))
    elbow=ik(shoulder,wrist,l,u,np.array([-1.,out*(.083+.021*raised),-.683*raised]))
    flap=aim(comp(up)-comp(scap),shoulder-root)
    pose[scap]=(shoulder-flap@(comp(up)-comp(scap)),flap)
    pose[up]=(shoulder,aim(comp(mid)-comp(up),elbow-shoulder))
    pose[mid]=(elbow,aim(comp(wr)-comp(mid),wrist-elbow))
    pose[wr]=(wrist,paw);pose[to]=(target,claw)
def solve_hind(pose,si,plant,curl=0.,toe=0.,swivel=0.,drag=0.,tip=0.):
    up,mid,ank,wr,to=[a+si for a in ('HindUpper','HindShin','HindHock','HindPaw','HindToe')]
    target=comp(to)+plant;target[2]+=tip
    claw=XYZ(0,toe,swivel);paw=XYZ(0,curl,swivel)
    wrist=target-paw@(comp(to)-comp(wr))
    hip=origin(up,pose)
    q=wrist-hip
    met=XYZ(0,-.98*q[0]+drag+.32*curl,swivel)
    hock=wrist-met@(comp(wr)-comp(ank))
    thigh=length(comp(mid)-comp(up));shin=length(comp(ank)-comp(mid))
    d=hock-hip
    if length(d)>thigh+shin-.59:hip+=unit(d)*(length(d)-(thigh+shin-.59))
    knee=ik(hip,hock,thigh,shin,np.array([1.,.082 if si=='.L' else -.082,0.]))
    pose[up]=(hip,aim(comp(mid)-comp(up),knee-hip))
    pose[mid]=(knee,aim(comp(ank)-comp(mid),hock-knee))
    pose[ank]=(hock,met);pose[wr]=(wrist,paw);pose[to]=(target,claw)
