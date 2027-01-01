"""Hand-authored comb, three lock scales, short pile and flowing furnishings.
Native hair curves with armature-driven geometry. No runtime add-on required.
"""
from studio import *
def fibre_material():
    m=D.materials.new('Honey silk   ·   软金被毛')
    m.diffuse_color=rgba('E3A861')
    make,wire=nodeset(m)
    out=make('ShaderNodeOutputMaterial',623,12)
    hair=make('ShaderNodeBsdfHairPrincipled',284,12)
    hair.model='CHIANG'; hair.parametrization='COLOR'
    hair.inputs['Roughness'].default_value=.524
    hair.inputs['Radial Roughness'].default_value=.604
    hair.inputs['Coat'].default_value=.03
    hair.inputs['IOR'].default_value=1.45
    hair.inputs['Random Roughness'].default_value=.105
    h=make('ShaderNodeHairInfo',-801,-307)
    grade=make('ShaderNodeValToRGB',-473,-289)
    ramp=grade.color_ramp
    ramp.elements[0].color=(.47,.392,.318,1.)
    ramp.elements[1].color=(1.,1.,1.,1.)
    ramp.elements.new(.62).color=(.916,.852,.81,1.)
    grade.label='Darker roots   /   受光毛尖'
    wire(h.outputs['Intercept'],grade.inputs[0])
    shade=make('ShaderNodeAttribute',-542,39)
    shade.attribute_name='Pigment'
    mul=make('ShaderNodeMixRGB',-45,40);mul.blend_type='MULTIPLY'
    mul.inputs[0].default_value=1.
    wire(grade.outputs[0],mul.inputs[2]);wire(shade.outputs[0],mul.inputs[1])
    wire(mul.outputs[0],hair.inputs['Color'])
    wire(hair.outputs[0],out.inputs[0]);return m

def scatter(k,v,f,n,area,density,rand):
    # allocate more fibres to velvet than to long locks
    mean=v[f].mean(axis=1)
    x,y,z=mean.T
    if k=='Coat':
        var=21.+16.*step(26.,4.,z)
    elif k=='Head':var=25+36*step(34.,49.,x)
    elif k=='Jaw':var=39.
    elif k=='Tail':var=32.
    else:var=24.
    w=area*var
    count=int(round(np.sum(w)*density))
    ids=rand.choice(len(w),size=count,p=(w/w.sum()).astype('f'))
    uv=rand.random((count,2),dtype='f')
    uv=np.where((uv.sum(1)>=1)[:,None],1.-uv,uv)
    bar=np.column_stack([uv,1.-uv.sum(1)])
    ofs=f[ids]
    p=np.einsum('ij,ijk->ik',bar,v[ofs])
    norm=unit(np.einsum('ij,ijk->ik',bar,n[ofs]))
    pigment,flow,L,H,cl,scatter,cover,fly=paint(k,p,norm)
    keep=rand.random(count,dtype='f')<cover
    return [b[keep].astype('f') for b in (p,norm,pigment,flow,L,H,cl,scatter,fly)]
