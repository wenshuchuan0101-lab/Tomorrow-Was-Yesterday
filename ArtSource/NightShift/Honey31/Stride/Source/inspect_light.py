"""One-off diagnostic for the moving lens. Reports foreground tangencies and actual tip clearance."""
import bpy, sys,math
import numpy as np
from mathutils import Vector
from bpy_extras.object_utils import world_to_camera_view
sc=bpy.context.scene;c=sc.camera
rig=next(o for o in sc.objects if o.type=='ARMATURE')
flowers=[o for o in sc.objects if o.name.startswith(('Poppy   /   welcome','A final breath','Light in the grass','Butter yellow','Petal   /   across'))]
def behind(x,y):
    v=c.data.view_frame(scene=sc)
    p=c.matrix_world@v[0].lerp(v[1],y).lerp(v[3].lerp(v[2],y),1.-x)
    ray=(p-c.location).normalized()
    start=c.location+ray*(c.data.dof.focus_distance+1.27)
    h,hit,n,idx,o,m=sc.ray_cast(dg,start,ray)
    print(x,y,o.name if o else '_',idx,[round(v*100) for v in hit])
def pixel(v):
    return np.asarray(world_to_camera_view(sc,c,v))
def diag(t):
    global dg
    sc.frame_set(t)
    dg=bpy.context.evaluated_depsgraph_get()
    fake=rig.evaluated_get(dg)
    def at(b):return fake.matrix_world@fake.pose.bones[b].head
    m=[at(b) for b in ['Head','Chest','Pelvis','Tail.02','Tail.04','Tail.08','ForeArm.L','ForeArm.R','HindShin.L','HindShin.R']]
    for petal in flowers:
        g=petal.evaluated_get(dg)
        centre=g.matrix_world@Vector((.027,0.,.02))
        proj=pixel(centre)
        if proj[2]<=0 or proj[0]<-.18 or proj[0]>1.18 or proj[1]<-.2 or proj[1]>1.2:continue
        lp=[(p-centre).length for p in m]
        k=lp.index(min(lp))
        if lp[k]<.312:
            print('near',t,petal.name,k,round(lp[k],3),proj.round(2))
        eye=pixel(at('Iris.L'))
        if abs(proj[0]-eye[0])<.112 and abs(proj[1]-eye[1])<.163 and proj[2]<eye[2]:
            print('eye',t,petal.name,proj.round(2),eye.round(2))
    if t==243:
        for x,y in [(.314,.11),(.296,.066),(.359,.141),(.231,.06),(.554,.36),(.742,.08),(.69,.46)]:behind(x,y)
if 'fast' in sys.argv:
    for t in [*range(1,28),243]:diag(t)
else:
    for t in range(1,263):diag(t)
