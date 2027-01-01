"""Seat the base of each fibre on its original, moving skin triangle.
The guide still controls orientation and the free length. No proximity
search at playback, no material changes, no changes to the chosen actions.
Run with a disposable background copy of Miel-Stride.blend.
"""
import sys
from pathlib import Path
import bpy as B
import numpy as np
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
from paint import normals, step, paint, unit
D=B.data;C=B.context;S=C.scene
work=here.parent/'tmp'/'refine'
opt=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
def xyz(seq,tag='co'):
    a=np.empty((len(seq),3),'f')
    seq.foreach_get(tag,a.ravel())
    return a
def binding(body,hair):
    # Reconstruct the exact follicle choice made by groom.scatter at density 1.
    filename=here.parent/'tmp'/'Coat_0.465.npz'
    if not filename.is_file():filename=here.parents[1]/'tmp'/filename.name
    pack=np.load(filename)
    v,f=pack['v'],pack['f']
    verts=xyz(body.data.vertices)
    corners=np.empty(len(body.data.loops),'i')
    body.data.loops.foreach_get('vertex_index',corners)
    assert np.array_equal(f,corners.reshape(-1,3))
    assert np.max(abs(v*.01-verts))<1e-7
    n,area=normals(v,f)
    z=v[f].mean(axis=1)[:,2]
    density=area*(21.+16.*step(26.,4.,z))
    count=int(round(np.sum(density)))
    rng=np.random.default_rng(202801)
    face=rng.choice(len(f),size=count,p=(density/density.sum()).astype('f'))
    uv=rng.random((count,2),dtype='f')
    uv=np.where((uv.sum(1)>=1)[:,None],1.-uv,uv)
    bary=np.column_stack([uv,1.-uv.sum(1)])
    p=np.einsum('ij,ijk->ik',bary,v[f[face]])
    normal=unit(np.einsum('ij,ijk->ik',bary,n[f[face]]))
    mask=rng.random(count,dtype='f')<paint('Coat',p,normal)[6]
    tri=face[mask];weights=bary[mask]
    assert len(tri)==len(hair.data.curves)
    assert np.max(np.abs(weights.sum(1)-1.))<2.e-6
    actual=xyz(hair.data.position_data,'vector').reshape(len(tri),-1,3)[:,0]
    delta=np.linalg.norm(actual-p[mask]*.01,axis=1)*1000
    print('Rest root separation in mm',np.percentile(delta,[0,50,95,99,100]),'fibres',len(tri),flush=True)
    assert np.percentile(delta,95)<1.25 and np.percentile(delta,99)<1.6
    for name,tp,val,key in (('SkinTriangle','INT',tri,'value'),('WeightsABC','FLOAT_VECTOR',weights,'vector')):
        a=hair.data.attributes.get(name) or hair.data.attributes.new(name=name,type=tp,domain='CURVE')
        a.data.foreach_set(key,np.ascontiguousarray(val,dtype='i' if tp=='INT' else 'f').ravel())
    hair.data.update_tag()
