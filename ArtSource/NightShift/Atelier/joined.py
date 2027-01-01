"""The little sister and the new in-place locomotion library, in centimetres.
Run with Blender in background. All changes use the original office skeleton.
The linked hands share a target in the midpoint between two roots, 76 cm apart."""
from pathlib import Path
import sys
root_dir=Path(__file__).resolve().parent
subject='Man'
exec(compile((root_dir/'atelier.py').read_text(encoding='utf8'),'atelier.py','exec'),globals())
for blind in (False,True):
    reset();run('portrait');run('wardrobe')
    for i in range(parts['bob'],parts['vest']):
        v=V(C[i])
        C[i]=tuple(tonu('211f35','713c32',min(1,sum(v)*.74)))
    for i in range(parts['vest'],parts['neck']):
        v=V(C[i]);x,y,z=P[i]
        C[i]=tuple(tonu('b24428','ffb73d',min(1,sum(v)*1.53+.18)))
        if 92<z<94 or abs(z-99)<.37:C[i]=tuple(col('eed29d'))
    # Two low ribbon ends articulate with the hair. Cropped amber vest, round
    # glasses loop on the belt and a paper bird sewn to a walnut satchel.
    for s in (-1,1):
        edge=on('bob',s)
        for j in range(5):
            ball((-8.3-.86*j,9.91*s+.64*cos(j*pi),156.8-j*3.),(2.51-j*.22,2.1,2.7),edge,'4e2a2d','Tresses',14,9)
        ball((-11.8,10*s,142.2),(1.76,2.1,1.3),edge,'ffbb43','Knit')
        for q in (-1,1):
            panel([(-12.7,10*s,142),(-14.,s*10+q*4.,137),(-14.,s*10+q*2.,135.3)],edge,'ee5430','Knit',.41)
    block((-10.2,0,112.),(4.7,12.5,11.9),'spine.02','603338','Hide',expn=.46)
    block((-14.54,0,116.),(1.5,12.7,6.4),'spine.02','ab4c32','Hide',expn=.34)
    for s in (-1,1):
        cord([(-13,7*s,120),(-8.,9*s,128),(-.2,10.7*s,130),(8.4,10*s,125.),(8.8,12*s,111.),(-1,12.7*s,106.),(-9.5,11*s,107.)],.96,'spine.02','7f3524','Hide')
        panel([(-16.3,0,116),(-16.3,s*9.5,121),(-16.3,s*4,114)],'spine.02','f8d080' if s>0 else 'fff3d2','Cotton',.19)
    ball((-16.6,0,112.),(.43,1.51,1.51),'spine.02','eba849','Brass')
    raw=objmesh('SK_Rin'+('Test' if blind else ''))
    if not blind:staff=raw
    else:other=raw
