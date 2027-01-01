"""Independent, offline check of the review files, using FFmpeg and NumPy.
Run from any directory. Report is written only on --record and a full pass.
The optional source comparison requires the temporary PNGs.
"""
from html.parser import HTMLParser
from pathlib import Path
from urllib.parse import unquote, urlparse
from importlib.util import spec_from_file_location, module_from_spec
import subprocess as sp
import sys, json
import numpy as np
root=Path(__file__).resolve().parents[2]
render=root/'Render'/'Stride'
checks=root/'Stride'/'Source'/'Checks'
source_bank=root/'Stride'/'tmp'
if '--staged' in sys.argv:
    source_bank=source_bank/'refine'
    render=source_bank/'delivery'
partial='--partial' in sys.argv
compare='--compare' in sys.argv
def run(program,*opts):
    r=sp.run([program,'-v','error',*map(str,opts)],check=True,capture_output=True)
    if r.stderr.strip(): raise RuntimeError(r.stderr.decode('utf-8','replace'))
    return r.stdout
def probe(path,w,h):
    info=json.loads(run('ffprobe','-select_streams','v:0','-show_entries',
        'stream=codec_name,width,height,r_frame_rate,nb_frames,duration,color_space,color_transfer,color_primaries,pix_fmt',
        '-of','json',path))['streams'][0]
    assert (info['width'],info['height'])==(w,h),(path,info)
    info['file']=str(path.relative_to(root)).replace('\\','/')
    return info
def decode(path,w,h,video=True):
    vf=f'scale={w}:{h}:flags=area'+(':in_color_matrix=bt709' if video else '')
    x=run('ffmpeg','-xerror','-threads','3','-i',path,'-an','-filter_threads','2','-vf',vf,
          '-f','rawvideo','-pix_fmt','rgb24','-')
    return np.frombuffer(x,'u1').reshape(-1,h,w,3)
def image(name,w,h):
    img=render/name
    d=probe(img,w,h)
    assert len(decode(img,128,72,False))==1
    return {k:d[k] for k in ('file','width','height','codec_name')}
