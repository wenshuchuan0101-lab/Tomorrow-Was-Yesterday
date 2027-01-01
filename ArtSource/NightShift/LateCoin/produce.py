"""Build only the screen, the sun material, air ribbons and two one-shots."""
import unreal as u
from pathlib import Path
import re
pr=Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
a=pr.parent/'ArtSource/NightShift/LateCoin'
r='/Game/NightShift/LateCoin'
e=u.EditorAssetLibrary
m=u.MaterialEditingLibrary
at=u.AssetToolsHelpers.get_asset_tools()
mode=u.SystemLibrary.get_command_line()
def config(o,**d):
    for k,v in d.items():o.set_editor_property(k,v)
    return o
def save(item):
    assert item and (item.get_path_name().startswith(r+'/') or item.get_path_name().startswith('/Game/NightShift/Audio/SW_'))
    assert e.save_loaded_asset(item,False)
    u.log('Waterline | saved '+item.get_path_name())
def source(name):
    audio=name.startswith('SW_')
    folder='/Game/NightShift/Audio' if audio else r
    path=folder+'/'+name
    if e.does_asset_exist(path) and 'CoinReimport' not in mode:return u.load_asset(path)
    file=a/(name+('.wav' if audio else '.png'))
    assert file.is_file()
    t=config(u.AssetImportTask(),filename=str(file),destination_path=folder,destination_name=name,replace_existing=True,automated=True,save=False)
    if audio:config(t,factory=u.SoundFactory())
    at.import_asset_tasks([t])
    obj=u.load_asset(path)
    if audio:config(obj,looping=False)
    else:config(obj,srgb=True,never_stream=True,compression_settings=u.TextureCompressionSettings.TC_EDITOR_ICON)
    save(obj)
    return obj
