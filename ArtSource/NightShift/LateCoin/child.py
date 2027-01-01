"""April, age eight. A separate camera-readable costume for High Shelf.
Build in Blender using the project's original deformation rig and face source."""
from pathlib import Path
destination=Path(__file__).resolve().parent
__file__=str(destination.parent/'Atelier'/'joined.py')
subject='Man'
exec(compile((Path(__file__).parent/'atelier.py').read_text(encoding='utf8'),'atelier.py','exec'),globals())
blind=False
reset()
hair_source=(here/'styling.py').read_text(encoding='utf8')
hair_source=hair_source[:hair_source.index('    # Small bunches')]+hair_source[hair_source.index('    for j in range(8):',hair_source.index('    # Small bunches')):]
portrait=(here/'portrait.py').read_text(encoding='utf8').replace("run('styling')","exec(compile(hair_source,'AprilHair','exec'),globals())")
exec(compile(portrait,'AprilPortrait','exec'),globals())
ward=(here/'wardrobe.py').read_text(encoding='utf8')
ward=ward[:ward.index("part('badge')")]+ward[ward.index("part('pants')"):]
ward=ward[:ward.index("rings([(102.64")]+ward[ward.index('# Front darts'):]
# Truncate below the rolled trouser cuff and replace the gap with a striped sock.
ward=ward.replace('for z,x,y,d,r in legdef]', 'for z,x,y,d,r in [(24.,-.31,8.76,4.69,4.46)]+[v for v in legdef if v[0]>25]]')
ward=ward.replace("run('alteration')",'')
exec(compile(ward,'overalls','exec'),globals())
part('extras')
# A pair of tied bunches, small saffron barrettes in the fringe.
for s in (-1,1):
    b=on('bob',s)
    ball((-6.9,8.72*s,154.1),(2.9,2.48,2.3),b,'ffd664','Knit')
    for j in range(5):
        a=tau*j/5
        cord([(-6.58,s*8.01,154.),(-8.+cos(a)*.98,s*(10.7+sin(a)*1.36),154.),(-10.17+1.39*cos(a),s*(11.48+1.24*sin(a)),151.14),(-11.31+cos(a),s*(11.86+1.32*sin(a)),148.-j*.24),(-12.63+cos(a)*.42,s*(12.24+.97*sin(a)),147.67-j*.22)],lambda u:curve([(0.,.86,.92),(.25,1.96,1.5),(.5,1.86,1.65),(.75,.94,.91),(1.,.06,.08)],u),b,'7c4027' if j%2 else '8b4931','Tresses',10,sub=4)
    ball((-6.76,9.72*s,154.12),(1.92,1.44,1.98),b,'f65d31','Knit')
