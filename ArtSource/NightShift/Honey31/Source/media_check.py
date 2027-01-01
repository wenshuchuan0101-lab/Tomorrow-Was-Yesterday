"""Lightweight local playback check, no changes to the source movies."""
import json, struct, subprocess as sp, sys
from pathlib import Path
import numpy as np
root=Path(__file__).resolve().parents[1]
folder=root/'Render'
def webp():
    stream=(folder/'Miel.webp').read_bytes()
    assert stream[:4]==b'RIFF' and stream[8:12]==b'WEBP'
    assert int.from_bytes(stream[4:8],'little')+8==len(stream)
    at=12
    duration=[]
    while at+8<=len(stream):
        magic=stream[at:at+4];ln=int.from_bytes(stream[at+4:at+8],'little')
        payload=stream[at+8:at+8+ln]
        if magic==b'ANMF':
            duration.append(int.from_bytes(payload[12:15],'little'))
        if magic==b'VP8X':
            w=1+int.from_bytes(payload[4:7],'little')
            h=1+int.from_bytes(payload[7:10],'little')
        at+=8+ln+(ln%2)
    info={'file':'Miel.webp','width':w,'height':h,'frames':len(duration),'duration_ms':sum(duration)}
    print('WebP',info)
    assert len(duration)==354 and abs(sum(duration)-11800)<3
    return info
def detail(movie,n,loop=False):
    name=str(movie.relative_to(folder)).replace('\\','/')
    x=sp.run(['ffprobe','-v','error','-count_frames','-select_streams','v:0','-show_entries','stream=codec_name,width,height,r_frame_rate,nb_frames,nb_read_frames,duration,color_space','-of','json',str(movie)],check=True,capture_output=True)
    props=json.loads(x.stdout)['streams'][0]
    assert int(props['nb_read_frames'])==n and props['color_space']=='bt709'
    assert props['r_frame_rate']=='30/1' and abs(float(props['duration'])-n/30.)<.0001
    x=sp.run(['ffmpeg','-hide_banner','-loglevel','error','-threads','3','-i',str(movie),'-an','-vf','scale=320:180','-f','rawvideo','-pix_fmt','gray','-'],check=True,capture_output=True)
    raw=np.frombuffer(x.stdout,'uint8').reshape(n,180,320)
    vals=raw.mean(axis=(1,2))
    assert np.min(vals)>6 and np.max(vals)<251
    d=np.abs(np.diff(raw.astype(np.int16),axis=0)).mean((1,2))
    peak=int(np.argmax(d)+2)
    props['max_delta_gray_255']=round(float(d.max()),4)
    props['peak_frame']=peak
    props['mean_gray_minmax']=[round(float(vals.min()),3),round(float(vals.max()),3)]
    props['unchanged_positions']=(np.where(d==0)[0]+2).tolist()
    props['file']=name
    if loop:
        seam=round(float(np.abs(raw[-1].astype('i2')-raw[0].astype('i2')).mean()),4)
        props['wrap_delta_gray_255']=seam
    print(name,n,peak,props['max_delta_gray_255'],props.get('wrap_delta_gray_255','-'),props['unchanged_positions'],flush=True)
    return props
if __name__=='__main__':
    out=[webp()]
    for f,n in [('Miel-Performance',354),('Miel-Follow',354),('Miel-Plume',180)]:
        out.append(detail(folder/(f+'.mp4'),n))
    for id,n in enumerate([16,14,49,96,97,12,52,22,129,96],start=1):
        path=folder/('Actions/%02d.mp4'%id)
        if path.is_file():out.append(detail(path,n,id in [1,2,4,10]))
    if 'full' in sys.argv:
        assert len(out)==14
        (root/'Source/Checks/media.json').write_text(json.dumps(out,indent=2),encoding='utf8')
