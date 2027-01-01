"""Writing desk in chapter two, camera-facing staging only.
Run in Blender using -b -P draught.py to export AN_Draught. The office and
journey use the same rig. No animation is added to the desktop interaction.
"""
from pathlib import Path
source=Path(__file__).resolve().parent
exec(compile((source/'coda.py').read_text(encoding='utf-8').split('def sample_keys')[0],str(source/'coda.py'),'exec'),globals())
import numpy as np
def measure(s):
    # Isolate the original rest hand, its bind centres & sparse skin weights.
    basis=handspace(s).transposed()
    def origin(p):return list(basis@(V(p)-wrist(s)))
    bones=[on('hand',s),on('forearm',s)]+[fbone(n,i,s) for n in fingers for i in range(3)]
    w=[];pos=[]
    for vertex in staff.data.vertices:
        weights={staff.vertex_groups[g.group].name:g.weight for g in vertex.groups}
        if not any(n in weights for n in bones):continue
        p=origin(vertex.co)
        if p[0]<-11:continue
        pos.append(p)
        w.append([weights.get(n,0.) for n in bones])
    return np.array(pos),np.array(w),np.array([[origin(fingerp(n,i,s)) for i in range(4)] for n in fingers])
if '-hand' in opt:
    p,w,j=measure(-1)
    np.savez(str(Path(opt[-1])/'handStudy.npz'),p=p,w=w,j=j)
    print('original rig',p.shape,w.shape,j.shape,flush=True)
    sys.exit(0)
# The grip is fitted to the three finger pads in wrist space, not the
# unweighted ends of the finger bones. A writing pencil is 15.5 cm long.
GRIP=[29.84661,9.60924,44.16507,-.41084,9.41374,60.66862,50.23221,
      1.74486,28.04571,58.00788,25.65386,0,21,49,27,.02177,26.57364,
      59.01868,31.02052,-5.21698,19.08683,3.46763,5.88886,-22.49785]
offset=V((6.73319,11.03976,-7.93155))
shaft=V((-.36013,-.44966,1.)).normalized()
spin0=axes(*GRIP[:3])
gripframe=handspace(-1).to_4x4()@spin0.transposed()
p0=wrist(-1)+gripframe@offset
p1=p0+(gripframe@shaft)*15.5
print('Pencil authored in reference pose, Blender right hand',list(p0),list(p1))
top=81.51
def penpath(t):
    # Trace the fold of the right wing, indicate the crease with two
    # lighter passes, then look up. Idle breath never displaces the nib.
    u=t/240.*tau
    k0=smooth(t,0,38);k1=smooth(t,42,76);k2=smooth(t,77,105)
    k3=smooth(t,106,125);k4=smooth(t,126,147);k5=smooth(t,151,171)
    k6=smooth(t,180,237)
    x=38.+6.9*k0-5.7*k1+3.2*k2-4.5*k3+4.2*k4-.5*k5-3.6*k6
    y=-6.-8.5*k0+1.9*k1+2.6*k2+2.7*k3-.9*k4+1.2*k5+1.*k6
    z=top+.019+.85*env(t,38,49,54,76)+.67*env(t,105,113,116,125)+5.3*env(t,148,180,204,237)
    return V((x,y,z))