# Adjust the volumes about joint axes. Never move any bone or contact marker.
for i,(x,y,z) in enumerate(P):
    pos=V((x,y,z));c=V(C[i]);s=1 if y>0 else -1
    if i<parts['vest'] or i>=parts['extras']:
        if i>=parts['bob'] and i<parts['vest'] or i>=parts['extras']:
            if c.x<.92:c=tonu('211522','6d3524',min(1,max(0,sum(c)*.74-.27)))
        elif i<parts['lips']:
            c=tonu(c,'fa8764',.34*bell(abs(y),5.,2.9)*bell(z,150.9,2.11)*smooth(x,1.,6.))
        # Wide lower cheeks, a shorter chin and a shared radial deformation of
        # the face, iris and eyelid contours to keep blinks closed.
        if i<parts['bob']:
            eye=bell(abs(y),3.96,3.08)*bell(z,153.38,2.04)*smooth(x,4.8,8.)
            z+=(z-153.38)*.32*eye-.32*eye
            y+=(y-3.96*s)*.155*eye
            z+=.52*bell(z,143.,2.5)
        fx=1.97-.26*smooth(z,148.,143.)
        fy=1.996+.17*bell(z,148.54,3.91)-.25*smooth(z,147.,142.)
        pos=V(((x+.6)*fx-.6,y*fy,143.31+(z-143.31)*1.84+1.31))
        if i<parts['bob'] and pos.x>4:
            pos.x-=.75*bell(y,0,2.4)*bell(z,149,2.15)
    elif i<parts['neck']:
        # The bib is cut lower at the sides and fits over a warm linen blouse.
        pos.x=x*(1.27-.14*bell(z,121,5.51)+.34*bell(z,111.,7.6))
        pos.y=y*(1.34-.20*smooth(z,118.,135.))
        bib=1.-smooth(z,121.,121.62)
        c=tonu(shade('fff1d2',.976+.034*cos(2*y)),tonu('183f68','478aac',.16+sum(c)*.39-.13*bell(z,106,3)),bib)
    elif i<parts['oxford']:
        pos.x*=1.46;pos.y*=1.44
    elif i<parts['pants']:
        pos.x*=1.19;pos.y*=1.34
    elif i<parts['sleeves']:
        a=8.53+.19*bell(z,30.,20.)-1.07*smooth(z,64.,88.)
        pos.x=x*(1.32+.19*bell(z,32.,19.))
        pos.y=y+limit(abs(y)/5.)*s*(abs(y)-a)*(.46-.19*smooth(z,47.,99.))
        pos.y=mix(pos.y,y*1.172,smooth(z,78.,95.))
        if z>17.:
            c=tonu('183459','477fa5',.19+.53*sum(c)+.137*cos(z*.12))
        elif z>10.:
            c=tonu('ffc052','fc7645',.4)
        else:
            c=tonu('442832','ab532e',sum(c)*.73)
            if z<2.2:c=tonu('855744','ffdfb5',.8*smooth(z,.67,1.95))
    else:
        start=shoulder(s);middle=elbow(s);end=wrist(s)
        v=start.lerp(middle,lin(z,start.z,middle.z)) if z>middle.z else middle.lerp(end,lin(z,middle.z,end.z))
        a=1.32+.115*bell(z,108,14.)
        if z<end.z:
            # Keep fingertip contact with the rung.
            a=1.21-.15*smooth(z,end.z,end.z-11.)
        pos=v+(pos-v)*V((a,a,1.))
        if z>99. and abs(y)<28:
            c=tonu('d7a378','fff5cf',sum(c)*.368)
    P[i]=tuple(pos);C[i]=tuple(limit(k) for k in c)
for s in (-1,1):
    y=8.68*s
    calf=on('shin',s)
    rings([(7.,-.48,y,4.88,4.12),(18.,-.31,y,4.94,4.28),(29.,.03,y,5.51,4.61)],28,calf,lambda p,a:tonu('ffdc9c','fff7db',smooth(p.z,10.,21.)) if abs(p.z-17.)>1.1 else col('ff6037'))
    rings([(23.,-.44,y,7.04,6.18),(23.4,-.44,y,7.87,6.82),(26.,-.44,y,8.14,7.02),(29.34,-.44,y,8.22,7.49),(29.77,-.44,y,7.4,6.59)],36,calf,lambda p,a:tonu('376085','86b8cb',.49+.28*cos(a*2.)+.11*sin(a*4.)+.12*bell(p.z,28.5,.5)),ex=.86)
    # Brass fasteners and cross-back straps around the shoulders.
    path=[(10.76,6.9*s,116.78),(11.16,7.31*s,121.18),(8.93,8.72*s,127.23),(4.26,9.48*s,134.1),(-1.72,9.19*s,135.92),(-6.36,8.92*s,132.17),(-9.36,7.51*s,126.),(-11.12,1.94*s,119.45),(-12.26,-4.88*s,110.61)]
    cord(path,1.68,lambda p,u,a:torso(p),'2c5074','Knit',12,sub=4)
    cord([(x+(.92 if x>0 else -.92),y+.81*s,z) for x,y,z in path],.18,lambda p,u,a:torso(p),'ffc477','Cotton',7,sub=3)
    ball((12.48,7.39*s,119.62),(.75,1.38,1.41),'spine.02','ffd474','Brass',16,8)
    ball((-12.46,s*7.42,104.1),(1.91,5.,5.5),'pelvis','27496e','Knit',16,11,expn=.48)
    cord([(-14.63,s*3.26,104.31),(-14.78,s*6.82,102.5),(-14.68,s*11.04,104.26)],.29,'pelvis','eabc6f','Cotton')
