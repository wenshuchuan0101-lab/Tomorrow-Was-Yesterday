"""Check the actual reopened blend, no authoring packages and no script hooks."""
import bpy,sys,numpy as np,time,json,math
from pathlib import Path
from bpy_extras.object_utils import world_to_camera_view
from mathutils import Vector
C=bpy.context;D=bpy.data;S=C.scene
out=Path(__file__).resolve().parents[1]
args=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
report={}
rig=next(o for o in S.objects if o.type=='ARMATURE' and o.name.startswith("Miel"))
cam=next(o for o in S.objects if o.type=='CAMERA' and o.name.startswith("A   |"))
dist=next(o for o in S.objects if o.type=='CAMERA' and o.name.startswith("B   |"))
key=next(o for o in S.objects if o.name.startswith("Press"))
arm=rig
files=[p for p in bpy.utils.blend_paths(absolute=True,packed=False) if not p.startswith('//') and p]
report['files']=files
report['version']=bpy.app.version_string
report['bones']=len(arm.pose.bones)
report['groom']={o.name:len(o.data.curves) for o in S.objects if o.type=='CURVES'}
report['shapes']=[v.name for v in D.shape_keys]
report['scenes']=[s.name for s in D.scenes]
report['render_fps']=S.render.fps
report['total_strands']=sum(report['groom'].values())
report['viewport_strands']=sum(len(o.evaluated_get(C.evaluated_depsgraph_get()).data.curves) for o in S.objects if o.type=='CURVES')
report['packed_images']=[v.name for v in D.images if v.packed_file]
report['full_resolution_check']=True
for o in S.objects:
    if o.type!='CURVES':continue
    for mod in o.modifiers:
        if mod.name.startswith('Preview'):
            assert mod.show_render==False
            mod.show_viewport=False
C.view_layer.update()
assert sum(len(o.evaluated_get(C.evaluated_depsgraph_get()).data.curves) for o in S.objects if o.type=='CURVES')==report['total_strands']
print('Sources',files,'groom',sum(report['groom'].values()),'bones',len(arm.pose.bones),flush=True)
library={}
for a in D.actions:
    if len(a.name)<3 or not a.name[:2].isnumeric():continue
    bag=a.layers[0].strips[0].channelbags[0]
    ranges=[]
    root=[]
    loop_error=[]
    for fc in bag.fcurves:
        path=fc.data_path
        assert fc.is_valid,(path,fc.array_index)
        try:val=arm.path_resolve(path)
        except ValueError:raise ValueError(path)
        if '"Root"' in path:root.append(path)
        if path=='location':ranges.extend([abs(float(key.co.y)) for key in fc.keyframe_points])
        if a.use_cyclic:
            loop_error.append(abs(fc.keyframe_points[0].co.y-fc.keyframe_points[-1].co.y))
    assert not root
    library[a.name]={'duration':a['Length_seconds'],'period':a['Period_frames'],'cyclic':a.use_cyclic,'loop_gap':max(loop_error,default=0),'channels':len(bag.fcurves),'travel':max(ranges,default=0)}
    if a!=rig.animation_data.action:assert max(ranges,default=0)==0
report['actions']=library
assert len(library)==11
assert S.render.fps==30 and len(report['groom'])>=7
t0=time.time()
def vertco(data):
    v=data.vertices if hasattr(data,'vertices') else data.position_data
    ar=np.empty(len(v)*3,'f');v.foreach_get('co' if hasattr(data,'vertices') else 'vector',ar)
    return ar.reshape(-1,3)
def world(o,q):
    m=o.matrix_world
    return q@np.array(m.to_3x3()).T+np.array(m.translation)
def proj(cam,scene,pts):
    # normalized camera gate, 16:9
    focal=cam.data.lens/cam.data.sensor_width
    view=(pts-np.array(cam.matrix_world.translation))@np.array(cam.matrix_world.to_3x3())
    uv=view[:,:2]*np.array([focal,focal*16./9.])/-view[:,2,None]+.5
    return np.r_[uv.min(0),uv.max(0)]
