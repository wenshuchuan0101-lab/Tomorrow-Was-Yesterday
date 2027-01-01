"""Build the review media from real Blender frames in a separate staging directory.
No interpolation or generation of missing frames. The assemblies can run separately.
"""
from pathlib import Path
import os, shutil, subprocess as sp, sys, json, hashlib
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
import cinema as tools,showcase as plates
base=here.parent/'tmp'
stage=base/'refine'
dst=stage/'delivery'
dst.mkdir(exist_ok=True,parents=True)
tools.dest=plates.dest=dst
_initial=tools.bank
def selected(k,tag):
    # The legacy and region images come from the same rig/same camera.
    # The legacy pass has no correctives and the region pass hides the body coat.
    # Neither needs to be rendered twice when the new root anchors are added.
    tools.inbox=stage if (stage/tag/f'{k:02d}').is_dir() else base
    try:
        if tag in ('cs','csrear','csback') and tools.inbox!=stage:raise FileNotFoundError(tag)
        return _initial(k,tag)
    finally:
        tools.inbox=base
tools.bank=plates.bank=selected
def shortfilm(name,raw,count,crf=13):
    folder=stage/raw
    files=sorted(folder.glob('f_????.png'))
    assert len(files)==count,(raw,len(files))
    for i,path in enumerate(files,1):
        assert path.name==f'f_{i:04d}.png' and path.stat().st_size>60000,path
        with path.open('rb') as f:
            f.seek(-8,2);assert f.read(4)==b'IEND',path
    outf=dst/(name+'.mp4')
    codec=tools.codec(crf)
    codec[codec.index('medium')]='slow'
    tools.run('-threads','4','-framerate','30','-start_number','1','-i',folder/'f_%04d.png',
              '-an','-filter_threads','3','-vf',tools.ICC,*codec,outf)
    tools.verify(outf,count)
def proofs(group):
    for k in group:
        for tag in ('cs','csrear','csmap','csprior','csback'):
            tools.clip(k,tag,tag in ('cs','csrear'))
        plates.hstack(k,[('csmap','形变分区'),('cs','完整被毛')],'Layers')
        plates.hstack(k,[('csprior','初版'),('cs','新版')],'Compare')
def photos(selection='all'):
    for stem,idx,folder in [('RunUp',32,'stills'),('FullStride',95,'stills'),('FromBehind',170,'stills'),
                            ('LookBack',246,'stills'),('TailStudy',156,'feathers')]:
        if selection!='all' and stem!=selection:continue
        source=stage/folder/f'f_{idx:04d}.png'
        file=dst/(stem+'.png')
        assert source.is_file() and source.stat().st_size>2000000,source
        shutil.copyfile(source,file)
        assert hashlib.sha256(source.read_bytes()).digest()==hashlib.sha256(file.read_bytes()).digest()
        tools.run('-threads','3','-i',file,'-vf','scale=560:315:flags=lanczos','-frames:v','1',
                  '-pix_fmt','yuv420p','-vcodec','libwebp','-quality','94','-compression_level','5',dst/(stem+'.webp'))
        print('Still',file.name,file.stat().st_size,flush=True)
if __name__=='__main__':
    names=sys.argv[1:] or ['photos','gaits','film','performance','desk']
    for batch in names:
        if batch=='photos':photos()
        elif batch=='plume':photos('TailStudy')
        elif batch=='chase':proofs([2])
        elif batch=='trot':proofs([1])
        elif batch=='gaits':proofs([1,2])
        elif batch=='back':
            for k in [1,2]:tools.atlas(k,'csback')
        elif batch=='film':shortfilm('Miel-Light','windowfilm',262)
        elif batch=='performance':shortfilm('Miel-Performance','perform',354)
        elif batch=='desk':shortfilm('Miel-Follow','deskfilm',354)
        else:raise ValueError(batch)
