"""Bake the game's own armature, materials and clips. Run with Blender in background.
   Open source files with script execution disabled. Never save over an artist's mesh.
"""
import bpy, sys, numpy as np, struct, gzip, json, time
from pathlib import Path
src, out = [Path(v) for v in sys.argv[sys.argv.index('--')+1:][:2]]
out.mkdir(parents=True,exist_ok=True)
names=[]
clips={}
source=[
 ('Cast/Yao.blend',{'Yao':.24},'Arise Breathe Look Offer Office Port Stow Tapping Walk Choose Join Kneel Brush Drop'),
 ('Cast/SixSisters.blend',{'Rin':.23},'HoldEast HoldWest ReachEast ReachWest Rungs Spring Sprint'),
 ('LateCoin/AprilRin.blend',{'AprilRin':.29},'MyCoin'),
 ('Cast/Coda.blend',{},'Manager Quiet Hear Remember Tomorrow'),
 ('Cast/Man.blend',{'Man':.17,'ManVeil':.078},''),
 ('Cast/Yu.blend',{'YuVeil':.078},''),
 ('Cast/Yan.blend',{'YanVeil':.078},''),
 ('Cast/WindowSeat.blend',{},'Aside Window'),
]
reflect=np.array([1.,-1.,1.],np.float32)
def dump(label,meta,*arrays):
    prefix=json.dumps(meta,ensure_ascii=False,separators=(',',':')).encode()
    prefix+=b' '*(-len(prefix)%4)
    data=struct.pack('<I',len(prefix))+prefix+b''.join(np.ascontiguousarray(a).tobytes() for a in arrays)
    data=gzip.compress(data,compresslevel=6,mtime=0)
    (out/(label+'.bin')).write_bytes(data)
    print('packed',label,len(data),flush=True)
def meshdata(obj,key,ratio):
    for mod in obj.modifiers:
        if mod.type=='ARMATURE': mod.show_viewport=False
    obj.hide_set(False)
    obj.hide_viewport=False
    # Simplify in rest space so every frame uses the same topology.
    dec=obj.modifiers.new('WebLOD','DECIMATE');dec.ratio=ratio;dec.use_collapse_triangulate=True
    bpy.context.view_layer.update()
    ev=obj.evaluated_get(bpy.context.evaluated_depsgraph_get())
    m=ev.to_mesh(preserve_all_data_layers=True,depsgraph=bpy.context.evaluated_depsgraph_get())
    m.calc_loop_triangles()
    n=len(m.vertices);k=len(m.loop_triangles)
    print(key,n,k,len(obj.data.vertices),flush=True)
    assert 4000<n<65536
    v=np.empty(n*3,np.float32); m.vertices.foreach_get('co',v)
    v=v.reshape(-1,3)*reflect
    norm=np.empty(n*3,np.float32);m.vertices.foreach_get('normal',norm)
    norm=(np.rint(norm.reshape(-1,3)*reflect*127)).astype('i1')
    c=np.empty(n*4,np.float32)
    if key=='OfficeArms':
        colors={'Skin':0xf1a37e,'Nails':0xffc4af,'Shirt':0xc8d9e0,'Cuff':0xf0e7d3,'Weft':0x7299ab,'Seam':0x3c565e,'Button':0xf9e0ad}
        palette=np.array([list(colors.get(mat.name,0xdf9a77).to_bytes(3,'big')) for mat in m.materials],np.uint8)
        color=np.zeros((n,3),np.uint8)
        for face in m.polygons:
            color[list(face.vertices)]=palette[face.material_index]
    else:
        m.color_attributes['Palette'].data.foreach_get('color_srgb',c)
        color=np.uint8(np.rint(c.reshape(n,4)[:,:3].clip(0,1)*255))
    groups={g.index:names.index(g.name) for g in obj.vertex_groups if g.name in names}
    ids=np.zeros((n,4),np.uint8);weights=ids.copy()
    for vert in m.vertices:
        gs=sorted([(g.weight,groups[g.group]) for g in vert.groups if g.group in groups and g.weight>.001],reverse=True)[:4] or [(1.,0)]
        s=sum(e[0] for e in gs)
        for j,(weight,idx) in enumerate(gs):
            ids[vert.index,j]=idx;weights[vert.index,j]=round(255*weight/s)
        weights[vert.index,0]=int(weights[vert.index,0])+255-int(weights[vert.index].sum())
    tri=np.empty(k*3,np.int32);m.loop_triangles.foreach_get('vertices',tri)
    tri=tri.reshape(-1,3)[:,[0,2,1]].astype('<u2')
    # Half a millimetre precision, independent of triangle count.
    dump(key,dict(n=n,k=k),np.int16(np.rint(v*128)),norm,color,ids,weights,tri)
    ev.to_mesh_clear()
    obj.modifiers.remove(dec)
    obj.hide_viewport=True