run('binding');run('deliver');humanrig()
run('performance')
gsource=(here/'gesture.py').read_text(encoding='utf8').split('for name,count,loop in')[0]
exec(compile(gsource,'gesture.py','exec'),globals())
if '-grip' not in sys.argv:ship('SK_Rin',model=staff)
def stride(f,n):
    mode=n
    pair={'HoldEast':-1,'HoldWest':1,'ReachEast':-1,'ReachWest':1}.get(n,0)
    spring=n=='Spring'
    reach=n.startswith('Reach')
    climb=n=='Rungs'
    run0=not spring and not climb and not reach
    t=(f/32.)%1 if not (spring or reach) else f/32.
    a=t*tau
    q=sin(t*pi)**.86 if spring and t<1 else 0.
    u=smooth(f,0,30) if reach else 1
    lean=12 if run0 else 4.2 if climb else 15*q
    cyc=cos(a) if not (spring or reach) else 0
    sway=sin(a) if not (spring or reach) else 0
    bob=2.05*sin(2*a-1.3) if run0 else .8*cyc if climb else -7.*(bell(f,2,3)+bell(f,29,3)) if spring else 0.
    offset=V((-.6-2.45*q,1.7*sway,84.78+bob-4.*q-(6.74 if climb else 0)))
    d={'root':I4, 'pelvis':frame('pelvis',offset,axes(4.*cyc,2.6+4.1*q,-.96*sway))}
    rot=V(((-6.5 if not climb else 7.)*cyc,lean,2.14*cyc))
    for b,v in [('spine.01',.48),('spine.02',.72),('chest',1.)]:d[b]=frame(b,d[parent[b]]@bind[b],axes(*(rot*v)))
    for b,v in [('neck',.45),('head',1.)]:
        ant=axes(*rot.lerp(V((2.3*cyc+pair*(7 if run0 else 34*u),-25 if climb else -5.1*q-1.7*cyc,-2.*sway)),v))
        d[b]=frame(b,d[parent[b]]@bind[b],ant)
    facepose(d,False,0.,pair*.34,.63 if climb else -.24*q,.5+.31*q,.44,.14+.1*q,t*32,1.4*sway-1.17*q,1.2*cyc)
    for s in [-1,1]:
        th,shn,ft=[on(k,s) for k in ('thigh','shin','foot')]
        hp=d['pelvis']@hip(s)
        w=(t+(.5 if s<0 else 0))%1.
        if climb:
            # One rung per arm and leg every half cycle. Contact moves down
            # in body space at the exact rate of climbing in the world.
            move=max(0,w-.5)*2
            high=40.-80.*w+80.*smooth(move,0.,1.)
            toe=-3;target=V((18.-14*sin(move*pi),s*12.9,8.32+high))
        elif run0:
            move=max(0.,w-.32)/.68
            u0=move-sin(2*pi*move)/(2*pi)
            dx=27.2-170*w+170*u0
            high=27.3*sin(move*pi)**1.64*(1.26-.81*move)
            toe=36*sin(tau*move)*sin(pi*move)-6.4*sin(pi*move)
            target=V((dx,s*8.66,8.32+high))
        elif spring:
            toe=(3 if s>0 else 38)*q
            target=V((28.*s*q,9.*s,8.32+(17.4 if s<0 else 26.)*q))
        else:
            toe=0;target=V((-1.78*s,s*9.,8.32))
        kn,fp=dual(hp,target,V((1.,s*.22,.0)),(hip(s)-knee(s)).length,(knee(s)-ankle(s)).length)
        d[th]=aim(th,hp,kn,(Y,RZ(s*4)@Y));d[shn]=aim(shn,kn,fp,(Y,RZ(s*4)@Y))
        d[ft]=frame(ft,fp,RZ(s*4.1)@RY(toe))
        cl,ua,fa,hd=[on(k,s) for k in ('clavicle','upperarm','forearm','hand')]
        sh=d['chest']@shoulder(s)+V((1.9,0,1.8 if climb else -.43))
        pole=V((-.91,.28*s,-.61))
        wristroll=axes(-15*s,19+15*s*cyc,-67*s)
        if climb:
            ww=(w+.5)%1.;mov=max(0.,ww-.5)*2.
            zv=161.-80.*ww+80.*smooth(mov,0.,1.)
            goal=V((28.-7.6*sin(pi*mov),s*14.92,zv))
            pole=V((-.64,.57*s,-.83));wristroll=axes(-29*s,-26,-96*s)
        elif spring:
            goal=offset+V((9+21.*s*q,18.*s+19.7*s*q,-4.+q*(37+19*s)))
        else:
            goal=offset+V((18-21*s*cyc,18.56*s,19.-10.*s*cyc))
        if reach:
            goal=offset+V((6.,17.46*s,-5.97))
            wristroll=axes(-6*s,79,-71*s)
        if pair and s==pair:
            # Rest both wrists on the same spring, with one palm above the
            # other. The thumbs have a clear path over the far metacarpals.
            # Lift on uptake for finger clearance, ease the upper hand down
            # over the lower one. Compensate the shoulder counter-swing.
            spread=2.522+.16*cos(a+.36) if run0 else 2.47+smooth(f,8.,20.)*(3.48*(1.-smooth(f,21.,24.82))+.65*(1.-smooth(f,25.84,29.38)))
            contact=V((14.75+sin(a)*1.21 if run0 else 14.75,32.*s,94.47+bob+spread*s))
            x0=V((.68,.91*s,-.263+.28*s))
            normal=V((-.23,-.04,s*.967))
            targetroll=fixaxis(x0,normal)
            goal=goal.lerp(contact,u)
            wristroll=slerp(wristroll,targetroll,u)
            pole=V((-.476,.146*s,-.854))
        el,wr=dual(sh,goal,pole,(shoulder(s)-elbow(s)).length,(wrist(s)-elbow(s)).length)
        d[cl]=aim(cl,d['chest']@bind[cl],sh)
        if pair!=s:
            d[ua]=aim(ua,sh,el)
            ang=wristroll@handspace(s).transposed().to_4x4()
            d[fa]=aim(fa,el,wr,(Z,wristroll@Z))
            d[hd]=frame(hd,wr,ang)
            for j,key in enumerate(fingers):
                c=(u if pair==s else .72 if climb else .48 if run0 else .03)
                bend(d,d[hd],wristroll,key,s,6+18*c,8+39*c,4+20*c)
            continue
        # Distribute longitudinal pronation along the upper and lower arm,
        # keeping the cross-section continuous through the rolled cuffs.
        xx=(wr-el).normalized()
        zz=wristroll@Z
        wristroll=slerp(wristroll,fixaxis(xx,zz if abs(xx.dot(zz))<.94 else Y),.29 if s==pair else .81)
        h=fixaxis(xx,zz if abs(xx.dot(zz))<.94 else Y)
        ori=h@handspace(s).transposed().to_4x4()
        base=aim(ua,sh,el).to_3x3()
        v0=(base@(wrist(s)-elbow(s))).normalized()
        minimal=v0.rotation_difference(xx).to_matrix()@base
        twist=(ori.to_3x3()@minimal.transposed()).to_quaternion()
        if twist.w<0:twist.negate()
        rho=2.*atan2(V((twist.x,twist.y,twist.z)).dot(xx),twist.w)
        roll=Quaternion((el-sh).normalized(),.17*rho)
        d[ua]=frame(ua,sh,roll.to_matrix().to_4x4()@base.to_4x4())
        d[fa]=frame(fa,el,Quaternion(xx,-.25*rho).to_matrix().to_4x4()@ori)
        d[hd]=frame(hd,wr,wristroll@handspace(s).transposed().to_4x4())
        for j,key in enumerate(fingers):
            if pair==s:
                clasp=smooth(u,.53,1.)
                if key=='thumb':curl0=(1.-clasp,3+4*clasp,4.+8.*clasp)
                else:curl0=(3+10.*clasp+j,6.+(10.*1.82)*clasp+j*.8,3+(.772*10.)*clasp)
                bend(d,d[hd],wristroll,key,s,*curl0)
            else:
                c=.72 if climb else .48 if run0 else .03
                bend(d,d[hd],wristroll,key,s,6+18*c,8+39*c,4+20*c)
    return d
for name in ('Sprint','Spring','Rungs','ReachEast','ReachWest','HoldEast','HoldWest'):
    loop=not name.startswith('Reach') and name!='Spring'
    take=newclip('AN_'+name,32,lambda f:stride(f,name),loop)
    if '-grip' not in sys.argv or name.startswith(('Hold','Reach')):ship(take.name,clip=take)
save_source(dest/'SixSisters.blend',take,staff,other)
