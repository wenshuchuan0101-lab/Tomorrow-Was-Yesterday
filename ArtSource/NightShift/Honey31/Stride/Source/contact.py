"""Review the actual posed skin and all twenty pads. Only a read of the saved file."""
import bpy as B,numpy as np, sys,json
from pathlib import Path
import time
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root.parent/'Source'/'Libs'))
from scipy.spatial import cKDTree
D=B.data; C=B.context; scene=C.scene
rig=next(o for o in scene.objects if o.type=='ARMATURE')
clip={int(a.name[:2]):a for a in D.actions if a.name[:2].isdigit()}
def get(p,k='co'):
    a=np.empty((len(p),3),'f')
    p.foreach_get(k,a.ravel())
    return a*100.
def aff(obj):
    return np.asarray(obj.matrix_world.to_3x3()).T, np.asarray(obj.matrix_world.translation)*100.
def track(num,t):
    if num==1:return 76.*t/16.
    if num==2:return 160.*t/14.
    u=min(1.,max(0.,(t-6.)/36.))
    v=36.*(u**3-.5*u**4)+max(0.,t-42.)
    return (t-v)*4.75
def attach(act):
    rig.animation_data.action=act
    rig.animation_data.action_slot=act.slots[0]
def pads():
    groups=[]
    for k in ('ForeToe.L','ForeToe.R','HindToe.L','HindToe.R'):
        q=[]
        for o in rig.children:
            if o.parent_type=='BONE' and ((o.parent_bone==k and o.name.startswith('Bean')) or (o.parent_bone==k.replace('Toe','Paw') and o.name.startswith('Heart'))):
                q.append((o,get(o.data.vertices)))
        assert len(q)==5
        groups.append(q)
    return groups
def contact(p):
    return min(np.min(pts@np.asarray(o.matrix_world[2][:3]))+o.matrix_world.translation.z*100 for o,pts in p)
def main():
    t0=time.perf_counter()
    data=D.objects['Coat'].data
    raw=get(data.vertices)
    x,y,z=raw.T
    footbands=[np.flatnonzero((z<19.)&(np.sign(x)==j)&(np.sign(y)==s)) for j in (1,-1) for s in (1,-1)]
    inbelly=np.flatnonzero((np.abs(y)<3.)&(z<40.)&(x>-18.)&(x<18.))
    closer=np.flatnonzero((np.abs(y)<6.)&(z<40.)&(x>-8.)&(x<11.))
    pads0=pads()
    report={}
    for j in (1,2,3):
        a=clip[j];attach(a)
        body=D.objects['Coat']
        keys=body.data.shape_keys.key_blocks
        carrier=D.objects['Socket   ·   Coat'].data.shape_keys.key_blocks
        stride=a['Period_frames']
        inc=4 if 'dense' in sys.argv else 1
        def at(f):
            scene.frame_set(int(f),subframe=f%1.)
            dg=C.evaluated_depsgraph_get()
            v=get(body.evaluated_get(dg).data.vertices)
            dd=rig.evaluated_get(dg).pose.bones
            gap=max([abs(k.value-carrier[k.name].value) for k in list(keys)[1:]])
            P=np.array([dd[k].head[:] for k in ('ForeToe.L','ForeToe.R','HindToe.L','HindToe.R')])*100.
            P[:,0]+=track(j,f-1.)
            zpad=[contact(o) for o in pads0]
            feet=[v[g] for g in footbands]
            dist=[]
            for left,right in ((0,2),(1,3),(0,1),(2,3)):
                l,r=feet[left][::2],feet[right][::2]
                lim=np.linalg.norm(np.maximum(0.,np.maximum(l.min(0)-r.max(0),r.min(0)-l.max(0))))
                if lim<6.:
                    lim=cKDTree(l).query(r,distance_upper_bound=12.)[0].min()
                dist.append(lim)
            jj=closer[v[closer,2].argmin()]
            low=footbands[0][0]
            return dict(f=f,contact=np.array(zpad),anchor=P,feet=np.array(dist),skin=v[:,2].min(),
                        guide=gap,mid=v[inbelly,2].min(),belly=v[jj],base=raw[jj])
        rows=[at(1+t/inc) for t in range(stride*inc+1)]
        tab={k:np.array([e[k] for e in rows]) for k in rows[0]}
        z=tab['contact'];touching=z<.019
        locked=(touching[1:]&touching[:-1])
        slipmm=np.linalg.norm(np.diff(tab['anchor'][:,:,:2],axis=0),axis=-1)*10.*locked
        foot=tab['feet']
        summary={
            'samples':len(rows),'min_pad_mm':(z.min(0)*10.).tolist(),
            'contact_step_mm':slipmm.max(0).round(5).tolist(),
            'contact_step_when':tab['f'][slipmm.argmax(0)+1].tolist(),
            'min_paw_gap_cm':foot.min(0).round(4).tolist(),
            'min_paw_gap_frame':tab['f'][foot.argmin(0)].tolist(),
            'skin_height_min_mm':float(tab['skin'].min()*10.),
            'effect_mismatch':float(tab['guide'].max()),
            'pads':np.round(z[::inc],4).tolist(),
            'contact_frame':(touching[::inc].astype(int).tolist()),
            'belly_min_cm':float(np.min(tab['mid']))
        }
        for k,v in summary.items():
            if k not in ('pads','contact_frame'):print(j,k,v,flush=True)
        if 'shape' in sys.argv and j==2:
            for i in range(stride):print(i+1,'low',np.round(rows[i*inc]['belly'],1),'base',np.round(rows[i*inc]['base'],1),'pad',np.round(z[i*inc],1))
        report[str(j)]=summary
    print('Seconds',round(time.perf_counter()-t0,1))
    (root/'tmp'/'contact.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
if __name__=='__main__':main()
