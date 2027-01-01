"""Build one actor, or the complete wardrobe with Blender --background -P roster.py.
Blender coordinates +X forward, +Z up. All transforms are centimetres.
"""
from pathlib import Path
source=Path(__file__).resolve().parent
def build(actor,want):
    h={'__file__':str(source/'roster.py'),'subject':actor}
    a=source/'atelier.py'
    exec(compile(a.read_text(encoding='utf8'),str(a),'exec'),h)
    run=h['run']
    for dark in (False,True):
        h['blind']=dark;h['reset']();run('portrait');run('wardrobe')
        mesh=h['objmesh']('SK_'+actor+('Veil' if dark else ''))
        h['other' if dark else 'staff']=mesh
    run('binding');run('deliver');h['humanrig']()
    if 'mesh' in want:
        h['ship'](h['staff'].name,model=h['staff']);h['ship'](h['other'].name,model=h['other'])
    run('performance')
    clip=h['newclip']('AN_Tapping',300,h['atdesk'],True)
    print('desk',h['xend'],h['yend'],h['zend'],h['pend'],h['angend'],flush=True)
    if 'motion' in want:
        h['ship'](clip.name,clip=clip)
        run('gesture')
    if 'save' in want:
        h['rig']['Costume']=actor
        h['rig']['Inner']='SK_'+actor+'Veil'
        h['save_source'](h['dest']/(actor+'.blend'),clip,h['staff'],h['other'])
if __name__=='__main__':
    import sys
    flags=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
    who=next((a for a in flags if a in ['Yao','Man','Yu','Yan']),None)
    for person in ([who] if who else ['Yao','Man','Yu','Yan']):
        build(person,(['mesh','save'] if 'motion-only' not in flags else ['save'])+
               (['motion'] if person=='Yao' and 'mesh-only' not in flags else []))