def surface(name,data,transparent=False):
    path=r+'/M_'+name
    if e.does_asset_exist(path):
        mat=u.load_asset(path)
        m.delete_all_material_expressions(mat)
    else:mat=at.create_asset('M_'+name,r,u.Material,u.MaterialFactoryNew())
    config(mat,two_sided=True,shading_model=u.MaterialShadingModel.MSM_UNLIT)
    if name=='April':
        config(mat,used_with_skeletal_mesh=True)
    if transparent:config(mat,blend_mode=u.BlendMode.BLEND_TRANSLUCENT)
    def node(n,x,y,**d):
        return config(m.create_material_expression(mat,getattr(u,'MaterialExpression'+n),x,y),**d)
    param={}
    for i,(k,t) in enumerate(data):
        x,y=-1270,-1260+i*205
        if t=='s':p=node('ScalarParameter',x,y,parameter_name=k,default_value=0.)
        elif isinstance(t,tuple):
            p=node('VectorParameter',x,y,parameter_name=k,default_value=u.LinearColor(*t,1.))
        elif t=='DepthPlate':
            p=node('TextureObjectParameter',x,y,parameter_name=k,texture=u.load_asset('/Game/NightShift/Press/T_OfficeInk'))
        elif t=='Atlas':p=node('TextureObject',x,y,texture=u.load_asset(r+'/T_'+k))
        elif t=='UV1':p=node('TextureCoordinate',x,y,coordinate_index=1)
        else:p=node(t,x,y)
        param[k]=p
    c=node('Custom',-610,0)
    config(c,description='Pencil and daylight / '+name,inputs=[config(u.CustomInput(),input_name=k) for k in param],
           output_type=u.CustomMaterialOutputType.CMOT_FLOAT4 if transparent else u.CustomMaterialOutputType.CMOT_FLOAT3,code=(a/(name+'.hlsl')).read_text(encoding='utf8'))
    for k,p in param.items():assert m.connect_material_expressions(p,'',c,k),k
    out=c
    if transparent:
        out=node('ComponentMask',-230,-30,r=True,g=True,b=True,a=False)
        op=node('ComponentMask',-230,220,r=False,g=False,b=False,a=True)
        for p in (out,op):assert m.connect_material_expressions(c,'',p,'')
        assert m.connect_material_property(op,'',u.MaterialProperty.MP_OPACITY)
    assert m.connect_material_property(out,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
    m.recompile_material(mat);save(mat)
if not e.does_directory_exist(r):e.make_directory(r)
def april():
    nm='SK_AprilRin'
    folder='/Game/NightShift/Cast'
    path=folder+'/'+nm
    skinpath=a/(nm+'.fbx')
    assert skinpath.is_file(),skinpath
    existing=e.does_asset_exist(path)
    if existing and 'CoinChild' not in mode:return
    u.SystemLibrary.execute_console_command(None,'Interchange.FeatureFlags.Import.FBX 0')
    rig=u.load_asset(folder+'/SK_Yao_Skeleton')
    assert rig
    data=config(u.FbxImportUI(),automated_import_should_detect_type=False,mesh_type_to_import=u.FBXImportType.FBXIT_SKELETAL_MESH,import_as_skeletal=True,
       import_mesh=True,import_animations=False,create_physics_asset=False,import_materials=False,import_textures=False,override_full_name=True,skeleton=rig)
    config(data.skeletal_mesh_import_data,import_mesh_lods=False,normal_import_method=u.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS,preserve_smoothing_groups=False,
       use_t0_as_ref_pose=False,import_morph_targets=False,vertex_color_import_option=u.VertexColorImportOption.REPLACE,update_skeleton_reference_pose=False)
    task=config(u.AssetImportTask(),filename=str(skinpath),destination_path=folder,destination_name=nm,replace_existing=True,replace_existing_settings=True,
        automated=True,save=False,options=data,factory=u.FbxFactory())
    at.import_asset_tasks([task])
    ob=next(o for o in task.get_objects() if isinstance(o,u.SkeletalMesh))
    assert ob.get_path_name()==path+'.'+nm
    assert ob.get_editor_property('skeleton')==rig
    palette=u.load_asset('/Game/NightShift/Color/M_Gouache')
    cloth=list(ob.get_editor_property('materials'))
    for x in cloth:config(x,material_interface=palette)
    config(ob,materials=cloth)
    assert e.save_loaded_asset(ob,False)
    u.log('Waterline | child uses '+rig.get_path_name())
april()
def wage():
    nm='AN_MyCoin'
    folder='/Game/NightShift/Cast'
    path=folder+'/'+nm
    if e.does_asset_exist(path) and 'CoinChild' not in mode:return
    u.SystemLibrary.execute_console_command(None,'Interchange.FeatureFlags.Import.FBX 0')
    rig=u.load_asset(folder+'/SK_Yao_Skeleton')
    data=config(u.FbxImportUI(),automated_import_should_detect_type=False,mesh_type_to_import=u.FBXImportType.FBXIT_ANIMATION,import_as_skeletal=True,import_mesh=False,import_animations=True,create_physics_asset=False,import_materials=False,import_textures=False,override_full_name=True,skeleton=rig)
    config(data.anim_sequence_import_data,animation_length=u.FBXAnimationLengthImportType.FBXALIT_EXPORTED_TIME,use_default_sample_rate=False,custom_sample_rate=30,import_bone_tracks=True,snap_to_closest_frame_boundary=True)
    task=config(u.AssetImportTask(),filename=str(a/(nm+'.fbx')),destination_path=folder,destination_name=nm,automated=True,save=False,replace_existing=True,replace_existing_settings=True,options=data,factory=u.FbxFactory())
    at.import_asset_tasks([task])
    ob=next(o for o in task.get_objects() if isinstance(o,u.AnimSequence))
    if ob.get_name()!=nm:
        assert not e.does_asset_exist(path) and e.rename_loaded_asset(ob,path)
    assert ob.get_editor_property('skeleton')==rig
    assert e.save_loaded_asset(ob,False)
    u.log('Waterline | animation '+ob.get_path_name())
wage()
for k in ['SW_Pup','SW_Coin','T_Fetch','T_Folio','T_Vista']:source(k)
cam=[('Facing','PixelNormalWS'),('Sight','CameraVectorWS')]
vec=(.0,.0,.0)
surface('Daylight',[('Vista','Atlas'),('Pigment','VertexColor'),('PA','UV1'),('B','PixelDepth'),('Location','WorldPosition'),('Negative','DepthPlate')]+cam+
  [(k,vec) for k in ('StageSpace','Stamp','Puppy','Easel','Horizontal','Vertical','Along')]+[(k,'s') for k in ('PaintClock','Pixels','WidthCM','Lift','Fantasy')])
surface('April',[('Pigment','VertexColor'),('Location','WorldPosition'),('Negative','DepthPlate')]+cam+
  [(k,vec) for k in ('StageSpace','Gold','Easel','Horizontal','Vertical','Along')]+[(k,'s') for k in ('Pixels','WidthCM')])
surface('Folio',[('Vista','Atlas'),('Place','TextureCoordinate'),('Folio','Atlas'),('Fetch','Atlas'),('Mouse',vec)]+cam+
  [(k,'s') for k in ('Page','Hover','ActiveCursor','Ready','PupTime','ClockInk','HasRead')])
surface('Silk',[('Place','TextureCoordinate'),('Tone',(1.,1.,1.))]+[(k,'s') for k in ('TimeInk','Style','Strength','Opacity')],True)
u.log('Waterline | COMPLETE')
