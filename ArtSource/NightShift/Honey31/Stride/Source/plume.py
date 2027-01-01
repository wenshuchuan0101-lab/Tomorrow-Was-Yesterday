"""A separate still for checking rear paw contacts and the tail fan.
Run only on the linked Miel-Light.blend, in a background Blender process.
No source blend or animation is saved or changed.
"""
import bpy as b, json, sys
import numpy as np
from pathlib import Path
from mathutils import Vector
src=Path(__file__).resolve().parent
sys.path.insert(0,str(src))
import take
S=b.context.scene
rig=next(m for m in S.objects if m.type=='ARMATURE')
assert rig.override_library and S.name.startswith('03 ')
def sample(j):
    S.frame_set(j)
    view=S.camera
    dg=b.context.evaluated_depsgraph_get()
    ob=rig.evaluated_get(dg)
    frame=view.matrix_world.inverted()@ob.matrix_world
    t=ob.pose.bones
    def ndc(p):
        co=frame @ p
        return np.round([.5-view.data.lens*co.x/(view.data.sensor_width*co.z),.5-16/9*view.data.lens*co.y/(view.data.sensor_width*co.z),-co.z],4)
    a=ndc(t['Tail.01'].head)
    z=ndc(t['Tail.10'].tail)
    left=ndc(t['HindToe.L'].tail)
    right=ndc(t['HindToe.R'].tail)
    tail=S.objects['Silk   ·   Tail'].evaluated_get(dg)
    m=view.matrix_world.inverted()@tail.matrix_world
    p=tail.data.position_data
    pos=np.empty(len(p)*3,'f')
    p.foreach_get('vector',pos)
    local=pos.reshape(-1,3)
    vc=local@np.array(m.to_3x3()).T+np.array(m.translation)
    xy=.5-vc[:,:2]/vc[:,2:3]*np.array((1.,16/9))*view.data.lens/view.data.sensor_width
    dist=np.percentile(-vc[:,2],[1,16,50,84,99])
    xx=np.percentile(xy,[1,99],axis=0)
    return dict(frame=j,from_camera_m=dist,box_01_99=xx,root=a,tip=z,left=left,right=right,
                aperture=view.data.dof.aperture_fstop,focus=view.data.dof.focus_distance,lens=view.data.lens)
def output(j):
    data=sample(j)
    take.setup()
    # Isolate the still camera to keep the motion and focus F-curves on the live camera untouched.
    view=S.camera
    photo=b.data.objects.new('Feathers / 尾羽',view.data.copy())
    photo.data.animation_data_clear()
    S.collection.objects.link(photo)
    photo.matrix_world=view.matrix_world
    photo.data.dof.use_dof=True
    photo.data.dof.focus_object=None
    near,_,mid,_,far=data['from_camera_m']
    # Balance the slight arch of the entire tail, including the closer individual silk tips.
    distance=take.opt('focus',float(.45*mid+.55*2*near*far/(near+far)))
    photo.data.dof.focus_distance=distance
    photo.data.dof.aperture_fstop=take.opt('stillstop',4.6)
    photo.data.lens=data['lens']*take.opt('tight',1.)
    S.camera=photo
    b.context.view_layer.update()
    folder=src.parent/take.opt('out','tmp/feathers')
    folder.mkdir(parents=True,exist_ok=True)
    dest=folder/f'f_{j:04d}.png'
    if dest.exists() and 'update' not in sys.argv:raise FileExistsError(dest)
    S.render.filepath=str(dest)
    data.update(f_number=photo.data.dof.aperture_fstop,focus_m=distance,final_lens=photo.data.lens,
                resolution=[S.render.resolution_x,S.render.resolution_y],samples=S.cycles.samples,
                shutter=S.render.motion_blur_shutter if S.render.use_motion_blur else 0)
    print('Camera',data,flush=True)
    b.ops.render.render(write_still=True)
    (folder/f'frame_{j:04d}.json').write_text(json.dumps(data,indent=2,default=lambda a:a.tolist()),encoding='utf8')
if __name__=='__main__':
    candidates=take.frames()
    if 'scan' in take.args:
        for f in candidates:
            r=sample(f)
            print('F',f,'shoot',(r['tip']-r['root'])[:2].round(3),'bounds',r['box_01_99'].ravel().round(2),'depth',np.round(r['from_camera_m'][::2],2),'pads',r['left'][1].round(2),r['right'][1].round(2))
    else:
        assert len(candidates)==1
        output(candidates[0])
