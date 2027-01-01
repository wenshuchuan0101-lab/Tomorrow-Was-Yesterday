dest.mkdir(exist_ok=True,parents=True)
def ship(n,model=None,clip=None,directory=dest):
    active(clip)
    bpy.ops.object.select_all(action='DESELECT')
    rig.select_set(True)
    if model:
        model.hide_set(False);model.select_set(True)
    bpy.context.view_layer.objects.active=rig
    path=directory/(n+'.fbx')
    assert directory.resolve() in {(here.parent/d).resolve() for d in ('Cast','Flight','Registry')}
    q=bpy.ops.export_scene.fbx(filepath=str(path),use_selection=True,object_types={'MESH','ARMATURE'} if model else {'ARMATURE'},
        apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,
        use_armature_deform_only=False,bake_anim=clip is not None,bake_anim_use_all_bones=True,bake_anim_use_nla_strips=False,
        bake_anim_use_all_actions=False,bake_anim_step=1,bake_anim_simplify_factor=0,path_mode='AUTO',use_mesh_modifiers=True,
        mesh_smooth_type='FACE',colors_type='LINEAR',prioritize_active_color=True,use_tspace=False,check_existing=False)
    assert q=={'FINISHED'},q
    print('Wrote',n,path.stat().st_size,flush=True)
def save_source(path,preview_clip,primary,secondary=None,focus=(12,0,80),span=194):
    active(preview_clip)
    rig.show_in_front=False
    if secondary:
        secondary.hide_set(True)
        secondary.hide_render=True
        primary.hide_render=False;primary.hide_set(False)
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type=='VIEW_3D':
                view=area.spaces.active
                view.overlay.show_overlays=False
                view.region_3d.view_location=V(focus)
                view.region_3d.view_distance=span
                view.region_3d.view_rotation=V((-1.,-.44,-.21)).to_track_quat('-Z','Y')
                view.shading.color_type='VERTEX'
                view.shading.show_cavity=True
                view.clip_start=.02
    bpy.ops.object.select_all(action='DESELECT');rig.select_set(True);bpy.context.view_layer.objects.active=rig
    bpy.context.preferences.filepaths.save_version=0
    bpy.ops.wm.save_as_mainfile(filepath=str(path),compress=True)
