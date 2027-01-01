"""Small action-library portraits from the selected actions on the same Blender model."""
from pathlib import Path
import bpy as B,sys,os,numpy as np
from mathutils import Vector
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Source'))
import review,take
C=B.context;D=B.data;S=C.scene
rig=next(o for o in S.objects if o.type=='ARMATURE')
by_id={int(a.name[:2]):a for a in D.actions if a.name[:2].isdigit()}
for i,a in enumerate(sorted((a for a in D.actions if a.name.startswith('Pose  ')), key=lambda a:a.name)):by_id[11+i]=a
take.setup()
cam=next(o for o in S.objects if o.type=='CAMERA' and o.name.startswith('E   |'))
S.camera=cam
cam.data.dof.use_dof=True
cam.data.dof.aperture_fstop=5.6
cam.data.dof.focus_distance=4.6
S.render.use_motion_blur=False
output=root/take.opt('out','tmp/icons')
output.mkdir(exist_ok=True,parents=True)
target=take.frames()
def fit(title,look,angle,elev,delta=0.):
    p0,q=review.pose(look,angle,elev,460.)
    cam.location=p0;cam.rotation_quaternion=q
    S.frame_set(S.frame_current)
    C.view_layer.update()
    dg=C.evaluated_depsgraph_get()
    pts=[]
    for name in ['Head','Nose','Jaw','Coat','Ear.L','Ear.R','Tail','Silk   ·   Coat','Silk   ·   Ear.R','Silk   ·   Ear.L','Silk   ·   Head','Silk   ·   Tail']:
        o=D.objects[name].evaluated_get(dg)
        v=o.data.position_data if o.type=='CURVES' else o.data.vertices
        p=np.empty(len(v)*3,'f')
        v.foreach_get('vector' if o.type=='CURVES' else 'co',p)
        m=cam.matrix_world.inverted()@o.matrix_world
        pts.append(p.reshape(-1,3)[::21]@np.array(m.to_3x3()).T+np.array(m.translation))
    xyz=np.concatenate(pts)
    # Centre from the visible silhouette rather than the root point.
    ratio=S.render.resolution_y/S.render.resolution_x
    for i in range(2):
        uv=xyz[:,:2]/(-xyz[:,2:3])
        offset=.5*(uv.max(0)+uv.min(0))*4.6
        xyz[:,:2]-=offset[None,:]
        cam.location+=q@Vector((*offset,0.))
    uv=xyz[:,:2]/(-xyz[:,2:3])
    fov=max(np.abs(uv[:,0]).max(),np.abs(uv[:,1]).max()/ratio)
    cam.data.lens=(.444/fov)*36.
shots=[
   # action, time, camera azimuth and height, display elevation during the leap
   (0,316,121.,8.2,0.), (1,2,151.,8.,0.), (2,12,72.,6.35,0.), (3,34,35.,8.,0.),
   (4,37,13.,9.1,0.), (5,39,137.,5.9,0.), (6,6,32.,3.1,0.), (7,9,75.,6.,0.),
   (8,11,91.,7.6,.622),(9,24,66.,14.,0.),(10,59,114.,15.,0.),(11,1,179.,7.3,0.),(12,1,137.,6.5,0.)]
for i,f,a,b,h in shots:
    if i not in target or i not in by_id:continue
    dest=output/f'f_{i:04d}.png' if i<11 else output/f'pose_{i-11}.png'
    if dest.exists() and 'update' not in take.args:continue
    action=by_id[i]
    rig.animation_data.action=action
    rig.animation_data.action_slot=action.slots[0]
    if i>=11:rig.location=(0.,0.,0.)
    rig.delta_location.z=h
    S.frame_set(f)
    fit(i,(-10.,0.,49.),a,b,h)
    print(i,action.name,'at',f,'frame',S.frame_current,cam.data.lens,flush=True)
    S.render.filepath=str(dest)
    B.ops.render.render(write_still=True)
