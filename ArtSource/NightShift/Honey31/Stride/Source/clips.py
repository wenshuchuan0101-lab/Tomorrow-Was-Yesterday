"""Export native Blender action previews from the latest re-opened .blend.

One exposure per sample, presented at the authored rate. There is no frame
synthesis or time stretch. Each poster key refers to a Blender frame.
"""
from pathlib import Path
import sys,json,subprocess as sp,re,hashlib
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
from cinema import codec,ICC,run,verify
from deliver import stage,dst
clips=json.loads((here/'shots.json').read_text('utf8'))
def table():
    stats=json.loads((here/'Checks'/'actions.json').read_text(encoding='utf8'))
    actions={int(k[:2]):v for k,v in stats['actions'].items()}
    assert len(clips)==12
    for id,button,title,desc,cues,sub,n,cover,src,stem,loop in clips:
        if id.startswith('t') and id!='tail':
            a=actions[int(id[1:])]
            assert sub*(a['loaded_samples']-1)+(not loop)==n
            assert loop==('loop_seam_error' in a)
        assert 1<=cover<=1+(n-1)/sub
        assert all(1<=k<=1+(n-1)/sub for k,_ in cues)
        assert sorted(cues)==cues
def encode(x):
    id,button,title,desc,cues,sub,n,cover,src,stem,loop=x
    folder=stage/src
    frames=folder/'f_%04d.png'
    files=sorted(folder.glob('f_*.png'))
    assert len(files)==n,(id,len(files),n)
    for i,p in enumerate(files,1):
        assert p.name==f'f_{i:04d}.png' and p.stat().st_size>50000,p
        with p.open('rb') as h:
            h.seek(-8,2);assert h.read(4)==b'IEND',p
    rate=sub*30
    out=dst/(stem+'.mp4')
    mode=codec(13)
    mode[mode.index('medium')]='slow'
    if id!='perform':
        run('-threads','4','-framerate',rate,'-start_number','1','-i',frames,'-an',
             '-filter_threads','3','-vf',ICC,*mode,out)
    verify(out,n)
    poster=dst/(stem+'.webp')
    fp=(cover-1)*sub+1
    run('-threads','3','-i',files[fp-1],'-vf','scale=368:207:flags=lanczos',
        '-frames:v','1','-vcodec','libwebp','-quality','94','-compression_level','5',poster)
    assert poster.stat().st_size>950
    # Compare the entire playback to every original prior to cleanup.
    a=sp.run(['ffmpeg','-hide_banner','-v','info','-threads','3','-i',str(out),
        '-threads','3','-framerate',str(rate),'-start_number','1','-i',str(frames),
        '-filter_complex_threads','3','-filter_complex',
        f'[0:v]settb=1/{rate}[v];[1:v]settb=1/{rate},{ICC}[p];[v][p]ssim',
        '-frames:v',str(n),'-an','-f','null','-'],capture_output=True,text=True,encoding='utf8',errors='replace')
    if a.returncode:raise RuntimeError(a.stderr[-960:])
    match=re.search(r'All:([.0-9]+)',a.stderr)
    assert match is not None,a.stderr[-960:]
    q=float(match[1])
    assert q>.98,(id,q)
    result=dict(file=out.name,sha256=hashlib.sha256(out.read_bytes()).hexdigest(),frames=n,
        frames_per_second=rate,originals=src,ssim=q,poster=poster.name,poster_pose=cover)
    print(stem,n,rate,q,poster.name,flush=True)
    (stage/(id+'_clip.json')).write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
def report():
    res=[]
    for row in clips:
        key=row[0]
        info=json.loads((stage/(key+'_clip.json')).read_text('utf8'))
        assert info['sha256']==hashlib.sha256((dst/info['file']).read_bytes()).hexdigest()
        res.append(info)
    (stage/'action_video.json').write_text(json.dumps(res,indent=2)+'\n',encoding='utf8')
    print('ALL ACTIONS',len(res),sum(k["frames"] for k in res),'min SSIM',min(k['ssim'] for k in res))
if __name__=='__main__':
    table()
    params=sys.argv[1:] or ['all','report']
    for x in clips:
        if x[0] in params or 'all' in params or ('bank' in params and x[0].startswith('t0')) or ('bank' in params and x[0]=='t10'):
            encode(x)
    if 'report' in params:report()
