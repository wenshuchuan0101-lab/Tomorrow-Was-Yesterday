"""Drive the player arm with the sampled trajectory of BP_DeskPress (centimetres).
No transforms are written to the pager, stamp, ink or paper logic in UE.
"""
from pathlib import Path
import bpy, json, math, numpy as np
from mathutils import Vector as V, Matrix, Quaternion
from math import sin,cos,radians
atelier=Path(__file__).resolve().parent
source=atelier.parent.parent/'Blender'/'OfficeArms.blend'
dest=atelier.parent/'Player'
dest.mkdir(exist_ok=True)
bpy.ops.wm.open_mainfile(filepath=str(source))
scene=bpy.context.scene
scene.render.fps=30
scene.frame_start=0
scene.frame_end=54
scene.render.fps_base=1
rig=next(o for o in scene.objects if o.type=='ARMATURE')
body=max([o for o in scene.objects if o.type=='MESH'],key=lambda s:len(s.data.vertices))
rig.animation_data_clear()
rig.animation_data_create()
name="AN_Seal"
act=bpy.data.actions.new(name)
rig.animation_data.action=act
act.use_fake_user=True
for p in rig.pose.bones:
 p.rotation_mode='QUATERNION'
 p.matrix_basis=Matrix.Identity(4)
mirror=Matrix.Diagonal((1.,-1.,1.))
u=lambda p:mirror@V(p)
def rest(n):return u(rig.data.bones[n].head_local)
def tier(f,a,b):
 t=min(max((f-a)/(b-a),0),1)
 return t*t*(3-2*t)
def r(ax,deg):return Matrix.Rotation(radians(deg),3,ax)
def ypr(yaw,pitch,roll):return r('Z',yaw)@r('Y',pitch)@r('X',roll)
def distance(x):
 # Signed distance to the lathed handle, from the stamp's bottom centre.
 # Rounded shoulder, stem, bulb and upper finial. The two lowest parts are
 # cylinders, the shaped wooden surfaces were built with flattened spheres.
 r=np.linalg.norm(x[...,:2],axis=-1)
 z=x[...,2]
 def cyl(c,w,h):
  a=r-w;b=np.abs(z-c)-h
  return np.hypot(np.maximum(a,0),np.maximum(b,0))+np.minimum(np.maximum(a,b),0)
 def egg(c,w,h):
  return (np.hypot(r/w,(z-c)/h)-1)*min(w,h)
 a=[cyl(.13,2.81,.13),cyl(.7,2.98,.52),cyl(1.37,2.94,.15),
    egg(2.21,2.69,1.05),cyl(4.26,1.34,2.06),egg(6.7,2.43,3.29),egg(9.24,1.24,.9)]
 return np.minimum.reduce(a)

fit=json.loads((atelier/'notary.json').read_text())
path=json.loads((atelier/'stamp_track.json').read_text())
offset=lambda q:V((626-q[0],377.4-q[1],q[2]-78.88))
keys=['index','middle','ring','pinky','thumb']
Arms=rig.data.bones
def make_pose(f):
 frame=max(0,min(len(path)-1,f-18))
 center=offset(path[frame])
 engage=tier(f,0,15)*(1-tier(f,40,54))
 finger=tier(f,9,17)*(1-tier(f,38,43))
 reach=tier(f,0,17)*(1-tier(f,38,54))
 press=tier(f,21,24)*(1-tier(f,26,31))
 rest0=1-reach
 mount=ypr(*fit['palm'])
 rotation=ypr(-7,13,15).to_quaternion().slerp(mount.to_quaternion(),engage).to_matrix()
 point0=V(fit['wrist'])
 grip=center+point0
 wrist=grip+V((-12*rest0+1.1*(1-finger),16*rest0+3.2*(1-finger),3.7*rest0+.1*(1-finger)))
 shoulder=V((-49.5,-1.75-3*press,24.-press*.74))
 elbow=(wrist-shoulder).normalized()
 d=(wrist-shoulder).length
 if d>57.8:shoulder+=elbow*(d-57.8);d=57.8
 pole=V((-.18,1,-.178+.079*press))
 lateral=(pole-elbow*elbow.dot(pole)).normalized()
 mid=(d*d+31.5**2-26.5**2)/(2*d)
 joint=shoulder+elbow*mid+lateral*math.sqrt(max(.1,31.5**2-mid**2))
 bones={}
 def add(n,pt,M):
  b=Arms[n]
  bones[n]=Matrix.LocRotScale(u(pt),(mirror@M@mirror)@b.matrix_local.to_quaternion().to_matrix(),V((1,1,1)))
 def point(n,p,q,twist=0.):
  b=Arms[n];delta=u(b.tail_local-b.head_local)
  q0=delta.rotation_difference(q-p)
  add(n,p,(Quaternion((q-p).normalized(),radians(twist))@q0).to_matrix())
 add('root',rest('root'),Matrix.Identity(3))
 add('prop_grip',center,Matrix.Identity(3))
 point('upperarm_r',shoulder,joint,-6.-7*press)
 point('forearm_r',joint,wrist,11.-4*press)
 for n in Arms:
  if n.name.endswith('_l'):add(n.name,rest(n.name)+V((-86,-34,-79)),Matrix.Identity(3))
 add('hand_r',wrist,rotation)
 for j,k in enumerate(keys):
  def bn(i):return k+'_'+('tip' if i==3 else '%02d'%(i+1))+'_r'
  a=fit['knuckles'][j]
  follow=tier(f,7+j*.57,16+j*.25)*(1-tier(f,38+(4-j)*.42,45.))
  pos=wrist+rotation@(rest(bn(0))-rest('hand_r'))
  for i in range(3):
   tilt=sum(a[:i+1])
   bend=a[3]+a[4]*i*.5
   if k!='thumb':
    loosen=tier(f,10+j*.25,17.+j*.19)*(1.-tier(f,38.,43.))
    tilt*=.33+.67*loosen
   else:
    tilt+=26.*(1.-follow)
    bend-=6.*(1.-follow)
   mat=rotation@r('Z',-tilt)@r('Y',bend)
   add(bn(i),pos,mat)
   pos+=mat@(rest(bn(i+1))-rest(bn(i)))
  add(bn(3),pos,mat)
 for n,mx in bones.items():
  p=rig.pose.bones[n];x=p.bone.matrix_local
  if p.parent:
   x=bones.get(p.parent.name,p.parent.bone.matrix_local)@p.parent.bone.matrix_local.inverted()@x
  loc,rot,sc=(x.inverted()@mx).decompose()
  if p.rotation_quaternion.dot(rot)<0:rot.negate()
  p.location=loc;p.rotation_quaternion=rot
  p.keyframe_insert(data_path="location",frame=f,group=n)
  p.keyframe_insert(data_path="rotation_quaternion",frame=f,group=n)

 return center,shoulder,wrist,joint
