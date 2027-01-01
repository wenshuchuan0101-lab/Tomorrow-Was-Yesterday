"""Xiaoman hears a tap on the tea-room glass. Local vectors in Blender cm.
The eye-line is solved to the candy box and the moving bird; shoes take turns
pivoting on the floor. AN_Aside offsets only the weight, the in-game actor owns
the 35 cm step. Retains the staff skeleton including both eyelids and fingers.
"""
from pathlib import Path
p=Path(__file__).resolve().parent
subject='Man'
exec(compile((p/'atelier.py').read_text('utf8'),str(p/'atelier.py'),'exec'),globals())
for dark in (False,True):
    blind=dark;reset();run('portrait');run('wardrobe')
    globals()['other' if dark else 'staff']=objmesh('SK_Man'+('Veil' if dark else ''))
run('binding');run('deliver');humanrig();run('performance')
exec(compile((here/'gesture.py').read_text('utf8').split('for name,count,loop in')[0],str(here/'gesture.py'),'exec'),globals())
def tea(f,step=False):
    # UE actor yaw stays at -90. Blender +Y points toward the jug.
    t=f if not step else 0
    q=smooth(f,0,30) if step else 1.
    off=V((-6.,-35.,0))
    body=off*smooth(f,1.2,30.) if step else off
    eye=env(t,108,118,245,255)
    turn=env(t,112,138,243,263)
    trunk=env(t,116,145,241,265)
    hipturn=env(t,120,153,235,265)
    # Both feet take a small step each way. Lean over the trailing leg,
    # then shift onto the leading one before the second foot leaves the floor.
    weight=1.84*sin(pi*t/45.)
    weight+=4.3*env(t,108,119,128,140)-3.9*env(t,130,140,145,160)
    weight+=4.7*env(t,222,232,244,249)-3.5*env(t,242,250,255,270)
    if step:weight=4.*env(f,0,3,9,13)-5.*env(f,11,17,22,28)
    footstate={}
    for s in (-1,1):
        k=env(t,117,137,233,250) if s<0 else env(t,135,154,250,268)
        sep=smooth(f,2,16) if s<0 else smooth(f,15,29)
        if not step:sep=1.
        heel=V((-.91*s,9.19*s,8.32))
        target=V((heel.x,heel.y,8.32))
        fore=(RZ(-56)@V((heel.x-1.2,heel.y,8.32)))
        arc=sin(pi*k)+sin(pi*sep)
        base0=target.lerp(fore,k)+(off*sep-body)
        footstate[s]=(base0+V((.71*arc,0,3.1*arc)),RZ(5.37*s-56*k)@RY(7.1*arc),arc)
    breath=sin(t*tau/90.)
    chestyaw=17.-90.*trunk
    weightpoint=RZ(-48*hipturn)@V((-.83,weight,0.))
    center=V((weightpoint.x,weightpoint.y,85.37+.26*breath-.72*sum(st[2] for st in footstate.values())))
    hips=axes(6-63*hipturn,1.6,weight*.36)
    d={'root':I4,'pelvis':frame('pelvis',center,hips)}
    for n,k in [('spine.01',.43),('spine.02',.78),('chest',1.)]:
        tr=axes(mix(6-63*hipturn,chestyaw,k),mix(3.,8.44-6.6*trunk+.42*breath,k),1.27*trunk)
        d[n]=frame(n,d[parent[n]]@bind[n],tr)
    # At 4.5 s she's looking outside. Her eyes move first.
    yaw=32.-(128.+6.*env(t,125,137,156,180))*turn+1.7*breath
    pitch=28.5-21*turn-10.2*env(t,124,137,152,170)+.88*breath
    for n,k in (('neck',.42),('head',1.)):
        d[n]=frame(n,d[parent[n]]@bind[n],axes(mix(chestyaw,yaw,k),mix(7.-5*trunk,pitch,k),-2.5-4.67*turn))
    facepose(d,False,blinks(t,42,110,197,250),.18-.36*eye-.62*(eye-turn),-.36+.47*eye,eye,.38+.35*eye,.37*env(t,122,129,143,152),t,-.55*turn,.73*env(t,115,121,127,138))
    for s in (-1,1):
        th,shn,ft=[on(n,s) for n in ('thigh','shin','foot')]
        hp=d['pelvis']@hip(s)
        heel,angle,arc=footstate[s]
        kn,fp=dual(hp,heel,hips@V((1.,.23*s,.05)),(hip(s)-knee(s)).length,(knee(s)-ankle(s)).length)
        d[th]=aim(th,hp,kn,(Y,hips@Y));d[shn]=aim(shn,kn,fp,(Y,hips@Y));d[ft]=frame(ft,fp,angle)
        cl,ua,fa,hd=[on(n,s) for n in ('clavicle','upperarm','forearm','hand')]
        greet=env(t,132,161,195,229) if s==-1 else 0.
        sh=d['chest']@shoulder(s)+V((.62*greet,.61*s*greet,2.28*greet))
        lean=RZ(chestyaw)
        wave=sin(t*.31)
        point=V((10.29+.97*breath,s*19.4,-8.+2.3*arc))
        point=point.lerp(V((28.+1.37*wave,-22.5+2.84*wave,50+2.3*breath)),greet)
        goal=center+lean@point
        spin=lean@slerp(axes(-5*s,72,-71*s),axes(-22.,-67.,77.+14*wave),greet)
        pole=lean@V((-.91,.47*s,-.19-.6*greet))
        el,wr=dual(sh,goal,pole,(shoulder(s)-elbow(s)).length,(wrist(s)-elbow(s)).length)
        d[cl]=aim(cl,d['chest']@bind[cl],sh)
        d[ua]=aim(ua,sh,el)
        xx=(wr-el).normalized();perp=spin@Z
        ori=fixaxis(xx,perp if perp.cross(xx).length>.22 else spin@X)@handspace(s).transposed().to_4x4()
        base=d[ua].to_3x3()
        v0=(base@(wrist(s)-elbow(s))).normalized()
        tiny=v0.rotation_difference(xx).to_matrix()@base
        twist=(ori.to_3x3()@tiny.transposed()).to_quaternion()
        if twist.w<0:twist.negate()
        ang=2*atan2(V((twist.x,twist.y,twist.z)).dot(xx),twist.w)
        d[ua]=frame(ua,sh,(Quaternion((el-sh).normalized(),.19*ang).to_matrix()@base).to_4x4())
        d[fa]=frame(fa,el,Quaternion(xx,-.32*ang).to_matrix().to_4x4()@ori)
        d[hd]=frame(hd,wr,spin@handspace(s).transposed().to_4x4())
        for j,key in enumerate(('thumb','index','middle','ring','little')):
            bend(d,d[hd],spin,key,s,*((2,4,3) if j==0 else (8+j-8*greet,16+j-12*greet,7.2-4.1*greet)))
    if step and f<=14:return poseblend(act(53,'Offer'),d,smooth(f,0,14))
    return d
for label,count,entry in [('Aside',30,True),('Window',270,False)]:
    c=newclip('AN_'+label,count,lambda f:tea(f,entry),not entry);ship(c.name,clip=c)
save_source(dest/'WindowSeat.blend',c,staff,other)