def anchor(body,hair):
    group=D.node_groups.new('Miel   /   毛根贴合   ·   Skin lock','GeometryNodeTree')
    group.interface.new_socket(name='Geometry',in_out='INPUT',socket_type='NodeSocketGeometry')
    group.interface.new_socket(name='Geometry',in_out='OUTPUT',socket_type='NodeSocketGeometry')
    def mk(kind,x,y,note=''):
        m=group.nodes.new(kind);m.location=x,y
        if note:m.label=note
        return m
    def wire(inp,v):
        if isinstance(v,(float,int)):inp.default_value=v
        else:group.links.new(v,inp)
    def vec(op,x,y,u,v,label=''):
        m=mk('ShaderNodeVectorMath',x,y,label);m.operation=op
        wire(m.inputs[0],u);wire(m.inputs[3 if op=='SCALE' else 1],v)
        return m.outputs[0]
    def attr(name,tp,x,y):
        m=mk('GeometryNodeInputNamedAttribute',x,y);m.data_type=tp
        m.inputs['Name'].default_value=name
        return m.outputs[0]
    def port(ob,key,v):wire(ob.inputs[key],v)
    raw=mk('NodeGroupInput',370,638)
    final=mk('NodeGroupOutput',1720,631)
    # Use corner indices, so weights remain tied to a particular rest triangle
    # even while two legs pass next to one another or overlap in screen space.
    link=mk('GeometryNodeObjectInfo',-1420,733,'Posed skin')
    link.transform_space='ORIGINAL';link.inputs['Object'].default_value=body
    pos=mk('GeometryNodeInputPosition',-1660,321).outputs[0]
    normal=mk('GeometryNodeInputNormal',-1660,235).outputs[0]
    inset=vec('ADD',-1180,320,pos,vec('SCALE',-1420,222,normal,-.00104),'Below the skin')
    tri=attr('SkinTriangle','INT',-1310,-97)
    weights=attr('WeightsABC','FLOAT_VECTOR',-1220,-643)
    split=mk('ShaderNodeSeparateXYZ',-810,-663)
    port(split,0,weights)
    partial=[]
    for i in range(3):
        j=mk('FunctionNodeIntegerMath',-929,218-i*222)
        j.operation='MULTIPLY_ADD';port(j,0,tri);port(j,1,3);port(j,2,i)
        q=mk('GeometryNodeSampleIndex',-665,434-307*i,'Vertex '+'ABC'[i])
        q.data_type='FLOAT_VECTOR';q.domain='CORNER';q.clamp=False
        port(q,'Geometry',link.outputs['Geometry']);port(q,'Index',j.outputs[0]);port(q,'Value',inset)
        partial.append(vec('SCALE',-415,418-i*303,q.outputs[0],split.outputs[i]))
    xy=vec('ADD',-189,419,partial[0],partial[1])
    root=vec('ADD',20,395,xy,partial[2],'Stable follicle')
    # Find the current first point in each already-combed strand.
    first=mk('GeometryNodePointsOfCurve',-215,-192)
    ind=mk('GeometryNodeInputIndex',-422,-254).outputs[0]
    port(first,'Curve Index',ind);port(first,'Sort Index',0)
    position=mk('GeometryNodeFieldAtIndex',62,-116,'Groomed root')
    position.data_type='FLOAT_VECTOR';position.domain='POINT'
    port(position,'Index',first.outputs['Point Index'])
    port(position,'Value',mk('GeometryNodeInputPosition',-211,-86).outputs[0])
    delta=vec('SUBTRACT',271,325,root,position.outputs[0],'Correction')
    curve=mk('GeometryNodeFieldOnDomain',512,293,'Once per strand')
    curve.domain='CURVE';curve.data_type='FLOAT_VECTOR'
    port(curve,'Value',delta)
    t=mk('GeometryNodeSplineParameter',483,-42)
    fade=mk('ShaderNodeMapRange',744,-31,'Leave the ends free')
    fade.interpolation_type='SMOOTHERSTEP';fade.clamp=True
    port(fade,0,t.outputs['Index']);port(fade,1,.0);port(fade,2,4.35);port(fade,3,1.);port(fade,4,0.)
    adjusted=vec('SCALE',1006,299,curve.outputs[0],fade.outputs[0])
    moved=mk('GeometryNodeSetPosition',1394,631,'Pin the base')
    port(moved,'Geometry',raw.outputs['Geometry'])
    port(moved,'Offset',adjusted)
    port(final,'Geometry',moved.outputs['Geometry'])
    mod=hair.modifiers.new('Miel   ·   毛根贴合','NODES');mod.node_group=group
    hair['Attachment']='Triangle index plus barycentric weights. The base follows the deformed Coat. Tail and ears keep separate controls.'
def main():
    body=S.objects['Coat'];hair=S.objects['Silk   ·   Coat']
    assert not body.override_library and not D.libraries and not hair.modifiers.get('Miel   ·   毛根贴合')
    binding(body,hair)
    anchor(body,hair)
    C.view_layer.update()
    S.frame_set(134)
    dg=C.evaluated_depsgraph_get()
    h=hair.evaluated_get(dg)
    pos=xyz(h.data.position_data,'vector')
    print('First pass',len(h.data.curves),pos.min(0),pos.max(0),flush=True)
    assert np.isfinite(pos).all() and np.abs(pos).max()<1.5
    work.mkdir(exist_ok=True,parents=True)
    if 'save' in opt:
        name=work/'Miel-Stride.blend'
        assert Path(D.filepath).resolve()!=name.resolve()
        C.preferences.filepaths.save_version=0
        B.ops.wm.save_as_mainfile(filepath=str(name),compress=True,relative_remap=True)
    if 'review' in opt:
        import surface_check
        surface_check.probe()
if __name__=='__main__':main()