def checkmove():
    macro=next((o for o in S.objects if o.name.startswith('D   |') and o.type=='CAMERA'),None)
    close=[];rows=[];shade=[];clips=[];styles=[];uniform=[];teeth=[];sk=[];
    keys=['ForeToe.L','ForeToe.R','HindToe.L','HindToe.R']
    pads=[]
    for name in keys:
        obs=[o for o in rig.children if o.parent_type=='BONE' and ((o.parent_bone==name and o.name.startswith('Bean')) or (o.parent_bone==name.replace('Toe','Paw') and o.name.startswith('Heart')))]
        assert len(obs)==5
        pads.append([(o,vertco(o.data)) for o in obs])
    coat=D.objects['Coat']
    tail=D.objects['Silk   ·   Tail']
    span=[]
    driver={}
    for frame in range(1,S.frame_end+1,1 if 'full' in args else 5):
        S.frame_set(frame)
        dg=C.evaluated_depsgraph_get()
        # joint values and control props from the *evaluated* armature
        rat=arm.evaluated_get(dg)
        top=key.matrix_world.translation.z if frame>=226 else 0.
        xyz=np.array([rat.matrix_world@rat.pose.bones[k].head for k in keys])
        tips=np.array([rat.matrix_world@rat.pose.bones['Tail.%02d'%i].tail for i in range(1,11)])
        z=np.array([min(world(o,q)[:,2].min() for o,q in obs) for obs in pads])-top
        rows.append([frame,*z.tolist(),*xyz.ravel().tolist()])
        shade.append([frame,rat.pose.bones['Head']['Blink.L'],D.objects['Upper lid.L'].data.shape_keys.key_blocks['Blink'].value,rat.pose.bones['Tail.10']['Drift'],rat.pose.bones['Tail.10']['Rise']])
        driver[f'{frame:03d}']=float(next(m for m in tail.modifiers if 'Drift' in m.node_group.nodes).node_group.nodes['Drift'].outputs[0].default_value)
        # Character bounds on a camera gate at production aspect ratio.
        coords=[]
        for name in ['Coat','Tail','Ear.L','Ear.R','Head','Nose','Jaw','Silk   ·   Tail','Silk   ·   Ear.L','Silk   ·   Ear.R','Silk   ·   Coat','Silk   ·   Head']:
            o=D.objects[name].evaluated_get(dg)
            q=vertco(o.data)
            if name=='Silk   ·   Tail' and macro is not None:
                close.append(proj(macro,S,world(o,q[::5])))
            coords.append(world(o,q[::87 if name.startswith('Silk') and 'Tail' not in name else 19]))
        ar=np.concatenate(coords)
        clips.append([frame,*proj(cam,S,ar)])
        styles.append([frame,*proj(dist,S,ar)])
        sk.append([frame,float(ar[:,2].min()-top)])
        for i,v in enumerate(tips):
            if not np.isfinite(v).all():raise AssertionError(frame)
        span.append([frame,*(tips[-1]-tips[0])])
        if frame%50==1:print('POSE',frame,'elapsed %.1f'%(time.time()-t0),flush=True)
    rows=np.asarray(rows)
    z=rows[:,1:5]; padcenters=rows[:,5:].reshape(-1,4,3)
    distance=np.linalg.norm(np.diff(padcenters[:,:,:2],axis=0),axis=2)
    rest=(z[1:]<.00045)&(z[:-1]<.00045)
    mins=z.min(axis=0)*1000
    print('Minimum pad height mm',mins.round(4),flush=True)
    print('Skin and fur min mm',min(q[1] for q in sk)*1000.,flush=True)
    x=distance*rest*1000
    report['padZ_min_mm']=mins.tolist()
    report['skin_min_mm']=min(q[1] for q in sk)*1000.
    report['toeSlip_max_mm']=x.max(axis=0).tolist()
    report['toeSlip_max_frame']=(rows[1:,0][np.argmax(x,axis=0)]).tolist()
    report['feet_still_samples']=int(np.count_nonzero(rest))
    report['contacts_over_1mm']=rows[1:,0][x.max(axis=1)>1.].tolist()
    shade=np.asarray(shade)
    report['blink_error']=float(np.max(abs(shade[:,1]-shade[:,2])))
    report['blinks']=shade[shade[:,2]>.92,0].tolist()
    report['tail_driver_error']=float(np.max(np.abs(shade[:,3]-np.array(list(driver.values())))))
    report['wag_range_cm']=(np.ptp(np.array(span)[:,1:],axis=0)*100.).tolist()
    q=np.array(clips)
    report['low_margin_frames']=q[q[:,2]<.061,0].tolist()
    report['high_margin_frames']=q[q[:,4]>.94,0].tolist()
    report['floor_fur_frame']=min(sk,key=lambda t:t[1])[0]
    report['minmax_frame']=[float(q[np.argmin(q[:,2]),0]),float(q[np.argmax(q[:,4]),0])]
    print('Gates',report['minmax_frame'],'glance',report['low_margin_frames'][:26],report['high_margin_frames'][:26],flush=True)
    report['extents']=[*q[:,1:3].min(axis=0).tolist(),*q[:,3:].max(axis=0).tolist()]
    h=(np.array(styles)[:,4]-np.array(styles)[:,2])*1080.
    report['follow_frame_height_px']=[float(h.min()),float(h.max())]
    if close:
        q=np.array(close)
        report['tail_closeup_gate']=[*q[:,:2].min(axis=0).tolist(),*q[:,2:].max(axis=0).tolist()]
        print('TAIL window',report['tail_closeup_gate'],flush=True)
    report['checked_frames']=len(rows)
    print('slip',report['toeSlip_max_mm'],report['toeSlip_max_frame'],'blink',report['blink_error'],report['blinks'],'plume drift',report['tail_driver_error'],flush=True)
    print('Camera margins',report['extents'],'Dog pixels',report['follow_frame_height_px'],flush=True)
    print('Roof',report['contacts_over_1mm'])
    return report
checkmove()
dest=out/'tmp'/((args[-1] if args else 'check')+'.json')
dest.write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
print('Results',dest,flush=True)
