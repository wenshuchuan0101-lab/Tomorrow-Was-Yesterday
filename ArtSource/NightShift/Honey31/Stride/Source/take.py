"""Offline render a chosen set of frames of a saved, self-contained blend."""
import bpy as B, sys, os, json, time
from pathlib import Path
from mathutils import Vector, Matrix
D=B.data;Sc=B.context.scene
root=Path(__file__).resolve().parents[1]
args=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
def opt(key,default):
    return next((type(default)(a.split('=',1)[-1]) for a in args if a.startswith(key+'=')),default)
def gpu():
    if 'cpu' in args:
        Sc.cycles.device='CPU'
        print('CYCLES DEVICE CPU',flush=True)
        return
    prefs=B.context.preferences.addons["cycles"].preferences
    prefs.compute_device_type='OPTIX';prefs.refresh_devices()
    for device in prefs.devices:device.use=(device.type=='OPTIX')
    Sc.cycles.device='GPU' if any(d.use for d in prefs.devices) else 'CPU'
    print('CYCLES DEVICE',Sc.cycles.device, [d.name for d in prefs.devices if d.use],flush=True)
def frames():
    seq=[]
    for s in opt('frames','1-354').split(','):
        if '-' in s:
            a,b=s.split('-');seq+=list(range(int(a),int(b)+1,opt('step',1)))
        elif s:seq.append(int(s))
    return seq
def setcam(title):
    Sc.camera=next(c for c in D.objects if c.type=='CAMERA' and c.name.startswith(title))
def setup():
    global Sc
    if "desk" in args:
        Sc=next(s for s in D.scenes if s.name.startswith('02    |'))
        B.context.window.scene=Sc
    if "proxy" in args:
        for ob in D.objects:
            if ob.type=='CURVES':
                for mod in ob.modifiers:
                    if mod.name.startswith("Preview"):mod.show_render=True
    gpu()
    Sc.render.engine='CYCLES'
    Sc.render.resolution_x=opt('w',1920);Sc.render.resolution_y=opt('h',1080);Sc.render.resolution_percentage=100
    Sc.cycles.samples=opt('s',32)
    Sc.cycles.use_denoising=True;Sc.cycles.denoiser='OPENIMAGEDENOISE'
    Sc.cycles.denoising_use_gpu='gpudenoise' in args
    Sc.cycles.denoising_prefilter='ACCURATE'
    Sc.cycles.denoising_quality='HIGH'
    Sc.render.use_persistent_data=('persist' in args)
    # Fresh Cycles data per frame isolates animated hair shading from stale pass data.
    Sc.render.image_settings.file_format='PNG';Sc.render.image_settings.color_mode='RGB'
    Sc.render.image_settings.color_depth='8';Sc.render.image_settings.compression=opt('compress',21)
    Sc.cycles.adaptive_threshold=opt('thresh',.017)
    Sc.cycles.adaptive_min_samples=opt('min',6)
    Sc.render.use_motion_blur=opt('shutter',.24)>0.
    if Sc.render.use_motion_blur:Sc.render.motion_blur_shutter=opt('shutter',.24)
    Sc.cycles.max_bounces=opt('bounces',7)
    Sc.cycles.use_animated_seed='vary' in args
    setcam(opt('cam','B   |' if 'desk' in args else 'A   |'))
    if 'dof' in args:Sc.camera.data.dof.use_dof=True
    if 'pinhole' in args:Sc.camera.data.dof.use_dof=False
    if opt("fstop",0.)>0:Sc.camera.data.dof.aperture_fstop=opt('fstop',4.)
    if 'lens' in [q.split('=')[0] for q in args]:Sc.camera.data.lens=opt('lens',68.)
    if 'nokey' in args:
        for col in D.collections:
            if col.name.startswith('Ctrl'):col.hide_render=True
def take():
    setup()
    out=root/opt('out','tmp/frames')
    out.mkdir(parents=True,exist_ok=True)
    start=time.perf_counter()
    count=0
    ts=frames()
    for i,j in enumerate(ts):
        file=out/('%s%04d.png'%(opt('prefix','f_'),j))
        if file.exists() and 'update' not in args:continue
        real=opt('start',1.)+(j-1)/opt('sub',1.)
        Sc.frame_set(int(real),subframe=real-int(real))
        Sc.render.filepath=str(file)
        t=time.perf_counter()
        B.ops.render.render(write_still=True)
        if not file.is_file() or file.stat().st_size<4200:raise RuntimeError(file)
        count+=1
        if i%5==0 or i==len(ts)-1:
            print('FRAME %s | %d of %d | %.3fs | avg %.3fs | elapsed %.1fs'%(file.name,i+1,len(ts),time.perf_counter()-t,(time.perf_counter()-start)/count,time.perf_counter()-start),flush=True)
if __name__=='__main__':take()
