"""Build, pose and photograph Miel inside Blender."""
import sys,os
from pathlib import Path
src=Path(__file__).resolve().parent
sys.path.insert(0,str(src))
from details import *
args=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
def arg(t,default):
    for a in args:
        if a.startswith(t+'='):return type(default)(a.split('=',1)[1])
    return default
def build():
    cycles(8,'cpu' not in args)
    ground=studio()
    nm=material('Truffle  ·  鼻镜','352227',.451,spec=.396,attr='Base',bump=(23.3,.495,.00084),coatval=.041)
    under=material('Soft base   ·   绒底','D39358',.74,attr='Base',sheen=.13,spec=.2,bump=(106,.105,.00054))
    data=forms()
    bulbs={}
    for k,(v,f) in data.items():
        obj=geom(k,v,f,nm if k=='Nose' else under,body)
        n,area=normals(v,f)
        c=paint(k,v,n)[0]
        colorattr(obj.data,'Base',c if k=='Nose' else c*.91)
        bulbs[k]=obj
    details()
    if 'diag' in args:
        C.view_layer.update()
        for ob in features.objects:
            if 'lid.L' in ob.name or 'rim.L' in ob.name:
                ev=ob.evaluated_get(C.evaluated_depsgraph_get())
                print('lid',ob.name, ob.show_only_shape_key, len(ob.data.vertices), [k.value for k in ob.data.shape_keys.key_blocks], list(ob.data.vertices[31].co),list(ob.data.shape_keys.key_blocks[0].data[31].co),list(ob.data.shape_keys.key_blocks[1].data[31].co),list(ev.data.vertices[31].co))
    if 'rig' in args:
        from action import rigging
        arm=rigging(bulbs,data,skin,attach,lids)
    else:
        # sculpt checks without motion
        from mathutils import Matrix
        X=Matrix.Translation(Vector3(JAW))@Matrix.Rotation(radians(12),4,'Y')@Matrix.Translation(-Vector3(JAW))
        bulbs['Jaw'].matrix_world=X
        for o,bone in attach.items():
            if bone=='Jaw':o.matrix_world=X
        for o in skin:
            if o.name.startswith('Tongue'):o.matrix_world=X
    if 'fur' in args:
        from groom import groom
        groom(data,bulbs,arg('density',.36),arm if 'rig' in args else None)
    if 'rig' in args:
        from layers import correctives
        correctives(arm,bulbs['Coat'],D.objects.get('Socket   ·   Coat'))
        from action import animate
        animate(arm)
    cams={
     'all':angle('Portrait   ·   静立',(0.,0.,49.5),-61,7.,334.,183.),
     'rear':angle('Back   ·   跟随',(-4.,0.,47.5),-169,7.,393.,157.),
     'front':angle('Hello   ·   正面',(32.,0.,71),-2.,4.,266.,103.),
     'face':angle('Biscuit   ·   面部',(33.8,0.,80.5),-22,1.,222.,71.),
     'profile':angle('Anatomy   ·   侧面',(-6.,0.,50),-90,3.,370.,179.),
     'tip':angle('Feather   ·   尾饰',(-47.,0.,49),-99,12.,250.,101.),
     'left':angle('Wait   ·   侧后',(-5.35,0.,50.4),120,6.,409.,173.),
     'cover':angle('East   ·   逆光',(-3.,1.,50.6),132,5.,469.,165.),
     'pond':angle('Returning   ·   回眸',(-1.75,2.,50.5),139.,6.,431.,156.),
     'near':angle('Near   ·   表演',(28.,5.,80.),124,5.,284.,79.),
     'tilt':angle('Warmth   ·   眼神',(27.,5.,75.),108,7.5,312.,83.),
     'front2':angle('Peach   ·   小跑',(-4.5,0.,49.7),167,4.,469.,155.),
     'trail':angle('Follow   ·   追随',(-1.,0.,49.7),180,3.5,440.,142.),
     'look':angle('Sunny   ·   回望',(-5.,0.,49.6),-126,7.,363.,172.),
    }
    if 'pair' in args:
        from portrait import pose_pair
        cams['pair']=pose_pair(arm)
    if 'shoot' in args:
        from director import direct
        cams.update(direct(arm))
    if 'save' in args:
        C.preferences.filepaths.save_version=0
        Sc.camera=cams[arg('cam','all')];Sc.frame_set(arg('f',1))
        B.ops.wm.save_as_mainfile(filepath=str(DIR/'tmp'/(arg('name','Honey')+'.blend')),compress=False,check_existing=False)
    if not 'skip' in args:
        for i,k in enumerate(arg('shots','all').split(',')):
            options=k.split(':');Sc.camera=cams[options[0]]
            Sc.frame_set(int(options[1]) if len(options)>1 else arg('f',1))
            Sc.render.use_persistent_data=True
            save_render(arg('n','a')+'_'+k.replace(':','_'),arg('w',1000),arg('h',750),arg('s',10))
if __name__=='__main__':build()
