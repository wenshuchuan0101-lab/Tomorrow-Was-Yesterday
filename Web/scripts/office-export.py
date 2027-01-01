"""Read the saved office level without opening a window or saving any packages.
Run through the Unreal PythonScript commandlet, with INTERN_EXPORT set to a temporary file.
"""
import json,os,unreal as u
where=os.environ['INTERN_EXPORT']
level=u.get_editor_subsystem(u.LevelEditorSubsystem)
if not level.load_level('/Game/OfficePrototype/LV_OfficeDualPlay'):raise RuntimeError("Level failed")
def vec(v):return [round(v.x,3),round(v.y,3),round(v.z,3)]
def key(o):return o.get_name() if o else ''
def try_prop(o,s):
    try:return o.get_editor_property(s)
    except Exception:return None
def transform(c):
    p=c.get_world_location()
    r=c.get_world_rotation()
    return [*vec(p),round(r.pitch,4),round(r.yaw,4),round(r.roll,4),*vec(c.get_world_scale())]
def pigment(m):
    entries={}
    for pair in try_prop(m,'vector_parameter_values') or []:
        val=pair.parameter_value
        entries[str(pair.parameter_info.name)]=[round(v,4) for v in [val.r,val.g,val.b,val.a]]
    return entries
def snapshot_geometry(mesh,key):
    import struct,gzip
    if not key.startswith(('SM_Life','SM_Reference','SM_Pocket','SM_Office','computer_','potted_','monstera_','brown_sofa_')):return
    output=os.path.join(os.path.dirname(where),key+'.geo')
    chunks=[]
    try:
        for i in range(mesh.get_num_sections(0)):
            vertices,triangles,normals,uvs,tangents=u.ProceduralMeshLibrary.get_section_from_static_mesh(mesh,0,i)
            if len(triangles)<3:continue
            points=bytearray()
            for v,n in zip(vertices,normals):
                points.extend(struct.pack('<3f3b',v.x,v.y,v.z,round(n.x*127),round(n.y*127),round(n.z*127)))
            assert len(points)==15*len(vertices)
            chunk=struct.pack('<3I',i,len(vertices),len(triangles))+points+struct.pack('<%dI'%len(triangles),*triangles)
            chunks.append(chunk)
        if chunks:
            with open(output,'wb') as stream:stream.write(gzip.compress(b''.join(chunks),mtime=0))
            u.log('Intern mesh '+key+' '+str(len(chunks))+' '+str(sum(map(len,chunks))))
    except Exception as e:u.log('Intern omit '+key+' '+str(e))
actors=u.get_editor_subsystem(u.EditorActorSubsystem).get_all_level_actors()
scene={'actors':[],'dyes':{},'meshes':{}}
for actor in actors:
    bounds,span=actor.get_actor_bounds(False)
    row=dict(key=actor.get_actor_label(),kind=key(actor.get_class()),tags=[str(t) for t in actor.tags],at=vec(actor.get_actor_location()),parts=[])
    for comp in actor.get_components_by_class(u.StaticMeshComponent):
        mesh=try_prop(comp,'static_mesh')
        if not mesh:continue
        stock=key(mesh)
        if stock not in scene['meshes']:
            box=mesh.get_bounds()
            scene['meshes'][stock]=[vec(box.origin),vec(box.box_extent)]
            snapshot_geometry(mesh,stock)
        mats=[]
        for mat in comp.get_materials():
            name=key(mat)
            mats.append(name)
            if name not in scene['dyes']:scene['dyes'][name]=pigment(mat)
        visible=bool(try_prop(comp,'visible'))
        hidden=bool(try_prop(comp,'hidden_in_game'))
        if isinstance(comp,u.InstancedStaticMeshComponent):
            for j in range(comp.get_instance_count()):
                t=comp.get_instance_transform(j,world_space=True)
                p=t.translation
                if abs(p.x)>1000 or abs(p.y)>900:continue
                r=t.rotation.rotator()
                row['parts'].append([stock,[*vec(p),round(r.pitch,4),round(r.yaw,4),round(r.roll,4),*vec(t.scale3d)],mats,visible,hidden,'ISM'])
        else:
            row['parts'].append([stock,transform(comp),mats,visible,hidden,key(comp)])
    if row['parts'] or row['tags']:scene['actors'].append(row)
with open(where,'w',encoding='utf8') as fp:json.dump(scene,fp,ensure_ascii=False,separators=(',',':'))
u.log('Intern web read {} actors'.format(len(scene['actors'])))