def video(name,n,fps,w,h,source=None):
    path=render/(name+'.mp4')
    v=probe(path,w,h)
    assert int(v['nb_frames'])==n and v['codec_name']=='h264' and v['pix_fmt']=='yuv420p',v
    assert v['r_frame_rate']==f'{fps}/1' and abs(float(v['duration'])-n/fps)<.0001,v
    assert v['color_space']=='bt709',v
    # Older previews only carry the matrix. Check all tags on the final revision.
    if partial and name.endswith(('-Layers','-Compare')):
        v['unspecified_tags']=[k for k in ('color_transfer','color_primaries') if k not in v]
    else:
        assert v['color_transfer']=='iec61966-2-1' and v['color_primaries']=='bt709',v
    # Decode every frame, preserve widescreen aspect, catch blank and dropped frames.
    tw,th=(192,108) if w*9==16*h else (384,108)
    raw=decode(path,tw,th)
    assert raw.shape==(n,th,tw,3)
    light=raw.mean((1,2,3))
    assert light.min()>8. and light.max()<248.,(name,light.min(),light.max())
    delta=np.abs(np.diff(raw.astype(np.int16),axis=0)).mean((1,2,3))
    v['decoded_frames']=len(raw)
    v['mean_rgb_range']=np.round([light.min(),light.max()],3).tolist()
    v['deltas_median_p95_max']=np.percentile(delta,[50,95,100]).round(4).tolist()
    v['largest_delta_at']=int(delta.argmax())+2
    v['exact_repeats_at']=(np.where(delta==0.)[0]+2).tolist()
    # The loop comparators include intentional slow playback. The three single takes do not.
    if source is not None:
        assert not v['exact_repeats_at'],v
        assert max(delta)<40.,v
    if source is not None and compare:
        src=source_bank/source
        sample={1,n,int(v['largest_delta_at']),n//2,n//3,2*n//3}
        if name=='Miel-Light':sample.update([32,95,119,156,170,205,219,220,221,246])
        elif name in ('Miel-Performance','Miel-Follow'):sample.update([71,134,205,226,288])
        else:sample.update([2,n-1])
        diffs={}
        for k in sorted(sample):
            ref=decode(src/f'f_{k:04d}.png',tw,th,False)[0].astype('f')
            err=np.abs(raw[k-1].astype('f')-ref)
            diffs[k]=round(float(err.mean()),4)
        assert max(diffs.values())<4.,diffs
        v['source_sample_mean_absolute_error_255']=diffs
    print(name,n,'peak',v['largest_delta_at'],v['deltas_median_p95_max'],'repeats',
          len(v['exact_repeats_at']),'vs render',max(v.get('source_sample_mean_absolute_error_255',{0:0}).values()),flush=True)
    return v
class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.refs=set()
    def handle_starttag(self,tag,attrs):
        for field,url in attrs:
            if field in ('src','href','poster') and url and not url.startswith('#') and not urlparse(url).scheme:
                clean=unquote(url.split('#')[0])
                p=(root/clean).resolve()
                assert p.is_relative_to(root) and p.is_file(),p
                self.refs.add(clean)
def legacy():
    s=spec_from_file_location('media_v1',root/'Source'/'media_check.py')
    v1=module_from_spec(s)
    s.loader.exec_module(v1)
    out=[v1.webp()]
    for name,n in [('Miel-Performance',354),('Miel-Follow',354),('Miel-Plume',180)]:
        out.append(v1.detail(root/'Render'/(name+'.mp4'),n))
    for k,n in enumerate([16,14,49,96,97,12,52,22,129,96],1):
        out.append(v1.detail(root/'Render'/('Actions/%02d.mp4'%k),n,k in (1,2,4,10)))
    return out
def main():
    movies=[];images=[]
    if not partial:movies.append(video('Miel-Light',262,30,1920,1080,'windowfilm'))
    movies.extend([video('Miel-Performance',354,30,1920,1080,'perform'),video('Miel-Follow',354,30,1920,1080,'deskfilm')])
    for name,t in [('Chase',28),('Trot',32)]:
        for view in (('Coat','Follow','Study','Original') if partial else ('Coat','Follow','Study','BackStudy','Original')):images.append(image(name+'-'+view+'.webp',4608,648*t//4))
        for view in ('Coat','Follow'):movies.append(video(name+'-'+view,t*18,60,1536,864))
        for view in ('Compare','Layers'):movies.append(video(name+'-'+view,t*17,60,2304,648))
    for label in ('RunUp','FullStride','FromBehind','LookBack'):
        images.append(image(label+'.webp',560,315));images.append(image(label+'.png',2880,1620))
    if not partial or (render/'TailStudy.png').is_file():
        images.extend([image('TailStudy.webp',560,315),image('TailStudy.png',3840,2160)])
    if '--actions' in sys.argv:
        from hashlib import sha256
        gallery=json.loads((checks.parent/'shots.json').read_text('utf-8'))
        proof=(source_bank if '--staged' in sys.argv else checks)/'action_video.json'
        listing={r['file']:r for r in json.loads(proof.read_text('utf-8'))}
        for code,button,title,caption,cues,sub,n,thumb,tag,stem,loop in gallery:
            images.append(image(stem+'.webp',368,207))
            path=render/(stem+'.mp4')
            row=listing[path.name]
            assert row['sha256']==sha256(path.read_bytes()).hexdigest()
            assert row['frames']==n and row['frames_per_second']==sub*30
            assert row['ssim']>.98 and row['poster_pose']==thumb
            if code!='perform':
                v=video(stem,n,30*sub,1920,1080,tag)
                v['ssim']=row['ssim']
                if loop:
                    both=decode(path,192,108)
                    seam=np.abs(both[-1].astype('i2')-both[0]).mean()
                    v['loop_seam_mae']=round(float(seam),3)
                    assert seam<40,(stem,seam)
                movies.append(v)
    links=Links()
    page=(root/'看跑姿.html').read_text(encoding='utf8')
    links.feed(page);links.close()
    if not partial and '--staged' not in sys.argv:
        assert "Miel-Light.mp4" in page and 'Miel-Light.blend' in page
        if '--actions' in sys.argv:assert all(item[9] in page for item in gallery)
    report=dict(movies=movies,images=images,relative_links=sorted(links.refs))
    if '--legacy' in sys.argv:report['originals']=legacy()
    print('OK', len(movies),'movies',sum(int(k['nb_frames']) for k in movies),'frames',len(images),'images',len(links.refs),'local paths',flush=True)
    if '--record' in sys.argv and not partial:
        target=source_bank/'media.json' if '--staged' in sys.argv else checks/'media.json'
        target.write_text(json.dumps(report,indent=2,ensure_ascii=False)+'\n',encoding='utf-8')
if __name__=='__main__':main()
