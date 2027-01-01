"""Save two Blender scenes which share a single puppy. No runtime scripts."""
from pathlib import Path
import bpy as B,sys,os
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Source'))
import review,desk
args=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
def opt(name,d):return next((x.split('=',1)[1] for x in args if x.startswith(name+'=')),d)
C=B.context;D=B.data;S=C.scene
C.preferences.filepaths.save_version=0
S.name='01    |    小金毛    ·    动作试镜'
rig=next(o for o in S.objects if o.name.startswith('Miel  /') and o.type=='ARMATURE')
angles=next(c for c in D.collections if c.name.startswith('Angles   /'))
studio=next(c for c in D.collections if c.name.startswith('Studio   /'))
rail=D.objects['Light rail']
sync=rail.constraints.new('COPY_LOCATION')
sync.name='Match character travel'
sync.target=rig;sync.use_x=True;sync.use_y=False;sync.use_z=False
tail=review.tail_lens(rig,angles)
solo=review.library_lens(rig,angles)
cam=S.camera
S.render.resolution_percentage=100
S.render.resolution_x=1920;S.render.resolution_y=1080
S.render.filepath='//Render/Studio_'
S.render.fps=30;S.sync_mode='FRAME_DROP'
S.frame_start=1;S.frame_end=354
S.render.motion_blur_shutter=.194
S.render.use_motion_blur=True
S.render.image_settings.color_mode='RGB';S.render.image_settings.file_format='PNG'
if 'fullres' not in args:review.simplify()
S.frame_set(134)
print('A',S.name,S.camera.name,flush=True)
scene=desk.distance_scene()
review.clean_sight_line(scene.camera,rig)
for mr in S.timeline_markers:
    scene.timeline_markers.new(mr.name,frame=mr.frame)
C.window.scene=scene
for o in scene.objects:
    if o.name.startswith(('Socket   ·','Window bar')):o.hide_set(True)
C.view_layer.objects.active=rig
rig.select_set(True)
scene.frame_set(134)
C.window.scene=S
S.frame_set(134)
for sc in (S,scene):
    sc.world.color=(.155,.229,.206)
    sc.unit_settings.system='METRIC'
    sc.unit_settings.length_unit='CENTIMETERS'
    sc.unit_settings.scale_length=1.
    sc.cycles.samples=38;sc.cycles.device='GPU'
    sc.cycles.use_adaptive_sampling=True;sc.cycles.adaptive_min_samples=12;sc.cycles.adaptive_threshold=.02
    sc.cycles.use_denoising=True
    sc.cycles.denoiser='OPENIMAGEDENOISE';sc.cycles.denoising_prefilter='ACCURATE'
    sc.cycles.denoising_quality='HIGH'
    sc.render.use_persistent_data=False
    sc.render.image_settings.compression=21
print('B',scene.name,scene.camera.name,len(scene.objects),flush=True)
S['Miel']='同一只幼犬。F12 渲染完整毛发。第二个场景校验跟随距离。'
scene['Miel']='桌面试色布景，按游戏相机参数估算宠物的屏幕大小。'
rig['Library']='00  试镜。01–10  原地动作。Root 不含路径位移。'
rig['Plume']='Tail.01 至 Tail.10 控制姿态。尾尖长毛的随动量由 Tail.10 上的 Drift 和 Rise 控制。'
rig['Coat']='F12 完整密度。关掉曲线修改器 Preview 的视口图标可在视口查看全部毛发。'
for a in D.actions:
    if a.name[0].isnumeric() and 'Notes' in a:
        a.use_fake_user=True
        a.asset_mark()
        a.asset_data.description=a['Notes']
        image=root/'tmp'/'icons'/('f_'+str(int(a.name[:2])).zfill(4)+'.png')
        if 'thumbs' in args:review.preview_clip(a,image if image.is_file() else root.parent/'tmp'/'icons'/image.name)
review.pose_library(root,rig,'thumbs' in args)
review.screen_setup(S,rig,cam,solo)
readme=root/'阅读说明.txt'
if readme.is_file():review.note('小金毛   /   阅读说明',readme.read_text(encoding='utf-8'))
if 'pair' in args:review.packed_preview(root.parent/'Render'/'Miel-Pair.png')
target=(root/opt('to','../Miel-Stride.blend')).resolve()
assert target != (root.parent/'Miel.blend').resolve()
B.ops.wm.save_as_mainfile(filepath=str(target),compress=True,check_existing=False,relative_remap=False)
print('Wrote',target,target.stat().st_size,flush=True)
