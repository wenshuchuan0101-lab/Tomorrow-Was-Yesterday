"""Encode and compare a fully rendered action take. Requires ffmpeg and ffprobe.
Expects f_0001.png through the last frame. Leaves all sources alone.
"""
import subprocess as sp, re, json, sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
stats=json.loads((root/'Source/Checks/actions.json').read_text(encoding='utf8'))
data={int(k[:2]):(v['loaded_samples']-(1 if 'loop_seam_error' in v else 0)) for k,v in stats['actions'].items()}
report=root/'Source/Checks/action_video.json'
out=json.loads(report.read_text('utf-8')) if report.is_file() else {}
def run(args):
    c=sp.run([str(v) for v in args],stdout=sp.PIPE,stderr=sp.PIPE,encoding='utf8',errors='replace')
    if c.returncode:
        print(c.stderr[-1700:],flush=True)
        c.check_returncode()
    return c.stdout,c.stderr
def check(i):
    n=data[i];tag=f'{i:02d}';folder=root/'tmp/bank'/tag;frames=folder/'f_%04d.png'
    have=[f.name for f in sorted(folder.glob('f_*.png'))]
    assert have==[f'f_{j:04d}.png' for j in range(1,n+1)],(tag,len(have),n)
    destination=root/'Render/Actions'/(tag+'.mp4')
    destination.parent.mkdir(exist_ok=True)
    if not destination.exists():
        run(['ffmpeg','-n','-loglevel','error','-framerate','30','-start_number','1','-i',frames,'-an','-vf','scale=in_range=full:out_range=limited:out_color_matrix=bt709,format=yuv420p','-threads','4','-c:v','libx264','-crf','13','-preset','slow','-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart',destination])
    props=run(['ffprobe','-v','error','-count_frames','-select_streams','v:0','-show_entries','stream=codec_name,width,height,r_frame_rate,nb_frames,nb_read_frames,duration,color_space','-of','json',destination])
    brief=json.loads(props[0])['streams'][0]
    assert int(brief['nb_read_frames'])==n==int(brief['nb_frames'])
    assert brief['r_frame_rate']=='30/1' and brief['color_space']=='bt709'
    assert abs(float(brief['duration'])-n/30.)<.00005
    x=run(['ffmpeg','-hide_banner','-loglevel','info','-threads','3','-i',destination,'-framerate','30','-i',frames,'-filter_complex','[0:v]settb=1/30[decoded];[1:v]settb=1/30,scale=in_range=full:out_range=limited:out_color_matrix=bt709,format=yuv420p[ref];[decoded][ref]ssim','-frames:v',str(n),'-an','-f','null','-'])
    ssim=float(re.search(r'All:([.0-9]+)',x[1]).group(1))
    brief['ssim']=ssim
    out[tag]=brief
    report.write_text(json.dumps(out,indent=2,sort_keys=True),encoding='utf-8')
    print('OK',tag,n,str(brief['width'])+'x'+str(brief['height']),'ssim',ssim,flush=True)
    if ssim<.98:print('Recheck compression',tag,flush=True)
if __name__=='__main__':
    for k in sys.argv[1:] or data.keys():
        check(int(k))
