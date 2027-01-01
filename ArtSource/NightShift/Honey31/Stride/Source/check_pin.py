"""For every frame, compare every body strand with its original animated triangle.
String paths are relative to this script. This checker does not save a .blend file.
"""
from pathlib import Path
import bpy as B, numpy as np, time,json,sys
out=Path(__file__).resolve().parents[1]/'tmp'
C=B.context;D=B.data;S=C.scene
def array(prop,key,n=3,T='f'):
    a=np.empty((len(prop),n),T);prop.foreach_get(key,a.ravel());return a
def run():
    coat=S.objects['Silk   ·   Coat']
    body=S.objects['Coat']
    assert not D.libraries or all(not lib.is_missing for lib in D.libraries)
    seat=next(m for m in coat.modifiers if '毛根贴合' in m.name)
    src=next(g.inputs['Object'].default_value for g in seat.node_group.nodes if g.type=='OBJECT_INFO')
    assert src==body
    assert seat.show_render and seat.show_viewport
    for m in coat.modifiers:
        if 'Preview' in m.name:
            assert not m.show_render
            m.show_viewport=False
    count=len(coat.data.curves)
    ids=array(coat.data.attributes['SkinTriangle'].data,'value',1,'i').ravel()
    weights=array(coat.data.attributes['WeightsABC'].data,'vector')
    assert weights.min()>-2.e-6 and np.abs(weights.sum(1)-1.).max()<2.e-6
    corners=array(body.data.loops,'vertex_index',1,'i').reshape(-1,3)
    tri=corners[ids]
    assert count==len(tri)==296113
    t=time.perf_counter()
    check=[]
    for f in range(1,S.frame_end+1):
        S.frame_set(f)
        dg=C.evaluated_depsgraph_get()
        co=coat.evaluated_get(dg)
        bo=body.evaluated_get(dg)
        p=array(co.data.position_data,'vector').reshape(count,-1,3)
        assert np.isfinite(p).all()
        actual=p[:,0,:]
        if co.matrix_world!=bo.matrix_world:
            matrix=bo.matrix_world.inverted()@co.matrix_world
            actual=actual@np.array(matrix.to_3x3()).T+np.array(matrix.translation)
        v=array(bo.data.vertices,'co')
        target=np.einsum('ij,ijk->ik',weights,v[tri])
        d2=np.einsum('ij,ij->i',actual-target,actual-target)
        check.append([int(f),float(np.sqrt(d2.max())*1000.),int((d2>1.1e-3**2).sum())])
        assert check[-1][1]<1.06,check[-1]
        if f%50==0:print('FRAME',f,check[-1],'elapsed',round(time.perf_counter()-t,1),flush=True)
    tabs=dict(blend=Path(D.filepath).name,frames=len(check),fibres_per_frame=count,
              total_tests=len(check)*count,max_distance_to_surface_mm=max(r[1] for r in check),
              samples_over_1p1_mm=sum(r[2] for r in check),
              note='Distance to original triangle using barycentric weights. Hair roots are intentionally inset by ~1.04 mm. Full density. Entire integer-frame timeline.')
    print('OK',tabs,flush=True)
    (out/('root_light.json' if body.override_library else 'root_main.json')).write_text(json.dumps(tabs,indent=2)+'\n',encoding='utf-8')
if __name__=='__main__':run()
