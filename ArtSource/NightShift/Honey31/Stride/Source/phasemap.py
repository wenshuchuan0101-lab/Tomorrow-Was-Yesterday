"""Extract marker positions and contacts from the reopened Blender scene.
The Web page uses these positions and times. It does not evaluate or warp a rig.
"""
import numpy as np,bpy as B,json
from pathlib import Path
D=B.data; C=B.context; S=C.scene
def values(v,what):
    a=np.empty((len(v),3),'f');v.foreach_get(what,a.ravel());return a
def write(cam,rig,key,sub,frames):
    import contact
    pads=contact.pads()
    obj=D.objects['Coat']
    base=values(obj.data.vertices,'co')
    points=[]
    x,y,z=base.T*100
    legs=[(q+'.'+s) for s in ('L','R') for q in ('Fore','Hind')]
    chains=[[pre+part+si for part in (('Scapula','Upper','Arm','Paw','Toe') if pre=='Fore' else ('Upper','Shin','Hock','Paw','Toe'))] for pre,si in [(name[:-2],name[-2:]) for name in legs]]
    chains+=[['Pelvis','Spine','Chest','Neck'],['Tail.%02d'%i for i in range(1,11)]]
    for si in ('.L','.R'):chains.append(['Ear'+str(k)+si for k in (1,2,3)])
    # The follow lens is at -159 degrees. It sees the right flank,
    # whereas the side lens at +92 degrees sees the left.
    near='near' in __import__('sys').argv and 'readback' in __import__('sys').argv
    for prop in ('Glide.L','Absorb.L','Round','Drive.L','Fold.L','Hock.L'):
        if near:prop=prop.replace('.L','.R')
        data=obj.data.shape_keys.key_blocks[prop].data
        w=np.linalg.norm(values(data,'co')-base,axis=1)
        if prop=='Round':w*=np.clip((z-38.)/12,0.,1.)*np.clip(((y if not near else -y)-4.)/5.,0.,1.)
        if prop.startswith('Absorb.'):w*=np.clip((48.-z)/12,0.,1.)*np.clip(((y if not near else -y)-4.)/8.,0.,1.)
        if near and prop.endswith('.R'):w*=np.clip((-y-4.)/11.,0.,1.)
        points.append(w.argmax())
    rows=[]
    for num in range(frames*sub):
        t=1.+num/sub
        S.frame_set(int(t),subframe=t%1)
        dg=C.evaluated_depsgraph_get()
        body=obj.evaluated_get(dg)
        pos=values(body.data.vertices,'co')[points]
        M=cam.matrix_world.inverted()@body.matrix_world
        world=pos@np.array(M.to_3x3()).T+np.array(M.translation)
        uv=.5+world[:,:2]/(-world[:,2:])*np.array([1.,-16/9])*cam.data.lens/cam.data.sensor_width
        grip=np.array([contact.contact(pad)*10. for pad in pads])
        v={k.name:float(k.value) for k in obj.data.shape_keys.key_blocks}
        ev=rig.evaluated_get(dg)
        G=cam.matrix_world.inverted()@ev.matrix_world
        def projection(vc):
            p=G@vc
            w=.5+np.array((p.x,p.y))/(-p.z)*np.array((1.,-16./9))*cam.data.lens/cam.data.sensor_width
            return (w*np.array((1152.,648.))).round().astype(int).tolist()
        arr=ev.pose.bones
        skeleton=[[projection(arr[n].head) for n in c]+[projection(arr[c[-1]].tail)] for c in chains]
        keys=[[round(1000*v[k+si]) for si in ('.L','.R')] if k!='Round' else [round(1000*v['Round']),round(1000*v['Long'])] for k in ('Glide','Absorb','Round','Drive','Fold','Hock')]
        curve=[]
        for prop in ('Glide','Absorb','Round','Drive','Fold','Hock'):
            if prop=='Round':curve.append(max(v['Round'],v['Long']));continue
            curve.append(max(v[prop+'.L'],v[prop+'.R']))
        rows.append(dict(pose=t,bones=skeleton,keys=keys,uv=np.round(uv,5).tolist(),contact=(grip<.19).astype(int).tolist(),pads=grip.round(2).tolist(),lift=[round(x,3) for x in curve]))
    tag='rearview' if near else ('rear' if 'readback' in __import__('sys').argv else 'phases')
    fn=Path(__file__).resolve().parents[1]/'Source'/'Checks'/f'{tag}{key}.json'
    fn.write_text(json.dumps(rows,ensure_ascii=False,separators=(',',':')),encoding='utf8')
    print('GATE measured',key,len(rows),''.join(str(sum(r['contact'])) for r in rows),flush=True)
