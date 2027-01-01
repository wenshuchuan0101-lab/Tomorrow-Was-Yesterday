"""Hand presses the handset's call key. Uses OfficeArms in the user's project.
Coordinates in cm, relative to the phone body. Body animation and handheld lens
motion are separate so the same grip works at 16:9 and in the editor."""
from pathlib import Path
import sys
atelier=Path(__file__).resolve().parent
passscript=(atelier/'passing.py').read_text('utf8')
exec(passscript[passscript.index('from pathlib import Path'):passscript.index("fit=json.loads")].replace('AN_Accept08','AN_LastCall').replace('scene.frame_end=114','scene.frame_end=69'))
fit=json.loads((atelier/'mobile_pose.json').read_text())
forward=Matrix([[0.,1.,0.],[-.8,0.,.6],[.6,0.,.8]])
keys=['index','middle','ring','pinky','thumb']
Arms=rig.data.bones
wrist=V(fit['wrist'])
wrist+=V((.139,.057,0))
palm=ypr(*fit['palm'])@forward
def setpose(f):
 center=V((0.,0.,0.));card=Matrix.Identity(3)
 # Right arm has to reach around the case. The elbow hangs down and away
 # from the table. Thumb rests clear of the glass until the final call.
 ease=1.
 shoulder=V((-36.,16.,-13.))
 press=tier(f,15,27)*(1-tier(f,30,45))
 elbow=(wrist-shoulder).normalized()
 d=(wrist-shoulder).length
 pole=V((-.24,.67,-.93));lateral=(pole-elbow*elbow.dot(pole)).normalized()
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
 add('prop_grip',center,card)
 point('upperarm_r',shoulder,joint,-18)
 # Align the broad back of the forearm with the palm.
 v=(wrist-joint).normalized()
 e=Arms['forearm_r'];d0=u(e.tail_local-e.head_local)
 rotation=d0.rotation_difference(wrist-joint).to_matrix()
 a0=V((0.,1.,0.))
 a1=rotation@a0;a2=palm@a0
 a1=(a1-v*v.dot(a1)).normalized()
 a2=(a2-v*v.dot(a2)).normalized()
 turn=math.atan2(v.dot(a1.cross(a2)),a1.dot(a2))
 point('forearm_r',joint,wrist,math.degrees(turn)*.91)
 for n in Arms:
  if n.name.endswith('_l'):add(n.name,rest(n.name)+V((-99,-65,-100)),Matrix.Identity(3))
 add('hand_r',wrist,palm)
 for j,key in enumerate(keys):
  def bn(i):return key+'_'+('tip' if i==3 else '%02d'%(i+1))+'_r'
  a=fit['knuckles'][j]
  pos=wrist+palm@(rest(bn(0))-rest('hand_r'))
  for i in range(3):
   tilt=sum(a[:i+1])
   bend=a[3]+a[4]*i*.5
   if key=='thumb':
    tilt+=[4.5,0.,-9.4][i]+[3.5,11.,22.][i]*(1-press)
    bend-=[-1.5,-2.2,-3.][i]*(1-press)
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
 return joint
def body_distance(c):
 a=np.abs(c)
 corner=a[:,1:]-np.array([3.16,7.31])
 d0=np.linalg.norm(np.maximum(corner,0),axis=1)+np.minimum(corner.max(-1),0)-.50
 lip=np.stack([a[:,0]-.30,d0],-1)
 return np.linalg.norm(np.maximum(lip,0),axis=1)+np.minimum(lip.max(-1),0)-.12
metrics={}
for j in range(70):
 elbow=setpose(j)
 scene.frame_set(j);bpy.context.view_layer.update()
 ob=body.evaluated_get(bpy.context.evaluated_depsgraph_get())
 mesh=ob.data
 pts=np.empty(len(mesh.vertices)*3,dtype=np.float32)
 mesh.vertices.foreach_get('co',pts)
 pts=pts.reshape(-1,3)*[1,-1,1]
 diff=body_distance(pts)
 front=(pts[:,0]<-.08)&(pts[:,1]>.0)&(pts[:,1]<3.6)
 nearest=lambda f:np.round(pts[f][np.argmin(diff[f])],3).tolist() if f.any() else []
 metrics[j]={'min':round(float(diff.min()),5),'nearest':nearest(diff<40),'touch':nearest(front),'phone':round(float(diff[front].min()),4) if front.any() else 30.,'penetrating':int((diff<0).sum()),'elbow':list(elbow)}
 if j in [0,18,21,25,27,39,45]:print('PHONE',j,metrics[j])
(dest/'mobile_contact.json').write_text(json.dumps(metrics,indent=2))
if '--fit' not in sys.argv:
 for fr,key in [(0,'Wait'),(15,'Close thumb'),(27,'Receive no reply'),(45,'Release')]:
  act.pose_markers.new(key).frame=fr
 bpy.ops.object.select_all(action='DESELECT')
 rig.select_set(True);body.select_set(True)
 bpy.context.view_layer.objects.active=rig
 scene.frame_set(0)
 bpy.ops.export_scene.fbx(filepath=str(dest/(name+'.fbx')),use_selection=True,object_types={'ARMATURE','MESH'},apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,use_armature_deform_only=False,bake_anim=True,bake_anim_use_all_bones=True,bake_anim_use_nla_strips=False,bake_anim_use_all_actions=False,bake_anim_step=1,bake_anim_simplify_factor=0,path_mode='AUTO',use_mesh_modifiers=True)
 scene.frame_set(27)
 bpy.context.preferences.filepaths.save_version=0
 bpy.ops.wm.save_as_mainfile(filepath=str(dest/'LastCall.blend'),compress=True)

