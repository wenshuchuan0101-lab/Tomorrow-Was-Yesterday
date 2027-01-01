"""The last conversation. Local-space curves, 30 fps on the existing staff rig.
Run with Blender -b -P coda.py. Bootstraps the atelier without re-exporting
any of the other people or the existing office performances."""
from pathlib import Path
source=Path(__file__).resolve().parent
a=source/'atelier.py'
globals()['subject']='Yao'
exec(compile(a.read_text(encoding='utf8'),str(a),'exec'),globals())
for dark in (False,True):
    blind=dark;reset();run('portrait');run('wardrobe')
    mesh=objmesh('SK_'+subject+('Veil' if blind else ''))
    if dark:other=mesh
    else:staff=mesh
run('binding');run('deliver');humanrig()
run('performance')
exec(compile((here/'gesture.py').read_text(encoding='utf8').split('for name,count,loop in ')[0],str(here/'gesture.py'),'exec'),globals())

def sample_keys():
    hands=[]
    for i in [0,70,100,121,141,163,201,230]:
        p=clean(i)
        def track(name):return [round(j,3) for j in p[name]@bind[name]]
        h={'frame':i,'head':track('head')}
        for s in (-1,1):
            h[on('wrist',s)]=track(on('hand',s))
            h[on('tip',s)]=[round(j,3) for j in p[fbone('index',2,s)]@fingerp('index',3,s)]
        hands.append(h)
    (here/'desk_fingers.json').write_text(json.dumps(hands,indent=2))
    print('CATALOG',hands,flush=True)
sample_keys()
if 'inspect' in opt:sys.exit(0)
run('words')
