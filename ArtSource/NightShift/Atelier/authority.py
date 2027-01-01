"""A precise, forced return to the Enter key. The cable leads her shoulder,
wrist and index separately. Export only this performance; all five other
conversation clips and both instances of the employee mesh remain as shipped."""
from pathlib import Path
setup=Path(__file__).resolve().parent/'coda.py'
exec(compile(setup.read_text(encoding='utf8').split('def sample_keys():')[0],str(setup),'exec'),globals())
exec(compile((here/'words.py').read_text(encoding='utf8').split('clips=[')[0],str(here/'words.py'),'exec'),globals())
rows=[]

def press_button(p,f):
    # Axis conversion: x,y,z values in Blender's cm rig become (-448-y,387-x,z) at the desk.
    s=-1
    cl,ua,fa,hd=[on(n,s) for n in ('clavicle','upperarm','forearm','hand')]
    d=p.copy()
    sh=d['chest']@shoulder(s)
    pulse=env(f,371,385,395,423)
    sh+=V((3.1+.83*pulse,-.4-1.56*pulse,1.02+2.03*pulse))
    h=env(f,377,395,408,439)
    j=env(f,427,437,441,462)
    a=env(f,452,462,474,487)
    # Hold the three short fingers just clear, let tendons do the last 2 cm.
    ori=axes(-5.15+4.21*h-2.07*a,11.7+10.5*h+1.4*j,-6.1-6.9*h)
    hand=frame(hd,V((0,0,0)),ori@handspace(s).transposed().to_4x4())
    def fingershot(hand):
        for n in fingers:
            if n=='index':angles=(-1.9-3.28*j,6.05+1.02*pulse,4.96)
            elif n=='thumb':angles=(-10.85,3.07,2.14)
            else:
                k=['middle','ring','pinky','little'].index(n) if n in ['middle','ring','pinky','little'] else 1
                angles=(-17-3*k+3.74*h,14.25+4.8*k+4.65*h,9+3.71*k+2.01*h)
            bend(d,hand,ori,n,s,*angles)
    fingershot(hand)
    rel=d[fbone('index',2,s)]@fingerp('index',3,s)
    mark=V((66.55-4.80*h-1.42*a,-25.13-1.67*h+.87*a,81.10+9.44*h+3.9*a+1.52*env(f,405,424,429,437)-1.019*j))
    goal=mark-rel
    el,wr=dual(sh,goal,V((-.36,-.80,-1.)),(shoulder(s)-elbow(s)).length,(wrist(s)-elbow(s)).length)
    d[cl]=aim(cl,d['chest']@bind[cl],sh)
    d[ua]=aim(ua,sh,el)
    xx=(wr-el).normalized()
    axis=fixaxis(xx,ori@Z)@handspace(s).transposed().to_4x4()
    base=d[ua].to_3x3()
    v0=(base@(wrist(s)-elbow(s))).normalized()
    tiny=v0.rotation_difference(xx).to_matrix()@base
    twist=(axis.to_3x3()@tiny.transposed()).to_quaternion()
    if twist.w<0:twist.negate()
    angle=2*atan2(V((twist.x,twist.y,twist.z)).dot(xx),twist.w)
    d[ua]=frame(ua,sh,(Quaternion((el-sh).normalized(),.175*angle).to_matrix()@base).to_4x4())
    d[fa]=frame(fa,el,Quaternion(xx,-.305*angle).to_matrix().to_4x4()@axis)
    d[hd]=frame(hd,wr,ori@handspace(s).transposed().to_4x4())
    fingershot(d[hd])
    return poseblend(p,d,env(f,365,389,465,493))

def forced(f):
    if f<344:return introduction(f)
    if f<367:p=introduction(f)
    else:
        u=env(f,371,401,441,464)
        recoil=env(f,431,438,442,463)
        p=clean(163.8+.6*sin(f*.067))
        chin=-3.5+18*u+1.38*recoil
        p=headtrack(p,V((-3.47*u+.91*sin(.031*f),chin,-1.42+3.08*u)),
            blinks(f,375,435,487),-.58*u,-.69*env(f,370,383,446,459),-.24*u-.34*recoil,.12-.33*u,.07+.24*u+.17*recoil,f)
        if f<380:p=poseblend(introduction(366),p,smooth(f,366,380))
    p=press_button(p,f)
    if f>457:p=poseblend(p,clean((f-529)%300),smooth(f,457,529))
    return p

groups=[v.name for v in staff.vertex_groups]
print('groups',groups,flush=True)
samples=[]
for v in staff.data.vertices:
    ww=[(groups[g.group],g.weight) for g in v.groups if g.weight>0.]
    if any(k.endswith('.R') and k.split('.')[0].lower() in ['index','thumb','hand','ring','pinky','little','middle'] for k,w in ww):
        samples.append((v.co.copy(),ww,max(ww,key=lambda w:w[1])[0].split('.')[0]))
print('counts',len(samples),flush=True)
def lowest(p,f):
    low={}
    for q,ww,tag0 in samples:
        pt=sum(((p[k]@q)*w for k,w in ww),V((0,0,0)))
        x,y,z=-448-pt.y,387-pt.x,pt.z
        fx=(x+434)/3.71;fy=(y-312.25)/4.1;r,c=round(fy),round(fx)
        if not(-6<=c<=6 and 0<=r<=3):continue
        contact=env(f,431,437,442,451) if c==3 and r==2 else 0.
        depth=z-(80.29+.073*(319-y)-.36*contact)
        t=round(depth,4)
        if tag0 not in low or t<low[tag0][0]:low[tag0]=[t,round(x,3),round(y,3),round(z,3)]
    return low

for f in range(365,530):
    p=forced(f)
    def place(v):return [round(c,4) for c in (-448-v.y,387-v.x,v.z)]
    q={'f':f,'hand':place(p['hand.R']@bind['hand.R'])}
    for name in fingers:q[name]=place(p[fbone(name,2,-1)]@fingerp(name,3,-1))
    q['pads']=lowest(p,f)
    rows.append(q)
(here/'force_contact.json').write_text(json.dumps(rows,indent=1))
for row in rows[::14]:print('TRACE',row,flush=True)
if 'inspect' in opt:sys.exit(0)
clip=newclip('AN_Proxy',529,forced,False)
ship(clip.name,clip=clip)
save_source(dest/'Deputy.blend',clip,staff,other)