rings([(100.,-.49,0,11.41,14.52),(103.,-.48,0,12.14,14.42),(107.,-.16,0,12.24,13.91),(109.,.24,0,12.4,13.83)],44,'pelvis',lambda p,a:tonu('24456c','386388',.67+.2*cos(2*a)),'Knit',ex=.95)
# A triangular neckerchief. The two trailing ribbons are simulated in the level.
def cravat(p,a):return V((p.x,p.y,p.z-4.*max(0.,cos(a))**5+.64*cos(3*a)))
rings([(132.4,0.,0.,9.32,9.22),(133.22,.35,0.,10.27,10.53),(136.,.18,0.,10.27,10.18),(139.,0.,0.,8.44,8.31),(140.42,0.,0.,6.31,6.71)],56,stemwt,lambda p,a:tonu('c62c24','ff603c',.62+.24*cos(a*3.)-.25*cos(p.z)),'Cotton',mod=cravat)
ball((-9.72,1.64,134.73),(4.14,5.44,4.15),'chest','f34528','Knit',19,14)
# A paper bird motif on the front denim pocket.
block((12.45,0.,113.),(1.27,5.86,4.69),'spine.02','2f6487','Knit',expn=.49)
for s in (-1,1):
    panel([(13.96,0.,111.),(13.94,5.*s,115.),(13.93,1.44*s,114.39)],'spine.02','ffce52' if s==1 else 'ffefaf','Cotton',.22)
staff=objmesh('SK_AprilRin')
other=None
run('binding')
humanrig()
run('deliver')
active(None)
bpy.ops.object.select_all(action='DESELECT')
rig.select_set(True);staff.select_set(True);bpy.context.view_layer.objects.active=rig
fb=destination/'SK_AprilRin.fbx'
ok=bpy.ops.export_scene.fbx(filepath=str(fb),use_selection=True,object_types={'MESH','ARMATURE'},
    apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,
    use_armature_deform_only=False,bake_anim=False,path_mode='AUTO',use_mesh_modifiers=True,
    mesh_smooth_type='FACE',colors_type='LINEAR',prioritize_active_color=True,use_tspace=False,check_existing=False)
assert ok=={'FINISHED'},ok
run('performance')
gesture=(here/'gesture.py').read_text(encoding='utf8').split('for name,count,loop in')[0]
# The child squats with her gaze a beat ahead of her hands. The coin is
# inserted between the metacarpals on f31 and lifted with the same pair.
gesture=gesture.replace('12*grabbed+64*benddown','12*grabbed+29*benddown-14*smooth(t,64,85)')
gesture=gesture.replace('61*benddown','45*benddown').replace('29,35,62','29,37,65')
gesture=gesture.replace('49,126,188,243','21,59,110,243')
gesture=gesture.replace("bottom=V((32.,(10.36-3.4*grabbed)*s,12.6))","bottom=V((36.6,(14.42-4.7*grabbed)*s,19.43))")
gesture=gesture.replace("hold=V((28.9,6.94*s,107.1+lift+.31*swing))","hold=V((29.7-6.8*smooth(t,61,82),(10.3-.4*smooth(t,72,84))*s,107.+lift+13.*env(t,54,72,78,91)))")
gesture=gesture.replace('3.5+37*benddown+4*placed','-14.+36*benddown+4*placed-7.*env(t,54,72,78,91)')
gesture=gesture.replace('-.59*grabbed-.3*broom','-.45*grabbed+.52*smooth(t,74,92)-.3*broom').replace('.61*grabbed','.65*smooth(t,53,75)')
exec(compile(gesture,'wageReceipt','exec'),globals())
clip=newclip('AN_MyCoin',94,lambda f:act(f,'Kneel'))
active(clip)
bpy.ops.object.select_all(action='DESELECT');rig.select_set(True)
fb=destination/'AN_MyCoin.fbx'
ok=bpy.ops.export_scene.fbx(filepath=str(fb),use_selection=True,object_types={'ARMATURE'},
    apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,
    use_armature_deform_only=False,bake_anim=True,bake_anim_use_all_bones=True,bake_anim_use_nla_strips=False,bake_anim_use_all_actions=False,
    bake_anim_step=1,bake_anim_simplify_factor=0,path_mode='AUTO',use_mesh_modifiers=True,
    mesh_smooth_type='FACE',colors_type='LINEAR',prioritize_active_color=True,use_tspace=False,check_existing=False)
assert ok=={'FINISHED'}
save_source(destination/'AprilRin.blend',clip,staff,focus=(4,0,96),span=225)
print('April | finished',fb.stat().st_size,flush=True)
