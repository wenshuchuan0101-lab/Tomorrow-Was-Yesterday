"""Numerical tests on the ten independent Blender actions.
No authoring imports. Each action must work when selected in a fresh .blend.
"""
import bpy as B, sys, numpy as np, time, json
from pathlib import Path
D=B.data;S=B.context.scene;C=B.context
root=Path(__file__).resolve().parents[1]
rig=next(o for o in S.objects if o.type=='ARMATURE')
lib={int(a.name[:2]):a for a in D.actions if a.name[:2].isdigit()}
t0=time.perf_counter()
paw=['ForeToe.L','ForeToe.R','HindToe.L','HindToe.R']
paw_objs=[]
for name in paw:
    feet=[]
    for o in rig.children:
        if o.parent_type!='BONE':continue
        if (o.parent_bone==name and o.name.startswith('Bean')) or (o.parent_bone==name.replace('Toe','Paw') and o.name.startswith('Heart')):
            xyz=np.empty(len(o.data.vertices)*3,'f')
            o.data.vertices.foreach_get('co',xyz)
            feet.append((o,xyz.reshape(-1,3)))
    assert len(feet)==5
    paw_objs.append(feet)
def clearance(pads):
    return min(np.min(xyz@np.array(o.matrix_world[2][:3]))+o.matrix_world.translation.z for o,xyz in pads)
def speed(j,t):
    """centimetres of landscape moved at the author's intended playback speed"""
    if j==1:return t*76./16
    if j==2:return t*160./14
    if j==3:
        u=min(1.,max(0.,(t-6.)/36.))
        v=36.*(u**3-.5*u**4)+max(0.,t-42.)
        return (t-v)*4.75
    return 0.
results={'source':Path(D.filepath).name,'version':B.app.version_string,'units':'metres, except metrics with named units','actions':{}}
saved={}
for j in range(1,11):
    a=lib[j]
    rig.animation_data.action=a
    rig.animation_data.action_slot=a.slots[0]
    d=a['Period_frames']
    trajectory=[];end=[];blink=[];gait=[];root_t=[];steps=[];mesh_tip=[]
    for f in range(1,d+2):
        S.frame_set(f)
        dg=C.evaluated_depsgraph_get()
        ev=rig.evaluated_get(dg)
        p=ev.pose.bones
        coords=np.array([bone.matrix for bone in p])
        assert np.isfinite(coords).all()
        end.append(coords)
        root_t.append(np.max(np.abs(np.array(p['Root'].matrix_basis)-np.eye(4))))
        trajectory.append(np.array(ev.location))
        tips=next(m.node_group for m in D.objects['Silk   ·   Tail'].modifiers if m.type=='NODES' and 'Drift' in m.node_group.nodes)
        diffs=[abs(p['Head']['Blink.'+k]-D.objects['Upper lid.'+k].data.shape_keys.key_blocks['Blink'].value) for k in ('L','R')]
        diffs.extend([abs(p['Tail.10'][k]-tips.nodes[k].outputs[0].default_value) for k in ('Drift','Rise')])
        blink.append(diffs)
        tuft=D.objects['Silk   ·   Tail'].evaluated_get(dg)
        mesh_tip.append(np.array(tuft.data.position_data[-1].vector))
        gait.append(np.array([clearance(feet) for feet in paw_objs]))
        world=np.array([p[n].head for n in paw])
        world[:,0]+=speed(j,f-1)*.01
        steps.append(world)
    saved[j]=np.array(end)
    assert max(root_t)<.00001 and np.abs(trajectory).max()<.00001
    res=results['actions'][a.name]=dict(loaded_samples=d+1,in_place=True,root_error=float(max(root_t)),
        max_driver_error=float(np.max(blink)),tail_tip_sample_xyz_range_cm=(np.ptp(mesh_tip,axis=0)*100).tolist())
    assert res['max_driver_error']<1e-5
    if a.use_cyclic:
        gap=np.max(np.abs(saved[j][-1]-saved[j][0]))
        res['loop_seam_error']=float(gap)
        assert gap<2.e-5
    if j not in (7,8):
        z=np.array(gait)
        still=(z[1:]<.00045)&(z[:-1]<.00045)
        slip=np.linalg.norm(np.diff(np.array(steps)[:,:,:2],axis=0),axis=2)*1000.
        res['min_pad_z_mm']=float(1000*z.min())
        res['contact_samples']=int(still.sum())
        res['max_xy_step_in_stance_mm']=float((slip*still).max())
        res['paw_speed_compensation']=j in (1,2,3)
    print('CHECK',j,round(time.perf_counter()-t0,2),res,flush=True)
results['air_overlap_pose_error']=float(np.max(np.abs(saved[7][15:37]-saved[8])))
results['all_keys_sampled']=sum(v['loaded_samples'] for v in results['actions'].values())
print('Air overlap',results['air_overlap_pose_error'],'frames',results['all_keys_sampled'],flush=True)
assert results['air_overlap_pose_error']<1.e-5
assert len(results['actions'])==10
results['assets']=[]
for a in sorted((x for x in D.actions if x.asset_data),key=lambda x:x.name):
    image_size=tuple(a.preview.image_size) if a.preview else (0,0)
    results['assets'].append(dict(name=a.name,thumbnail=image_size))
pose_file=root/'Source'/'poses.json'
if pose_file.is_file() and any(a.name.startswith('Pose  ') for a in D.actions):
    poses=json.loads(pose_file.read_text(encoding='utf-8'))
    results['poses']={}
    for title,values in poses.items():
        action=D.actions[title]
        rig.animation_data.action=action
        rig.animation_data.action_slot=action.slots[0]
        S.frame_set(1)
        ob=rig.evaluated_get(C.evaluated_depsgraph_get())
        distance=max(float(np.max(np.abs(np.atleast_1d(ob.path_resolve(path))-np.array(coords)))) for path,coords in values.items())
        assert distance<2.e-5,distance
        results['poses'][title]=distance
    print('Saved poses',results['poses'],flush=True)
dest=root/'tmp'/'actions.json'
dest.write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf-8')
