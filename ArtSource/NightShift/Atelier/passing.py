"""Unreal 30 fps first-person counter-motion for LS_MeetingStaffBadge.
The company badge stays on the original Sequencer track. The five fingers are
fit to its lower border, and the wrist follows the actual tilt after transfer.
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
scene.frame_end=114
scene.render.fps_base=1
rig=next(o for o in scene.objects if o.type=='ARMATURE')
body=max([o for o in scene.objects if o.type=='MESH'],key=lambda s:len(s.data.vertices))
rig.animation_data_clear()
rig.animation_data_create()
name="AN_Accept08"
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
fit=json.loads((atelier/'passing.json').read_text())
sweep=json.loads((atelier/'badge_path.json').read_text())
pieces=np.array(json.loads((atelier/'badge_parts.json').read_text()))
pieces[:,0,0]*=-1
forward=Matrix([[0,1,0],[0,0,1],[1,0,0]])
aim=ypr(*fit['palm'])@forward
origin=V((613,-293,118))
keys=['index','middle','ring','pinky','thumb']
rows=[]
Arms=rig.data.bones
def make_pose(f):
 # x points from the camera down the meeting table, y points to viewer's right.
 xyz=sweep[f]
 center=r('Z',90)@(V(xyz[:3])-origin)
 card=ypr(xyz[5]-90,xyz[4],xyz[3])
 # roll/pitch signs change when taking opposite side of the printed card
 palm=card@aim
 grab=center+card@V(fit['wrist'])
 ease=tier(f,36,62)
 forward0=tier(f,30,64)*(1-tier(f,66,93))
 shoulder=V((-5.+42*forward0,24.4+2*ease,-20.+forward0*2.7))
 free=V((-13.,39.,-51.))
 high=tier(f,42,55)*(1-tier(f,55,62))
 wrist=free.lerp(grab,ease)+V((3*high,7*high,2*high))
 # Separate thumb first and come in under the lower edge. Fingers arch behind it.
 under=tier(f,52,59)*(1-tier(f,59,66))
 wrist.z+=13*tier(f,35,49)*(1-tier(f,50,60))-under*4.37-1.4*tier(f,54,57)*(1-tier(f,57,61))
 wrist.y+=9*tier(f,113,123)
 elbow=(wrist-shoulder).normalized()
 maxarm=57.55
 d=(wrist-shoulder).length
 if d>maxarm:shoulder+=elbow*(d-maxarm)
 d=min(maxarm,d)
 pole=V((-.13,1,-.96));lateral=(pole-elbow*elbow.dot(pole)).normalized()
 mid=(d*d+31.5**2-26.5**2)/(2*d)
 joint=shoulder+elbow*mid+lateral*math.sqrt(max(.1,31.5**2-mid**2))
 # World rotations relative to rest, including forearm supination.
 bones={}
 def add(n,pt,M):
  b=Arms[n]
  bones[n]=Matrix.LocRotScale(u(pt),(mirror@M@mirror)@b.matrix_local.to_quaternion().to_matrix(),V((1,1,1)))
 def point(n,p,q,twist=0.):
  b=Arms[n];delta=u(b.tail_local-b.head_local)
  q0=delta.rotation_difference(q-p)
  add(n,p,(Quaternion((q-p).normalized(),radians(twist))@q0).to_matrix())
 add('root',rest('root'),Matrix.Identity(3))
 add('prop_grip',center,card)
 point('upperarm_r',shoulder,joint, -13*ease)
 point('forearm_r',joint,wrist,-53*ease)
 # Left sleeve stays at the player's side.
 for n in Arms:
  if n.name.endswith('_l'):add(n.name,rest(n.name)+V((-49,-35,-59)),Matrix.Identity(3))
 t=tier(f,44,63)
 palm=ypr(-24,-19,8).to_quaternion().slerp(palm.to_quaternion(),t).to_matrix()
 add('hand_r',wrist,palm)
 for j,name in enumerate(keys):
  def bn(i):return name+'_'+('tip' if i==3 else '%02d'%(i+1))+'_r'
  a=fit['knuckles'][j]
  follow=tier(f,56+j*.32,65.4+j*.09)
  spread=(1-follow)
  pos=wrist+palm@(rest(bn(0))-rest('hand_r'))
  for i in range(3):
   tilt=sum(a[:i+1])*(.38+.62*follow)
   bend=a[3]+a[4]*i*.5
   if name=='index':tilt+=.74*follow
   if name=='thumb':
    tilt+=26*spread
    bend-=11*spread
   else:
    tilt-=(13 if i==0 else 5)*spread
    bend+=spread*(j-1)*3
   mat=palm@r('Z',-tilt)@r('Y',bend)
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
 return center,card,shoulder,wrist,joint
metrics={}
for j in range(139):
 center,card,sh,w,el=make_pose(j)
 if not (37<=j<=114): continue
 scene.frame_set(j)
 bpy.context.view_layer.update()
 ob=body.evaluated_get(bpy.context.evaluated_depsgraph_get())
 mesh=ob.data
 pts=np.empty(len(mesh.vertices)*3,dtype=np.float32)
 mesh.vertices.foreach_get('co',pts)
 pts=pts.reshape(-1,3)*[1,-1,1]
 xyz=(pts-np.asarray(center))@np.asarray(card)
 keep=(abs(xyz)<[8,10,11]).all(-1)
 st=xyz[keep]
 distances=np.array([999.])
 if len(st):
  v=abs(st[:,None,:]-pieces[:,0])-pieces[:,1]
  distances=(np.linalg.norm(np.maximum(v,0),axis=-1)+np.minimum(v.max(-1),0)).min(-1)
  def find(cx):
   ii=distances[cx].argmin()
   return [round(float(distances[cx][ii]),3)]+list(st[cx][ii].round(2)) if np.any(cx) else []
  pair=[find(try0) if np.any(try0) else [] for try0 in (st[:,0]<0,st[:,0]>0)]
 else:pair=[]
 desk=pts[(pts[:,0]>=40.3)&(pts[:,0]<=179.7)&(pts[:,1]>-109)&(pts[:,1]<209)]
 low=118+float(desk[:,2].min()) if len(desk) else 150.
 print('handoff',j,round(float(distances.min()),3),'z min',round(low,2),'wrist',tuple(round(k,1) for k in w))
 metrics[j]={'nearest':pair,'desk':round(low,2),'penetration':round(float(min(0,distances.min())),4),'arm_length':round((sh-el).length+(w-el).length,3)}
(dest/'contact.json').write_text(json.dumps(metrics,indent=2))
if '--fit' not in __import__('sys').argv:
 for fr,key in [(46,'Reach'),(58,'Wait for player'),(66,'Thumb and index close'),(95,'Read'),(120,'Pocket')]:
  act.pose_markers.new(key).frame=fr
 bpy.ops.object.select_all(action='DESELECT')
 rig.select_set(True);body.select_set(True)
 bpy.context.view_layer.objects.active=rig
 scene.frame_set(0)
 bpy.ops.export_scene.fbx(filepath=str(dest/(name+'.fbx')),use_selection=True,object_types={'ARMATURE','MESH'},apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,use_armature_deform_only=False,bake_anim=True,bake_anim_use_all_bones=True,bake_anim_use_nla_strips=False,bake_anim_use_all_actions=False,bake_anim_step=1,bake_anim_simplify_factor=0,path_mode='AUTO',use_mesh_modifiers=True)
 scene.frame_set(70)
 bpy.context.preferences.filepaths.save_version=0
 bpy.ops.wm.save_as_mainfile(filepath=str(dest/'Receive.blend'),compress=True)
