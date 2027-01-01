"""Non-destructive, reopened-file test. Evaluate all native tail strands.
All units are the miniature character's scene-space metres unless marked.
"""
import bpy,json,time,sys
import numpy as np
from pathlib import Path
from mathutils.bvhtree import BVHTree
from mathutils import Vector
D=bpy.data
C=bpy.context
S=C.scene
rig=next(o for o in S.objects if o.type=='ARMATURE')
linked=bool(rig.override_library)
tuft=S.objects['Silk   ·   Tail']
m=tuft.active_material
assert not any(n.type=='EMISSION' for n in m.node_tree.nodes)
other=[o.name for o in rig.children_recursive if o.type=='CURVES' and any(n.type=='EMISSION' for n in o.active_material.node_tree.nodes)]
assert not other
for mod in tuft.modifiers:
    if mod.name.startswith('Preview'):
        mod.show_viewport=False
        assert not mod.show_render
C.view_layer.update()
graph=next(mod.node_group for mod in tuft.modifiers if mod.type=='NODES' and 'Drift' in mod.node_group.nodes)
def xyz(seq,key):
    a=np.empty(3*len(seq),'f');seq.foreach_get(key,a)
    return a.reshape(-1,3)
def attr(key):
    return xyz(tuft.data.attributes[key].data,'vector')
def points(ob):
    return xyz(ob.data.position_data,'vector').reshape(n,-1,3)
def extent(x):
    return np.linalg.norm(x,axis=-1)
n=len(tuft.data.curves)
i=np.empty(n,dtype='i')
tuft.data.attributes['socket'].data.foreach_get('value',i)
bind=attr('RestOrigin')
geo=points(tuft)
bend=attr('BendY').reshape(n,-1,3);buff=attr('BendZ').reshape(n,-1,3)
assert np.abs(bend[:,0]).max()<1e-8 and np.abs(buff[:,0]).max()<1e-8
assert np.isfinite(bind).all()
result={'curves':n,'controls_per_strand':len(geo[0]),'tail_chain':len([b for b in rig.pose.bones if b.name.startswith('Tail.')]),'emissive_hair':other}
distal=bind[:,0]<-.6;proximal=bind[:,0]>-.4
length=extent(np.diff(geo,axis=1)).sum(1)*100
for k,sel in [('all',np.full(n,True)),('tuft',distal),('base',proximal)]:
    result[k+'_arc_length_cm_p10_median_p90']=np.percentile(length[sel],[10.,50.,90.]).round(4).tolist()
errors=[];end=[];lag=[];anchor_dist=[];grav=[];t0=time.monotonic()
frames=range(S.frame_start,S.frame_end+1) if 'full' in sys.argv else [i for i in [1,4,10,17,32,71,96,118,134,171,198,212,215,221,229,250,271,288,315,338,354] if i<=S.frame_end]
result['source']=Path(D.filepath).name
for f in frames:
    S.frame_set(f)
    dg=C.evaluated_depsgraph_get()
    guide=S.objects['Socket   ·   Tail'].evaluated_get(dg)
    tail=tuft.evaluated_get(dg)
    socket=xyz(guide.data.vertices,'co')
    P=points(tail)
    assert np.isfinite(P).all()
    b=geo[:,0,:]-bind
    M=np.stack([socket[i+offset]-socket[i] for offset in range(1,4)],axis=1)
    Q=socket[i]+(b[:,:,None]*M).sum(1)
    errors.append(extent(P[:,0]-Q).max()*1000.)
    T=socket[i]+((geo[:,-1]-bind)[:,:,None]*M).sum(1)
    shift=extent(P[:,-1]-T)
    lag.append(shift.max()*100.)
    delta=bend[:,-1,:]*graph.nodes['Drift'].outputs[0].default_value+buff[:,-1,:]*graph.nodes['Rise'].outputs[0].default_value
    errors1=extent(P[:,-1,:]-T-(delta[:,:,None]*M).sum(1))
    end.append(errors1.max()*1000.)
    grav.append(np.median(P[distal,-1,:],axis=0))
    if f in (1,17,71,134,171,198,212,221,229,250,288,315,338,354):
        mesh=S.objects['Tail']
        g=BVHTree.FromObject(mesh,dg)
        m=mesh.evaluated_get(dg).matrix_world.inverted() @ tail.matrix_world
        p=(P[::11,0]@np.array(m.to_3x3()).T+np.array(m.translation))
        d=[]
        for value in p:
            closest,normal,idx,gap=g.find_nearest(value)
            d.append(1000.*(Vector(value)-closest).dot(normal))
        anchor_dist.append([f,np.min(d),np.median(d),np.max(d)])
    if f%70==0:print('FRAME',f,'elapsed',round(time.monotonic()-t0,2),flush=True)
result.update(frames=len(frames),root_attachment_error_mm_max=float(max(errors)),last_point_error_mm_max=float(max(end)),
              signed_root_depth_mm_min_med_max=anchor_dist,peak_extra_flex_cm=float(max(lag)),
              median_tuft_span_cm=(np.ptp(grav,axis=0)*100.).tolist())
assert max(errors)<.001 and max(end)<.001
print('roots and ends',max(errors),max(end),'flex',max(lag),'reach',result['median_tuft_span_cm'])
print('skin signed range',np.min(np.array(anchor_dist)[:,1:]),np.max(np.array(anchor_dist)[:,1:]))
print('base lengths',result['base_arc_length_cm_p10_median_p90'],'end lengths',result['tuft_arc_length_cm_p10_median_p90'])
dest=Path(__file__).resolve().parents[1]/'tmp'/('tail_light.json' if linked else 'tailcheck.json')
dest.write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf8')
