"""Small repeatable video masters with no motion interpolation.
Use the hair render and the alternate lenses at sixty real samples per second.
"""
import sys,subprocess as sp,json,shutil,os,itertools,math
from pathlib import Path
from functools import lru_cache
from array import array
root=Path(__file__).resolve().parents[1];inbox=root/'tmp'
dest=root.parent/'Render'/'Stride'
dest.mkdir(exist_ok=True,parents=True)
COMMON=['-hide_banner','-loglevel','error']
ICC='scale=in_range=full:out_range=limited:out_color_matrix=bt709:flags=lanczos,format=yuv420p'
NAMES={'cs':'Coat','csrear':'Follow','csmap':'Study','csprior':'Original','csfront':'Approach','cs45':'Turn','csback':'BackStudy'}
def run(*args):
    sp.run(['ffmpeg',*COMMON,'-y',*map(str,args)],check=True)
def count(p):
    return int(sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','stream=nb_frames','-of','csv=p=0',str(p)]).decode().strip())
def verify(file,n):
    assert count(file)==n,(file,n,count(file))
    print(file.name,n,'frames',file.stat().st_size,flush=True)
def kind(k):return 'Trot' if k==1 else 'Chase'
def bank(k,tag):
    p=inbox/tag/f'{k:02d}'
    n=32 if k==1 else 28
    q=sorted(p.glob('f_????.png'))
    assert len(q)==n and all(i.name==f'f_{j+1:04d}.png' and i.stat().st_size>66000 for j,i in enumerate(q)),(tag,k,len(q))
    return q
def codec(q):
    return ['-threads','5','-an','-c:v','libx264','-crf',str(q),'-preset','medium','-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','iec61966-2-1','-movflags','+faststart']
def atlas(num,tag):
    label=kind(num)+'-'+NAMES[tag]
    ps=bank(num,tag);n=len(ps)
    out=dest/(label+'.webp')
    run('-start_number','1','-i',ps[0].parent/'f_%04d.png','-vf',
        f'scale=1152:648:flags=lanczos,tile=4x{n//4}:nb_frames={n}',
        '-frames:v','1','-pix_fmt','yuv420p','-vcodec','libwebp','-quality','94','-compression_level','5',out)
    print('Atlas',out.name,out.stat().st_size,flush=True)
def video(num,tag,slow=True):
    label=kind(num)+'-'+NAMES[tag]
    ps=bank(num,tag);n=len(ps)
    out=dest/(label+'.mp4')
    if slow:
        # Dividing the speed by FOUR gives the eye a chance to read each contact.
        # One raw sample is held for four video frames on the second pass.
        chain=f'[0:v]{ICC},split=2[v][s];[v]loop=loop=5:size={n}:start=0,trim=end_frame={6*n},settb=1/60,setpts=N[a];[s]loop=loop=2:size={n}:start=0,trim=end_frame={3*n},settb=1/60,setpts=N*4,fps=60:round=up,tpad=stop=6:stop_mode=clone,trim=end_frame={12*n},settb=1/60,setpts=N[b];[a][b]concat=n=2:v=1:a=0[out]'
        run('-threads','5','-framerate','60','-start_number','1','-i',ps[0].parent/'f_%04d.png','-filter_complex_threads','4','-filter_complex',chain,'-map','[out]','-r','60',*codec(13),out)
        verify(out,n*18)
    else:
        run('-threads','4','-framerate','60','-i',ps[0].parent/'f_%04d.png','-vf',ICC,*codec(13),out)
        verify(out,n)
def clip(k,tag,both=True):
    atlas(k,tag)
    if both:video(k,tag)
if __name__=='__main__':
    for arg in sys.argv[1:]:
        mode,i,k=arg.split(',')
        if mode=='atlas':atlas(int(i),k)
        elif mode=='movie':video(int(i),k)
        else:clip(int(i),k)
