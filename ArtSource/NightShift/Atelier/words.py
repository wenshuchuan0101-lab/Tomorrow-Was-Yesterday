"""Seated response and dialogue poses. Root, feet and desk contacts stay in local coordinates.
The corneas start moving before the head. Smile, brows, lip opening and a tilted chin live
on separate curves. Guest choices can wait on the four-second listening cycle."""
def headtrack(p,angles,blinkval,gx,gz,eyebrow,corner,opening,f):
    incoming=p['head']
    # Blend a small amount of the head turn at the neck.
    for name,weight in [('neck',.44),('head',1.)]:
        old=p[name]
        axis=axes(*(angles*weight))
        p[name]=frame(name,p[parent[name]]@bind[name],axis)
    facepose(p,False,blinkval,gx,gz,eyebrow,corner,opening,f,
             .21*sin(f*.158)+.058*angles.y,.2*sin(f*.078)+.043*angles.x)
    return p

def speak(f,*beats):
    return max(0.,max((env(f,start-e,start,start+1,start+e*1.34)*k for start,e,k in beats),default=0))
def blank(f):
    # Waiting for a question. Repeat the pose exactly when no input arrives.
    a=tau*(f%150)/150
    p=clean(131+5.42*sin(a))
    direction=.22*sin(a*2)+.29*env(f%150,26,31,83,88)
    return headtrack(p,V((.38+.88*sin(a),-3.15+.57*sin(a*2),-1.8+.43*sin(a))),
        blinks(f%150,49,127),direction,.03+.08*sin(a),.09+.096*sin(a),.098,.034+.029*sin(a),f%150)
def introduction(f):
    # Three poses of the old office loop, with speech movement and a silent lapse.
    t=ease(f,(0,30),(52,80),(118,108),(151,127),(197,142),(273,153),(334,161),(372,164))
    p=clean(t)
    up=smooth(f,104,171);recall=env(f,196,225,264,305)
    gy= -.67+.96*smooth(f,99,103)-.72*env(f,239,246,251,263)
    dx=.41*sin(f*.051)+.74*env(f,87,94,109,115)
    chin=-5.1*up + 14.1*(1-up)+6.45*env(f,211,229,253,278)+2.3*env(f,282,289,291,295)
    face=V((-9.77*(1-up)+.61*sin(f*.044)+4.1*env(f,271,293,318,357),chin,-1.1+3.21*recall))
    mouth=speak(f,(8,4,.28),(17,5,.76),(24,4,.64),(32,6,.73),(40,3,.31),(55,6,.48),(65,6,.43),(74,4,.68),(83,5,.57),(89,4,.38),(98,5,.71),(109,5,.45),(119,5,.39),(270,7,.57),(277,4,.44),(286,6,.93),(309,6,.28),(317,4,.46),(324,5,.31),(333,8,.64))
    return headtrack(p,face,blinks(f,40,107,196,255,312,346),dx,gy,
        -.16+.73*recall+.19*up,.03+.15*up-.27*recall,mouth+.09*env(f,181,189,221,244),f)

def raise_palm(p,f,s,amount,which):
    # Feed an FK wrist pose into a two-bone reach, then solve the finger arcs
    # independently. Full return uses bone-space transforms, not a root offset.
    if amount<.00001:return p
    d=p.copy()
    cl,ua,fa,hd=[on(n,s) for n in ('clavicle','upperarm','forearm','hand')]
    sh=p[ua]@shoulder(s)
    if which==1:
        goal=V((32.5+1.6*sin(f*.08),15.6*s,96.1+1.04*sin(f*.12)))
        spin=axes(-24*s,-22+8*sin(f*.08),-s*127)
        fold=env(f,46,71,92,101)*.86
    else:
        goal=V((23.1+1.08*sin(f*.072),17.5*s,94.3+1.45*cos(f*.084)))
        spin=axes(-67*s,-24.1,-s*78)
        fold=.57*smooth(f,23,64)
    sh+=V((1.72,1.03*s,.76))
    el,wr=dual(sh,goal,V((-.51,.8*s,-.89)),(shoulder(s)-elbow(s)).length,(wrist(s)-elbow(s)).length)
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
        bend(d,d[hd],spin,key,s,2.61+j+fold*(.71+j),4+1.47*j+fold*(1.53+2*j),2+.41*j+fold*(2.03+j))
    return poseblend(p,d,amount)
def hear(f,kind):
    p=blank(f)
    if kind==0:
        # First human sound in the job title. The name catches, then resolves.
        focus=env(f,9,26,93,129)
        mouth=speak(f,(49,5,.52),(60,5,.72),(69,4,.57),(79,7,.69),(85,4,.19),(101,7,.72),(110,6,.59),(115,5,.34))
        pose=V((-7*focus+3.2*env(f,54,67,89,103),-4.76*focus-1.96+5.9*env(f,38,59,64,72),-4*focus))
        p=headtrack(p,pose,blinks(f,19,97),-.65*env(f,6,9,28,35),.34*focus,
                 .97*focus,.16*focus+.05,.28*env(f,18,31,33,42)+mouth,f)
    if kind==1:
        glimpse=env(f,8,30,68,95)
        chest=env(f,27,48,100,132)
        mouth=speak(f,(55,4,.39),(64,6,.66),(72,4,.34),(82,6,.64),(99,5,.48),(105,7,.76),(115,7,.79))
        pose=V((7.62*glimpse-3.,15.8*glimpse-2.88,-1.5+6.24*chest))
        p=headtrack(p,pose,blinks(f,18,78,122),.58*glimpse,-.9*env(f,0,12,60,77),.54,.17+.71*chest,mouth,f)
        p=raise_palm(p,f,1,chest,1)
    if kind==2:
        up=env(f,31,46,79,117)
        mouth=speak(f,(53,7,.54),(67,6,.52),(73,3,.43),(81,6,.54),(94,4,.29),(102,6,.89))
        pose=V((9.87*env(f,11,31,41,61),-3.5+5.8*env(f,34,43,48,54)+6.2*env(f,82,99,103,116),2.2*up))
        p=headtrack(p,pose,blinks(f,38,86),.89*env(f,2,7,37,46),.38,.36+.12*up,.61*up+.4,mouth,f)
        p=raise_palm(p,f,-1,env(f,20,48,98,127),2)
    if f<11:p=poseblend(blank(0),p,smooth(f,0,11))
    if f>121:p=poseblend(p,blank(0) if kind<2 else wake(0),smooth(f,121,150))
    return p

clips=[('Manager',372,introduction,False),('Quiet',150,blank,True),('Hear',150,lambda f:hear(f,0),False),
       ('Remember',150,lambda f:hear(f,1),False),('Tomorrow',150,lambda f:hear(f,2),False)]
for nm,count,func,loop in clips:
    clip=newclip('AN_'+nm,count,func,loop)
    ship(clip.name,clip=clip)
save_source(dest/'Coda.blend',clip,staff,other)