report={}
sweep=[make_pose(j) for j in range(55)]
for layer in act.layers:
 for strip in layer.strips:
  for bag in strip.channelbags:
   for curve in bag.fcurves:
    for kf in curve.keyframe_points:kf.interpolation='LINEAR'
members={k:np.array([v.index for v in body.data.vertices if any(w.weight>.27 and body.vertex_groups[w.group].name.startswith(k+'_') for w in v.groups)]) for k in keys}
for ij in range(217):
 j=ij/4
 i=int(j)
 center,sh,w,el=sweep[i]
 other=offset(path[max(0,min(len(path)-1,i+1-18))])
 center=center.lerp(other,j-i)
 scene.frame_set(i,subframe=j-i)
 bpy.context.view_layer.update()
 pose=body.evaluated_get(bpy.context.evaluated_depsgraph_get()).data
 pts=np.empty(len(pose.vertices)*3,dtype=np.float32)
 pose.vertices.foreach_get('co',pts)
 pts=pts.reshape(-1,3)*[1,-1,1]
 grip0=u(rig.pose.bones['prop_grip'].head)
 # Match the runtime wrist constraint during the lift and return.
 if 17.8<=j<=37:
  delta=grip0+V(fit['wrist'])-u(rig.pose.bones['hand_r'].head)
  pts+=np.asarray(delta)
 xyz=pts-np.asarray(grip0)
 indices=np.where((abs(xyz)<[14,18,16]).all(1))[0]
 scores=distance(xyz[indices])
 desk=pts[(pts[:,0]>-21.)&(pts[:,0]<49)&(pts[:,1]>-51.)&(pts[:,1]<13.)]
 lo=78.88+np.min(desk[:,2]) if len(desk) else 999.
 value=float(scores.min(initial=99))
 entry={'trackError':round((center-grip0).length,4),'grip':round(value,4),'minDesk':round(float(lo),4),'arm':round((sh-el).length+(w-el).length,3)}
 if j==18 or (value<-.0005 and j not in range(19,38)):
  print(j,'hands',[(xyz[a].round(2).tolist(),[body.vertex_groups[v.group].name for v in pose.vertices[a].groups if v.weight>.32]) for a in indices[scores.argsort()[:2]]])
 if j>=18 and j<=37:
  entry['fingers']=[round(float(distance(xyz[members[k]]).min(initial=99)),4) for k in keys]
 report[j]=entry
print("seal shot",report[18],"minimum",min(v['grip'] for v in report.values()),"low",min(v['minDesk'] for v in report.values()),"total",len(pose.vertices))
(dest/'SealContact.json').write_text(json.dumps(report,indent=2))
if '--fit' not in __import__('sys').argv:
 for fr,key in [(0,'Reach'),(17,'Grip'),(21,'Lift'),(24,'Transfer ink'),(36,'Rest'),(41,'Release')]:
  act.pose_markers.new(key).frame=fr
 bpy.ops.object.select_all(action='DESELECT')
 rig.select_set(True);body.select_set(True)
 bpy.context.view_layer.objects.active=rig
 scene.frame_set(0)
 bpy.ops.export_scene.fbx(filepath=str(dest/(name+'.fbx')),use_selection=True,object_types={'ARMATURE','MESH'},apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,use_armature_deform_only=False,bake_anim=True,bake_anim_use_all_bones=True,bake_anim_use_nla_strips=False,bake_anim_use_all_actions=False,bake_anim_step=1,bake_anim_simplify_factor=0,path_mode='AUTO',use_mesh_modifiers=True)
 scene.frame_set(24)
 bpy.context.preferences.filepaths.save_version=0
 bpy.ops.wm.save_as_mainfile(filepath=str(dest/'Seal.blend'),compress=True)
