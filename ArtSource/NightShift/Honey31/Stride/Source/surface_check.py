"""Read-only test of the visible influence of the 12 correctives on skin and actual fibres.
Use in a fresh background process. Mutes and restores keys in memory, no blend writes.
"""
import bpy as B
from pathlib import Path
import json,sys
import numpy as np
from mathutils.bvhtree import BVHTree
C=B.context;D=B.data;S=C.scene
output=Path(__file__).resolve().parents[1]/'tmp'
def xyz(array,field='co'):
    a=np.empty(3*len(array),'f');array.foreach_get(field,a)
    return a.reshape(-1,3)
def length(a):
    return np.sqrt((a*a).sum(axis=-1))
def profile(a):
    return np.round(np.percentile(a,(50,95,99,100)),5).tolist()
def probe():
    body=S.objects['Coat'];support=S.objects['Socket   ·   Coat'];hair=S.objects['Silk   ·   Coat']
    sk=list(body.data.shape_keys.key_blocks)[1:]
    ck=list(support.data.shape_keys.key_blocks)[1:]
    assert len(sk)==len(ck)==12
    for a,b in zip(sk,ck):assert a.name==b.name and not (a.mute or b.mute)
    n=len(hair.data.curves)
    for m in hair.modifiers:
        if m.name.startswith('Preview'):
            m.show_viewport=False
            assert not m.show_render
    C.view_layer.update()
    rest=xyz(body.data.vertices)
    # The toes must always be outside the corrected zones.
    tip=rest[:,2]<.10
    assert np.any(tip)
    org=xyz(hair.data.position_data,'vector').reshape(n,-1,3)[:,0][::137]*100.
    x,y,z=org.T
    part=np.where((z>58.),'Neck',np.where(z<10.,'Paws',np.where((z<29.)& (x<0),'Rear leg',np.where(z<29.,'Foreleg',np.where(x>0,'Thorax','Hip')))))
    by={p:[] for p in np.unique(part)}
    names=[s.name for s in sk]
    amplitude={s.name:round(float(length(xyz(s.data)-rest).max()*1000),4) for s in sk}
    assert all(t>0. for t in amplitude.values())
    film=bool(body.override_library)
    fr=([12,15,21,28,32,37,45,54,71,81,89,92,95,99,108,115,118,119,121,124,129,133,137,148,156,170,188,205,219,238,246,262]
        if film else [1,4,7,9,14,18,42,57,68,75,81,97,102,110,132,134,150,178,192,200,205,209,218,221,225,226,230,234,261,280,292,312,330,354])
    rows=[]
    tri=body.data.loop_triangles
    body.data.calc_loop_triangles()
    it=np.empty((len(tri),3),'i');tri.foreach_get('vertices',it.ravel())
    def volume(v):
        a,b,c=np.transpose(v.astype('d')[it],(1,0,2))
        return float(abs((a*np.cross(b,c)).sum())/6)
    def snap(collect=False):
        C.view_layer.update()
        dg=C.evaluated_depsgraph_get()
        co=xyz(body.evaluated_get(dg).data.vertices)
        tuft=hair.evaluated_get(dg).data
        assert len(tuft.curves)==n
        points=xyz(tuft.position_data,'vector').reshape(n,-1,3)
        assert np.isfinite(points).all() and np.isfinite(co).all()
        roots=points[:,0].copy()
        gaps=[]
        if collect:
            tree=BVHTree.FromObject(body,dg)
            for p in roots[::137]:
                u,v,k,r=tree.find_nearest(p)
                gaps.append(-1000*r if (p-np.array(u))@np.array(v)<0 else 1000*r)
        return co,roots,np.array(gaps)
    print('AMPLITUDE',amplitude,flush=True)
    for f in fr:
        S.frame_set(f)
        assert max(abs(a.value-b.value) for a,b in zip(sk,ck))<1.e-5
        values=[round(float(a.value),4) for a in sk]
        a,coat,gaps=snap(True)
        for p in by:by[p].append(gaps[part==p])
        try:
            for key in sk+ck:key.mute=True
            body.data.update();support.data.update()
            b,plain,_=snap(False)
        finally:
            for key in sk+ck:key.mute=False
            body.data.update();support.data.update()
        d=length(a-b)*1000
        h=length(coat-plain)*1000
        vm=volume(a);vb=volume(b)
        rows.append(dict(frame=f,gains=values,skin_mm=profile(d),roots_mm=profile(h),
            paw_mm=float(d[tip].max()),volume_m3=round(vm,7),skeleton_volume_m3=round(vb,7),
            signed_root_gap_mm=profile(np.array(gaps)),outside_2mm=sum(1 for x in gaps if x>2.)))
        if len(rows)%8==0:print('CHECK',f,rows[-1],flush=True)
    maximum=lambda k:np.round(np.max(np.array([r[k] for r in rows]),axis=0),5).tolist()
    note=dict(source=Path(D.filepath).name,skin_vertices=len(rest),fibres=n,frames=len(fr),
        channels=names,gain_at_one_mm=amplitude,peak_gain=maximum('gains'),toe_delta_mm=maximum('paw_mm'),
        max_mm_skin=maximum('skin_mm')[-1],max_mm_strand_roots=maximum('roots_mm')[-1],
        signed_root_sample_count=len(gaps)*len(rows),samples_outside_2mm=sum(r['outside_2mm'] for r in rows),
        maximum_skin_volume_change_percent=round(max(abs(r['volume_m3']/r['skeleton_volume_m3']-1) for r in rows)*100.,4),
        values='Rows in mm are [median, 95th percentile, 99th percentile, maximum]. Changes are measured against the identical skeleton with the 12 shape keys muted; root gaps sampled separately using closest points on the posed triangulated surface.')
    by={k:np.array(v).flatten() for k,v in by.items()}
    note['region_gap_mm']={k:dict(total=len(arr),over_2mm=int((arr>2.).sum()),over_5mm=int((arr>5.).sum()),gap_stats=profile(arr)) for k,arr in by.items()}
    print('CHECK RESULT',note,flush=True)
    assert note['toe_delta_mm']<.001 and note['max_mm_strand_roots']>1.
    assert all(x>0. for x in maximum('gains'))
    (output/('sheet_light.json' if film else 'sheet_main.json')).write_text(json.dumps(dict(**note,measures=rows),indent=1,ensure_ascii=False)+'\n',encoding='utf-8')
if __name__=='__main__':probe()