def trace(f,checks=None):
    t=f%240
    u=t/240.*tau
    b=sin(2*u-.52)
    lift=env(t,152,181,205,236)
    look=env(t,142,174,201,230)
    eyes=env(t,139,150,199,210)
    n=env(t,37,60,85,147)
    rise=env(t,154,188,201,233)
    d={'root':I4}
    h=V((-3.45+.43*b+.85*rise,-1.2+1.6*rise+.38*cos(u),85.4+.25*b+.38*rise))
    d['pelvis']=frame('pelvis',h,axes(1,7.32-3.*rise,1.64*b))
    tr=V((4.6+1.29*b-17.2*lift,32.5-9.*rise+1.4*b,-3.54+4.33*rise-.49*b))
    hr=V((-7.-9*n-56*look,57.-47.*look+2*b,3.5-7.*look+2.2*b))
    for name,k in (('spine.01',.55),('spine.02',.87),('chest',1.)):
        d[name]=frame(name,d[parent[name]]@bind[name],axes(*(tr*k)))
    for name,k in (('neck',.5),('head',1.)):
        d[name]=frame(name,d[parent[name]]@bind[name],axes(*(tr.lerp(hr,k))))
    facepose(d,False,blinks(t,29,131,203),-.28*n-.87*eyes,-.58+.85*eyes,.05+.68*eyes,
            .06+.69*look,.05+.16*eyes,t,.43*b-1.87*look,.68*b-.82*rise)
    for s in (-1,1):
        th,shn,ft=[on(n,s) for n in ('thigh','shin','foot')]
        hp=d['pelvis']@hip(s)
        foot=V((-2.68*s,10.36*s,8.27))
        kn,fp=dual(hp,foot,V((1.,s*.21,.03)),(hip(s)-knee(s)).length,(knee(s)-ankle(s)).length)
        d[th]=aim(th,hp,kn,(Y,RZ(4*s)@Y))
        d[shn]=aim(shn,kn,fp,(Y,RZ(4*s)@Y))
        d[ft]=frame(ft,fp,RZ(s*7.24))
        cl,ua,fa,hd=[on(n,s) for n in ('clavicle','upperarm','forearm','hand')]
        sh=d['chest']@shoulder(s)+V((2.6-.45*rise,-.18*s,.86-.4*s*b))
        if s<0:
            twist0=RZ(4.6*sin(u*2.)+3.*lift)@RY(-5.*lift)
            spin=twist0@spin0
            goal=penpath(t)-twist0@offset
        else:
            spin=axes(-16,4,-7)
            goal=V((33,21,top+4.99))
        pole=V((-.69,1.1*s,-.51))
        el,wr=dual(sh,goal,pole,(shoulder(s)-elbow(s)).length,(wrist(s)-elbow(s)).length)
        d[cl]=aim(cl,d['chest']@bind[cl],sh)
        d[ua]=aim(ua,sh,el)
        xx=(wr-el).normalized()
        perp=spin@Z
        ori=fixaxis(xx,perp if perp.cross(xx).length>.22 else spin@X)@handspace(s).transposed().to_4x4()
        base=d[ua].to_3x3()
        v0=(base@(wrist(s)-elbow(s))).normalized()
        tiny=v0.rotation_difference(xx).to_matrix()@base
        twist=(ori.to_3x3()@tiny.transposed()).to_quaternion()
        if twist.w<0:twist.negate()
        angle=2*atan2(V((twist.x,twist.y,twist.z)).dot(xx),twist.w)
        d[ua]=frame(ua,sh,(Quaternion((el-sh).normalized(),.19*angle).to_matrix()@base).to_4x4())
        d[fa]=frame(fa,el,Quaternion(xx,-.32*angle).to_matrix().to_4x4()@ori)
        d[hd]=frame(hd,wr,spin@handspace(s).transposed().to_4x4())
        for j,key in enumerate(fingers):
            if s>0:
                bend(d,d[hd],spin,key,s,*((2,7,1) if key!='thumb' else (0,1,2)))
                continue
            vals=GRIP[3+j*4:7+j*4]
            prev=d[hd]
            for k in range(3):
                name=fbone(key,k,s)
                center=prev@bind[name]
                adjust=RZ(vals[0]) if k==0 else I4
                if key=='thumb' and k==0:adjust=RX(GRIP[-1])@adjust
                # Rotations about successively transformed knuckles
                local=handspace(s).to_4x4()
                sp=prev.to_3x3().to_4x4()@local
                prev=pivot(center,sp@adjust@RY(vals[k+1])@sp.transposed())@prev
                d[name]=prev
        if checks is not None:
            checks[s].append([(goal-wr).length, degrees(xx.angle(spin@X)), (sh-wr).length, 
                              ((d[hd]@p0-penpath(t)).length if s<0 else 0),*el])
    return d
def audit():
    groups={};checks={};dist={}
    for s in (-1,1):
        p,w,j=measure(s)
        source=(p@np.array(handspace(s)).T)+np.array(wrist(s))
        bones=[on('hand',s),on('forearm',s)]+[fbone(n,i,s) for n in fingers for i in range(3)]
        groups[s]=[(name,np.c_[source[wt>0],np.ones((wt>0).sum())]*wt[wt>0,None],np.where(wt>0)[0],len(p)) for name,wt in zip(bones,w.T)]
        checks[s]=[];dist[s]=[]
    for f in range(241):
        d=trace(f,checks)
        for s in (-1,1):
            pc=np.zeros((groups[s][0][3],3))
            for name,pts,ids,L in groups[s]:
                pc[ids]+=pts@np.array(d[name])[:3,:].T
            dist[s].append(float(np.min(pc[pc[:,0]>19.,2])-top))
    for s in (-1,1):
        nums=np.array(checks[s])
        print('wrist reach error angular bend reach lead error elbow coordinate bounds',s,np.min(nums,axis=0).round(4),np.max(nums,axis=0).round(4))
        print('finger clearance from page',np.round([min(dist[s]),max(dist[s])],3),dist[s].index(min(dist[s])))
        assert np.max(nums[:,0])<.008 and min(dist[s])>-.025
audit()
if '-test' not in opt:
    take=newclip('AN_Draught',240,trace,True)
    ship(take.name,clip=take)