def groom_one(k,v,f,amount,seed):
    rng=np.random.default_rng(seed)
    n,area=normals(v,f)
    p,n,pig,flow,lift0,loft,cl,scat,fly = scatter(k,v,f,n,area,amount,rng)
    length=lift0
    nHair=len(p)
    print('COMB',k,nHair,flush=True)
    x,y,z=p.T
    # Voronoi bunches with a little twist. Both guide fields use six
    # dimensions to prevent hair locking across the ear and face or the legs.
    a=np.column_stack([p,n*1.37])
    def closest(z):
        z=z[:min(nHair,len(z))]
        idx=cKDTree(a[z]).query(a)[1]
        return z[idx]
    weight=1/np.square(np.clip(length,.74,8.5))
    subs=np.argsort(rng.exponential(1.,size=nHair)/(weight**.72))
    centres=closest(subs[:min(int(.30*nHair),int(area.sum()*.83))])
    tiny=closest(subs[:min(int(.66*nHair),int(area.sum()*2.47))])
    def random1():return rng.uniform(-1.,1.,nHair).astype('f')
    def random3():return rng.standard_normal((nHair,3),dtype='f')
    sparks=rng.random(nHair)<.026*fly
    under=(rng.random(nHair)<.30)&~sparks
    main=~(sparks|under)
    broad=rough(p/4.67)
    drift=(.207*broad+.105*random3()[centres]+.036*random3()[tiny])
    deviation=(.042+.069*sparks+.038*under).astype('f')
    dr=(drift+random3()*deviation[:,None])*scat[:,None]
    flow+=dr
    tangent=unit(flow-n*dot(n,flow)[:,None])
    # prevent a cowlick blowing straight through the skin
    side=unit(np.cross(n,tangent))
    curl=random1()[centres]*.131+random1()[tiny]*.155+.043*random1()
    zig=random1()[centres]*.182+random1()[tiny]*.094+.035*random1()
    smo=step(1.,4.,length)
    start=random1()[centres]*2.21+random1()[tiny]*.86
    scale=1.+random1()[centres]*.114+random1()[tiny]*.135+.109*random1()
    length=np.maximum(.10,length*scale*(1.+.217*sparks-.49*under))
    loft=np.clip(loft+.133*random1()[centres]+.097*random1()[tiny]+.056*random1()+.113*sparks+.095*under,.105,.987)
    waviness=(.032+.034*smo)*(.82+.26*random1())+.023*sparks
    if k=='Tail':
        # Lock-length variations follow a slightly twisted comb through the vane.
        waviness*=.74;loft*=.854;zig*=.39;curl*=.54
        lift=step(-42.,-66.,x)
        group_wave=.11*np.cos(.715*x[centres]+.63*z[centres]+.61*y[centres])+.04*np.sin(.45*x+.23*z)
        length*=1+lift*(group_wave*.72+.008)+.078*lift*step(.07,-.42,n[:,2])*(1.-step(-61.,-70.,x))
        tuft=.56*np.sin(.82*x[centres]+1.07*y[centres]-.42*z[centres])
        cl*=1.+.086*lift
    if k=='Coat':
        comb=step(44.,57.,z)
        waviness*=1.-.34*comb;zig*=1.-.24*comb;curl*=1.-.24*comb
    if k=='Head':
        loft+=.09*step(37.,48.,x);waviness*=.73
        zig*=.85;curl*=.8
    hue=1.+.092*random1()[centres]+.078*random1()[tiny]+.126*random1()+.164*sparks-.072*under
    pig=tint(pig,'F4CE9A',sat(.043+.056*random1()+.074*sparks))
    pig=np.clip(pig*hue[:,None],.017,.984).astype('f')
    # Ray traced translucent fibres. Slight density compensation on drafts,
    # fine terminal points even in extreme close view.
    rad=(.0212+.0061*random1()+.0066*under-.0043*sparks)*(amount**-.38)
    rad*=.937+.057*smo
    if k=='Head':rad*=.945-.19*step(39.,49.,x)
    if k=='Tail':rad*=.947
    count=10 if k in ('Tail','Ear.L','Ear.R') else 8
    pts=np.empty((nHair,count,3),'f')
    radii=np.empty((nHair,count),'f')
    rad*=1.04
    direct0=unit(tangent*.95+n*loft[:,None])
    # only the tangent-plane offset is used for clumping, not the normal.
    offmac=p[centres]-p;offmac-=n*dot(n,offmac)[:,None]
    offmic=p[tiny]-p;offmic-=n*dot(n,offmic)[:,None]
    catch=(main*1.+under*.34+sparks*.068)*smo
    for i,t0 in enumerate(np.linspace(0.,1.,count)):
        t=np.float32(t0)
        # First get an arc for every strand. Outward growth at the base,
        # tightly combed along the leg, forward curl at tail and ankles.
        swept=(t**1.05)*(.956-.14*loft)
        out=loft*(1.6*t-.70*t**2)+.019*t+.51*curl*t*t
        if k=='Tail':out+=step(-55.,-72.,x)*t*t*.145
        sway=waviness*((np.sin(start+7.6*t)-np.sin(start))*.72*t+.34*t**.74*np.sin(13.7*t+start*.68))+zig*t*t
        fringe=waviness*(np.cos(start+6.5*t)*.43*t+.27*t*np.sin(12.35*t+start))
        out+=fringe
        q=tangent*swept[:,None]+n*out[:,None]+side*sway[:,None]
        q[:,2]-=(.024+.077*smo)*t*t
        if k=='Head':q[:,0]-=t*.094*step(89.,98.,z)
        if k=='Tail':
            # a buoyant, asymmetric pennant rather than a solid brush
            q[:,2]+=t*t*(.212*step(-43.,-62.,x)+.033*step(0.,1.,n[:,2]))
            q[:,0]-=t*t*(.36*step(-55.,-72.,x))
            angle=step(-57.,-69.,x)
            q[:,2]+=angle*.106*np.sin(t*4.86+.37)*t*t
            # tips group into pennants; crest folds, lower plumage curls round it
            q[:,2]+=angle*(.115*np.sin(x*.83+y*.67+z*.38)+.158*step(.28,-.62,n[:,2]))*t*t
            q[:,1]-=angle*.165*np.tanh(y*.93)*t*t
            q[:,2]+=lift*(tuft*.11+.116*np.sin(4.35*(t-.64))-.014)*t*t
            q[:,1]+=lift*.094*tuft*t*t
        q+=((direct0[centres]-direct0)*(.47*t**1.37)+(direct0[tiny]-direct0)*(.495*t**1.65))*(cl*catch)[:,None]
        q=p+q*length[:,None]
        q+=(offmac*.653*t**1.22+offmic*.572*t**1.43)*(catch*cl*np.minimum(1.,.35*length))[:,None]
        q-=n*(np.minimum(.114,.146*length)*(1.-t)**3.6)[:,None]
        if k=='Tail':
            amt=step(-54.,-69.,x)*.77
            turn=t*t*amt
            q[:,1]-=turn*(.715*y)
            q[:,0]-=turn*.57*(p[:,0]+68.+(p[:,2]-60.)*.74)
            q[:,2]-=turn*.627*(p[:,2]-60.+(p[:,0]+68.)*.73)
            q[:,2]+=turn*.85*step(61.,55.,p[:,2])
        if k=='Jaw':
            q[:,2]=np.minimum(q[:,2],71.62)
        if k=='Coat':
            q[:,2]=np.maximum(.098,q[:,2])
            # collar band remains visible through the growing ruff
            a,w=tilt(q[:,0],q[:,2],(28,65),.342)
            _,w0=tilt(x,z,(28,65),.342)
            wr=mix(w,np.sign(w0)*np.maximum(abs(w),.986+.153*np.cos(q[:,1]*1.07)),step(4.,1.4,abs(w))*step(1.,.09,t))
            dd=wr-w;q[:,0]+=dd*.335;q[:,2]+=dd*.942
        pts[:,i]=q
        radii[:,i]=rad*(.043+.957*(1.-t**1.78)**.787)
    return p,pts,radii,pig,tiny