def record(action,key):
    rig.animation_data_create()
    rig.animation_data.action=action
    if len(action.slots): rig.animation_data.action_slot=action.slots[0]
    fps=bpy.context.scene.render.fps/bpy.context.scene.render.fps_base
    a,b=map(int,action.frame_range)
    step=1 if b-a<130 else 2
    fs=np.linspace(a,b,round((b-a)/step)+1)
    pose=[rig.pose.bones[name] for name in names]
    rest=[bone.bone.matrix_local.inverted() for bone in pose]
    mats=np.empty((len(fs),len(names),3,4),np.float32)
    for i,f in enumerate(fs):
        bpy.context.scene.frame_set(int(f),subframe=f-int(f))
        for j,p in enumerate(pose):
            mat=p.matrix@rest[j]
            mats[i,j]=mat[0][:],mat[1][:],mat[2][:]
    mats[:,:,1,:]*=-1
    mats[:,:,:,1]*=-1
    # Float16 for rotations, single precision for translations
    print('clip',key,a,b,fps,np.max(np.abs(mats[0]-mats[len(fs)//2])),flush=True)
    assert np.isfinite(mats).all()
    return (b-a)/fps,mats
if '--flight-only' not in sys.argv and '--intro-only' not in sys.argv:
    clips={}
    for file,action in [('LastCall','LastCall'),('Receive','Accept08'),('Seal','Seal')]:
        bpy.ops.wm.open_mainfile(filepath=str(src/('Player/'+file+'.blend')),load_ui=False,use_scripts=False)
        rig=next(o for o in bpy.data.objects if o.type=='ARMATURE')
        if not names:
            names=list(rig.data.bones.keys())
            heads=np.array([b.head_local[:] for b in rig.data.bones],np.float32)*reflect
            meshdata(bpy.data.objects['OfficeArms'],'OfficeArms',.38)
        else:
            assert set(names)==set(rig.data.bones.keys())
        clips[action]=record(bpy.data.actions['AN_'+action],action)
    keys={k:[duration,len(turns)] for k,(duration,turns) in clips.items()}
    motion=np.concatenate([c[1] for c in clips.values()])
    dump('grip',dict(names=names,clips=keys),heads,motion[:,:,:,:3].astype('<f2'),motion[:,:,:,3].astype('<f4'))
    if '--grip-only' in sys.argv:sys.exit()
    names=[];clips={}
if '--flight-only' in sys.argv or '--intro-only' in sys.argv:source=[]
for file,models,actions in source:
    bpy.ops.wm.open_mainfile(filepath=str(src/file),load_ui=False,use_scripts=False)
    rig=next(o for o in bpy.data.objects if o.type=='ARMATURE')
    if not names:
        names=list(rig.data.bones.keys())
        heads=np.array([b.head_local[:] for b in rig.data.bones],np.float32)*reflect
        print('rig',names,[heads[i] for i,name in enumerate(names) if 'hand' in name],flush=True)
    assert set(names)==set(rig.data.bones.keys())
    for key,ratio in models.items():
        meshdata(bpy.data.objects['SK_'+key],key,ratio)
    for key in actions.split():
        clips[key]=record(bpy.data.actions['AN_'+key],key)
for label,subset in [('steps','Walk Sprint Port Breathe Stow Rungs MyCoin Spring Look'.split()),
                     ('coast','HoldEast HoldWest ReachEast ReachWest Manager Quiet Arise Office Tapping'.split()),
                     ('hands','Offer Window Aside Choose Join Kneel Brush Drop Hear Remember Tomorrow'.split())]:
    if not source:continue
    keys={k:[clips[k][0],len(clips[k][1])] for k in subset}
    motion=np.concatenate([clips[k][1] for k in subset])
    dump(label,dict(names=names,clips=keys),heads,motion[:,:,:,:3].astype('<f2'),motion[:,:,:,3].astype('<f4'))


if '--flight-only' not in sys.argv:
    bpy.ops.wm.open_mainfile(filepath=str(src/'../Blender/OfficeLead/Surface/OfficeLeadSurface.blend'),load_ui=False,use_scripts=False)
    rig=next(o for o in bpy.data.objects if o.type=='ARMATURE')
    names=list(rig.data.bones.keys())
    heads=np.array([b.head_local[:] for b in rig.data.bones],np.float32)*reflect
    meshdata(bpy.data.objects['SK_RinSurface'],'RinSurface',.30)
    clips={name:record(bpy.data.actions['AN_'+name],name) for name in ('RinArrival','RinDeskSurface')}
    keys={k:[duration,len(turns)] for k,(duration,turns) in clips.items()}
    motion=np.concatenate([c[1] for c in clips.values()])
    dump('welcome',dict(names=names,clips=keys),heads,motion[:,:,:,:3].astype('<f2'),motion[:,:,:,3].astype('<f4'))
if '--intro-only' in sys.argv:sys.exit()
bpy.ops.wm.open_mainfile(filepath=str(src/'Flight/Swallows.blend'),load_ui=False,use_scripts=False)
rig=next(o for o in bpy.data.objects if o.type=='ARMATURE')
names=list(rig.data.bones.keys())
heads=np.array([b.head_local[:] for b in rig.data.bones],np.float32)*reflect
for name in ('Apricot','Lagoon'):meshdata(bpy.data.objects['SK_'+name],name,.55)
clips={name:record(bpy.data.actions[name],name) for name in ('Headwind','Horizon')}
keys={k:[duration,len(turns)] for k,(duration,turns) in clips.items()}
motion=np.concatenate([c[1] for c in clips.values()])
dump('wings',dict(names=names,clips=keys),heads,motion[:,:,:,:3].astype('<f2'),motion[:,:,:,3].astype('<f4'))
