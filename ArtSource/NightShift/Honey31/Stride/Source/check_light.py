"""Run on Miel-Light.blend. Verify the linked instance, ground, foot separation, muscle shapes and framing."""
import bpy as B,sys
from pathlib import Path
src=Path(__file__).resolve().parent
sys.path.insert(0,str(src))
from contact import get,contact,pads,cKDTree,root,rig,scene,D,C,np,json,time
from bpy_extras.object_utils import world_to_camera_view
from mathutils import Vector
bands=('ForeToe.L','ForeToe.R','HindToe.L','HindToe.R')
def test():
    assert len([o for o in scene.objects if o.type=='ARMATURE'])==1
    assert all(not k.is_missing for k in D.libraries)
    assert rig.animation_data.action.name.startswith('11')
    body=scene.objects['Coat']
    raw=get(body.data.vertices)
    x,y,z=raw.T
    near=[np.flatnonzero((z<19.)&(np.sign(x)==j)&(np.sign(y)==s))[::2] for j in (1,-1) for s in (1,-1)]
    p0=pads()
    cam=scene.camera
    n=4
    st=time.perf_counter()
    data=[]
    fr=range(1,263) if 'all' in sys.argv else range(102,145)
    frames=np.arange(fr.start,fr.stop-1+.03,1./n)
    sk=body.data.shape_keys.key_blocks
    fk=scene.objects['Socket   ·   Coat'].data.shape_keys.key_blocks
    tips=[]
    for f in frames:
        scene.frame_set(int(f),subframe=f%1.)
        dg=C.evaluated_depsgraph_get()
        v=get(body.evaluated_get(dg).data.vertices)
        if body.matrix_world.to_scale().x!=1.:raise RuntimeError('non-unity!')
        ev=rig.evaluated_get(dg)
        P=np.array([ev.matrix_world @ ev.pose.bones[k].head for k in bands])*100
        zpad=np.array([contact(k) for k in p0])
        vv=[v[k] for k in near];dist=[]
        for l,r in ((0,2),(1,3),(0,1),(2,3)):
            a,b=vv[l],vv[r]
            g=np.linalg.norm(np.maximum(0.,np.maximum(a.min(0)-b.max(0),b.min(0)-a.max(0))))
            if g<6.:
                gd,id0=cKDTree(a).query(b,distance_upper_bound=24.)
                g=gd.min()
                if g<2.5 and 'close' in sys.argv:
                    ix=gd.argmin();print(round(float(f),2),l,r,'%.3f'%g,a[id0[ix]].round(1),b[ix].round(1),P[0].round(1),P[2].round(1))
            dist.append(g)
        gap=max([abs(k.value-fk[k.name].value) for k in list(sk)[1:]])
        mm=np.array(body.matrix_world.translation)*100.
        hair=scene.objects['Silk   ·   Coat'].evaluated_get(dg)
        lo=np.array(hair.bound_box)
        center=lo.mean(0)*100+np.array(hair.matrix_world.translation)*100.
        rawmid=np.mean([v.min(0),v.max(0)],0)+mm
        tail=ev.pose.bones['Tail.10']
        tip=ev.matrix_world@tail.tail
        n0=ev.matrix_world@ev.pose.bones['Head'].tail
        eye=ev.matrix_world@ev.pose.bones['Iris.L'].head
        jaw=ev.matrix_world@ev.pose.bones['Jaw'].tail
        vis=[0.,0.,0.,0.]
        if cam:
            pts=np.array([world_to_camera_view(scene,cam,k) for k in (n0,eye,jaw,tip,ev.matrix_world.translation)])
            vis=[pts[:,0].min(),pts[:,0].max(),pts[:,1].min(),pts[:,1].max()]
        data.append(dict(frame=f,contact=zpad,anchor=P,skin=v[:,2].min()+mm[2],
                         keys=gap,feet=dist,visible=vis,hair=np.linalg.norm(center-rawmid),
                         face=np.array(eye),tip=np.array(tip),
                         body=np.array(ev.matrix_world.translation)))
    tab={k:np.array([e[k] for e in data]) for k in data[0]}
    land=tab['contact']<.019
    locked=land[1:]&land[:-1]
    slip=np.linalg.norm(np.diff(tab['anchor'][:,:,:2],axis=0),axis=-1)*10.*locked
    summary=dict(frames=len(frames),start=float(frames.min()),end=float(frames.max()),quarter_steps=True,
                 min_pad_mm=(tab['contact'].min(0)*10.).round(5).tolist(),
                 contact_step_mm=slip.max(0).round(5).tolist(),on_frame=frames[slip.argmax(0)+1].tolist(),
                 min_gap_cm=tab['feet'].min(0).round(4).tolist(),
                 gap_frame=frames[tab['feet'].argmin(0)].tolist(),
                 skin_min_mm=round(float(tab['skin'].min()*10.),5),
                 hair_center_deviation_cm=round(float(tab['hair'].max()),5),
                 mouth_and_tail_XY=[round(float((np.min if i%2==0 else np.max)(tab['visible'][:,i])),4) for i in range(4)],
                 travel_cm=round(float(np.ptp(tab['body'][:,0])*100.),4),
                 mismatch=float(tab['keys'].max()))
    print('SHORT',summary,flush=True)
    for k in ('anchor','tip','face','body'):
        acc=np.linalg.norm(np.diff(tab[k],2,axis=0),axis=-1)*(1. if k=='anchor' else 100.)
        print(k,'max quarter acceleration',np.round(acc.max(0),3),frames[acc.argmax(0)+1],flush=True)
    print('Elapsed',time.perf_counter()-st)
    if 'all' in sys.argv:
        (root/'tmp'/'suncheck.json').write_text(json.dumps(summary,indent=1),encoding='utf-8')
    if 'details' in sys.argv:
        for i,f in enumerate(frames):
            if f%1==0:print(f,tab['contact'][i].round(1),tab['feet'][i].round(1))
if __name__=='__main__':test()