def native(name,pts,rad,pig,m):
    a,b,c=pts.shape
    hair=D.hair_curves.new(name)
    hair.add_curves([b]*a)
    hair.set_types(type='CATMULL_ROM')
    hair.position_data.foreach_set("vector",np.ascontiguousarray(pts.ravel()*S,dtype='f'))
    attrib(hair,'radius',rad*S)
    colorattr(hair,'Pigment',pig,'CURVE')
    attrib(hair,'resolution',np.full(a,2,dtype='i'),'INT','CURVE')
    obj=link(name,hair,coat)
    hair.materials.append(m)
    return obj
def groom(data,bulbs,amount=1.,arm=None):
    m=fibre_material()
    total=0
    for i,(k,(v,f)) in enumerate(data.items()):
        if k=='Nose':continue
        p,pts,rad,pig,roots=groom_one(k,v,f,amount,202801+i)
        obj=native('Silk   ·   '+k,pts,rad,pig,m)
        total+=len(p)
        if arm is not None:
            from follow import comb_rig
            comb_rig(arm,obj,k,p,roots)
        elif k=='Jaw':obj.matrix_world=bulbs['Jaw'].matrix_world.copy()
    eye_fuzz(m,arm,amount)
    Sc['GroomStrands']=total+int(6100*amount)*2
    print('FIBRES',total,flush=True)

def eye_fuzz(m,arm,amount):
    from details import orbital,EYE
    rng=np.random.default_rng(381)
    pts=[];r=[];pigs=[]
    for side,(cup,v,s) in orbital.items():
        size=int(6100*amount)
        t=rng.random(size)*np.pi*2
        # roots grow from either side of the sculpted lid, continuing the curls
        frac=rng.uniform(.001,.663,size)
        f0=t*112/(np.pi*2)
        ring=(f0.astype(int)%112)
        j=(frac*17).astype(int)
        w=f0%1;f=frac*17%1
        def sample(j):
            return mix(v[j,ring],v[j,(ring+1)%112],w[:,None])
        p=mix(sample(j),sample(j+1),f[:,None])
        normal=unit(p-np.array([EYE[0],s*EYE[1],EYE[2]])[None,:])
        d=unit(vec(-.63,s*np.cos(t)+s*.41,np.sin(t)*.69))
        rand=rng.standard_normal((len(d),3))*.072
        q=unit(d+normal*.33+rand)
        l=rng.uniform(.68,1.29,size)*(.46+.98*step(.00,.39,frac))
        piece=np.empty((size,6,3),'f')
        for j,u in enumerate(np.linspace(0.,1.,6)):
            piece[:,j,:]=p+normal*(np.sin(2.1*u)*.22-.032) + q*l[:,None]*u
        c=tint(col('533022'),'ECB981',step(.015,.446,frac))
        c*=rng.uniform(.78,1.16,size)[:,None]
        pts.append(piece)
        pigs.append(c)
        r.append(rng.uniform(.011,.017,size)[:,None]*np.array([.96,1.,.93,.79,.56,.046])[None,:])
    obj=native('Velour   ·   眼周',np.concatenate(pts),np.concatenate(r),np.concatenate(pigs),m)
    if arm is not None:
        from action import joint
        joint(arm,obj,'Head')
