"""Compare two complete Cycles passes of the same camera at identical times.

This is a consistency check, not an instruction to recolor either pass. A segmentation
grid retains local changes which would disappear in frame averages. On the window
take an older persistent-data pass had a known shading discontinuity from F220.
"""
import sys,subprocess as sp,json
from pathlib import Path
import numpy as np
here=Path(__file__).resolve().parents[1]
work=here/'tmp'
stage=work/'refine'
def stream(path,start,end,w=320,h=180):
    n=end-start+1
    args=['ffmpeg','-v','error','-xerror','-threads','2','-start_number',str(start),
          '-i',str(path/'f_%04d.png'),'-frames:v',str(n),'-an','-filter_threads','2',
          '-vf',f'scale={w}:{h}:flags=area','-f','rawvideo','-pix_fmt','rgb24','-']
    p=sp.Popen(args,stdout=sp.PIPE)
    try:
        for k in range(n):
            buf=p.stdout.read(w*h*3)
            assert len(buf)==w*h*3,(path,start+k)
            yield np.frombuffer(buf,'u1').reshape(h,w,3).astype('i2')
    finally:
        p.stdout.close()
        assert p.wait()==0
def stats(a,i):
    n=a[:,i].argmax()
    return dict(peak_frame=int(a[n,0]),peak=round(float(a[n,i]),4),
            p50=round(float(np.median(a[:,i])),4),p95=round(float(np.percentile(a[:,i],95)),4))
def inspect(name,end,write):
    path=stage/name
    old=work/name
    assert name in ('windowfilm','deskfilm','perform')
    records=[]
    new_it=stream(path,1,end);old_it=stream(old,1,end)
    for f in range(1,end+1):
        new=next(new_it);prior=next(old_it)
        delta=new-prior
        grid=delta.reshape(9,20,16,20,3).mean(axis=(1,3))
        score=np.linalg.norm(grid,axis=-1)
        j,i=np.unravel_index(score.argmax(),score.shape)
        records.append([f,np.abs(delta).mean(),score.max(),score.mean(),
                   score[2:7,5:11].mean(),j,i])
    for it in (new_it,old_it):
        assert next(it,None) is None
    a=np.array(records)
    def row(group):
        return {key:stats(group,i) for i,key in enumerate(
               ('mean_error','strongest_patch','mean_patch','middle'),1)}
    keys={'name':name,'count':end,'resolution':(320,180),'patch_size':(20,20),'overall':row(a)}
    if name=='windowfilm' and end>219:
        keys['before_F220']=row(a[:219])
        keys['F220_on']=row(a[219:])
    jumps=np.abs(np.diff(a[:,4]))
    keys['peak_change_of_error']=dict(frame=int(jumps.argmax()+2),value=round(float(jumps.max()),4))
    print(name,end,keys['overall'],keys['peak_change_of_error'])
    if 'before_F220' in keys:print('SPLIT',keys['before_F220']['strongest_patch'],keys['F220_on']['middle'])
    if write:
        keys['first_frame']=1
        keys['description']='Latest render versus former render. Numbers are averages over 320x180 thumbnails. A difference between passes is not by itself an artifact in the latest render.'
        keys['per_frame_mean_error']=a[:,1].round(4).tolist()
        keys['per_frame_peak_patch']=a[:,2].round(4).tolist()
        (stage/('repeat_'+name+'.json')).write_text(json.dumps(keys,indent=2)+'\n',encoding='utf-8')
if __name__=='__main__':
    target=sys.argv[1]
    inspect(target,int(sys.argv[2]),'record' in sys.argv)
