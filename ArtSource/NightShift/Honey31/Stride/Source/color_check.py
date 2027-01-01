"""Check rendered RGB independently from the .blend / mesh deformation diagnostics.
Specifically guard against an abrupt persistent shading change on a stationary chest.
The old, failed take is only needed while checking this script, not at delivery.
"""
from pathlib import Path
import numpy as np
import sys,json,subprocess
work=Path(__file__).resolve().parents[1]/'tmp'
def read_video(path):
    cmd=['ffmpeg','-v','error','-xerror','-threads','3','-i',str(path),'-an','-filter_threads','3',
        '-vf','scale=336:189:in_color_matrix=bt709:flags=area','-f','rawvideo','-pix_fmt','rgb24','-']
    return np.frombuffer(subprocess.check_output(cmd),'u1').reshape(-1,189,336,3).astype('i2')
def read(d,first,last):
    if d.is_file():return read_video(d)[first-1:last]
    args=['ffmpeg','-v','error','-xerror','-threads','3','-start_number',str(first),'-i',str(d/'f_%04d.png'),
          '-frames:v',str(last-first+1),'-filter_threads','3',
          '-vf','scale=336:189:flags=area','-f','rawvideo','-pix_fmt','rgb24','-']
    return np.frombuffer(subprocess.check_output(args),'u1').reshape(-1,189,336,3).astype('i2')
def analyse(d,lo,hi):
    x=read(d,lo,hi)
    assert len(x)==hi-lo+1,(len(x),lo,hi)
    def band(x,y,x2,y2):
        return [slice(None),slice(round(189*y),round(189*y2)),slice(round(336*x),round(336*x2))]
    def report(roi):
        a=x[tuple(roi)]
        avg=a.mean((1,2));swing=np.diff(avg,axis=0);j=np.linalg.norm(swing,axis=1).argmax()
        strongest=np.max(np.abs(swing),axis=1)
        ix=np.argsort(strongest)[-5:][::-1]
        return dict(frame=lo+int(j)+1,from_RGB=avg[j].round(1).tolist(),to_RGB=avg[j+1].round(1).tolist(),
                    distance_RGB=round(float(np.linalg.norm(swing[j])),3),
                    high_change={str(int(i)+lo+1):round(float(strongest[i]),2) for i in ix},
                    red_min=round(float(avg[:,0].min()),2),
                    red_minus_green_min=round(float(np.min(avg[:,0]-avg[:,1])),2))
    bands={'thorax':band(.408,.405,.494,.554),'whole':band(.34,.17,.65,.72),
           'hip':band(.52,.446,.621,.56),'walls':band(.052,.038,.2,.22)}
    rr={k:report(v) for k,v in bands.items()}
    for n,t in rr.items():print(n,t['frame'],t['distance_RGB'],t['from_RGB'],t['to_RGB'],t['red_minus_green_min'])
    return dict(start=lo,end=hi,regions=rr,source=d.name)
def main():
    dest=work/'refine'
    first,last=int(sys.argv[2]),int(sys.argv[3])
    if sys.argv[1]=='first':d=work/'windowfilm'
    elif sys.argv[1]=='second':d=dest/'windowfilm'
    elif sys.argv[1]=='output':d=dest/'delivery'/'Miel-Light.mp4'
    else:d=Path(__file__).resolve().parents[2]/'Render/Stride/Miel-Light.mp4'
    total=analyse(d,first,last)
    fail=total['regions']['thorax']['distance_RGB']>28 or total['regions']['whole']['distance_RGB']>19
    print('Result','investigate' if fail else 'ok')
    total['passed_cut_test']=not bool(fail)
    assert not fail or sys.argv[1]=='first'
    if 'record' in sys.argv:
        file=dest/('color_'+sys.argv[1]+'.json')
        file.write_text(json.dumps(total,indent=2)+'\n',encoding='utf8')
if __name__=='__main__':main()
