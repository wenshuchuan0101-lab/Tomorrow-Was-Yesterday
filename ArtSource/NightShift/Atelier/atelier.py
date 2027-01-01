"""Atelier / staff portrait for Tonight's Office. Z-up, cm. Character faces +X, her left is +Y."""
from pathlib import Path
from math import *
from mathutils import Matrix,Vector,Quaternion
import bpy, sys, os, json, time, random, bisect, collections
from functools import lru_cache
here=Path(__file__).resolve().parent
dest=here.parent/'Cast'
out=dest
out.mkdir(exist_ok=True)
opt=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
def run(step):
    f=here/(step+'.py')
    exec(compile(f.read_text(encoding='utf8'),str(f),'exec'),globals())
bpy.ops.wm.read_factory_settings(use_empty=True)
sc=bpy.context.scene
sc.unit_settings.system='METRIC'
sc.unit_settings.scale_length=.01
sc.render.fps=30
sc.world=bpy.data.worlds.new("Studio")
sc.world.color=(.1,.11,.145)
V=Vector
def limit(v,lo=0.,hi=1.):return max(lo,min(hi,v))
def lin(x,a,b):return limit((x-a)/(b-a))
def smooth(x,a,b):
    q=lin(x,a,b);return q*q*(3-2*q)
def bell(x,x0,r):return exp(-((x-x0)/r)**2)
def mix(a,b,f):return a*(1-f)+b*f
def blend(a,b,t):
    if isinstance(a,str):a={a:1.}
    if isinstance(b,str):b={b:1.}
    return {n:v for n in (a.keys()|b.keys()) if (v:=a.get(n,0.)*(1-t)+b.get(n,0.)*t)>.00001}
def powr(x,f):return copysign(abs(x)**f,x)
def sample(table,t):
    i=bisect.bisect_right(table,(t,1.e8))-1
    if i<0:return tuple(table[0][1:])
    if i>=len(table)-1:return tuple(table[-1][1:])
    a,b=table[i],table[i+1]
    return tuple(mix(u,w,(t-a[0])/(b[0]-a[0])) for u,w in zip(a[1:],b[1:]))
def curve(table,t):
    # C1 cubic through control cages. Tangents are clamped at silhouette extrema.
    i=bisect.bisect_right(table,(t,1.e9))-1
    if i<0:return tuple(table[0][1:])
    if i>=len(table)-1:return tuple(table[-1][1:])
    a,b=table[i],table[i+1];dt=b[0]-a[0];k=(t-a[0])/dt
    def vel(j,n):
        r,s,p=table[max(0,j-1)],table[j],table[min(j+1,len(table)-1)]
        f=(s[n]-r[n])/(s[0]-r[0]) if j>0 else (p[n]-s[n])/(p[0]-s[0])
        g=(p[n]-s[n])/(p[0]-s[0]) if j<len(table)-1 else f
        return 0. if f*g<=0 else 2*f*g/(f+g)
    return tuple(mix(a[j],b[j],k*k*(3-2*k))+k*(1-k)*dt*((1-k)*vel(i,j)-k*vel(i+1,j)) for j in range(1,len(a)))
def steps(rows,n,fn=curve):
    return [(t,*fn(rows,t)) for a,b in zip(rows,rows[1:]) for k in range(n) for t in [mix(a[0],b[0],k/n)]]+[rows[-1]]
def along(points,n=3):
    return [row[1:] for row in steps([(float(i),*p) for i,p in enumerate(points)],n)]
@lru_cache(None)
def rgb(h):
    return V(tuple(int(h[k:k+2],16)/255 for k in (0,2,4)))
def col(h):return rgb(h) if isinstance(h,str) else h
def shade(h,v):return col(h)*v
def tonu(a,b,v):return mix(col(a),col(b),limit(v))
palette={}
for nm,r,m in [('Skin',.79,0),('Textile',.86,0),('Tresses',.76,0),('Cotton',.93,0),('Knit',.9,0),('Hide',.39,.09),('Porcelain',.35,.01),('Brass',.33,.69),('Ink',.78,0),('Glint',.35,0)]:
    mat=palette[nm]=bpy.data.materials.new(nm)
    mat.use_nodes=True
    nt=mat.node_tree; p=nt.nodes.get("Principled BSDF")
    v=nt.nodes.new('ShaderNodeVertexColor');v.layer_name='Palette'
    v.location=(-460,220)
    nt.links.new(v.outputs[0],p.inputs['Base Color'])
    p.inputs['Roughness'].default_value=r;p.inputs['Metallic'].default_value=m
    p.inputs['Specular IOR Level'].default_value=.23 if nm not in ('Hide','Brass','Porcelain') else .36
    if nm=='Glint':nt.links.new(v.outputs[0],p.inputs['Emission Color']);p.inputs['Emission Strength'].default_value=.58
    if nm in ('Cotton','Knit'):p.inputs['Sheen Weight'].default_value=.085 if nm=='Knit' else .031
    mat.diffuse_color=(.36,.36,.4,1)
def normalize(w):
    if isinstance(w,str):return {w:1.}
    top=sorted(((v,k) for k,v in w.items() if v>.00005),reverse=True)[:4]
    return {k:v/sum(vv for vv,kk in top) for v,k in top}
P=[];W=[];C=[];F=[];I=[];UV=[];smoothFaces=[];parts={}
def part(nm):parts[nm]=len(P)
def pt(p,w,h,uv=(0,0)):
    P.append(tuple(p));W.append(normalize(w));C.append(tuple(limit(ch) for ch in col(h)));UV.append(uv)
    return len(P)-1
def face(verts,m,soft=True):
    F.append(tuple(verts));I.append(list(palette).index(m));smoothFaces.append(soft)
def sheet(rows,m,cyclic=False,caps=False,inv=False,soft=True):
    # first param winds around the form, second param runs upward along its length
    for a,b in zip(rows,rows[1:]):
        assert len(a)==len(b)
        for i in range(len(a) if cyclic else len(a)-1):
            j=(i+1)%len(a)
            q=(a[i],a[j],b[j],b[i]);face(q[::-1] if inv else q,m,soft)
    if caps:
        face(rows[0] if inv else rows[0][::-1],m,False)
        face(rows[-1][::-1] if inv else rows[-1],m,False)
def surf(fn,n,m,mat,loop=False,inv=False,caps=False,soft=True):
    rows=[]
    for v in range(m+1):
        r=[]
        for j in range(n if loop else n+1):
            u=j/n
            r.append(pt(*fn(u,v/m),(u,v/m)))
        rows.append(r)
    sheet(rows,mat,loop,caps,inv,soft)
def objmesh(name):
    me=bpy.data.meshes.new(name)
    me.from_pydata(P,[],F);me.update()
    for m in palette.values():me.materials.append(m)
    me.polygons.foreach_set('material_index',I)
    me.polygons.foreach_set('use_smooth',smoothFaces)
    attr=me.color_attributes.new(name='Palette',type='BYTE_COLOR',domain='POINT')
    # authored sRGB palette, no baked highlights except designed glints
    import numpy as np
    colors=np.array(C,dtype='f')
    colors=np.where(colors<=.04045,colors/12.92,((colors+.055)/1.055)**2.4)
    rgba=np.hstack([colors,np.ones((len(C),1),dtype='f')])
    attr.data.foreach_set('color',rgba.flatten())
    u=me.uv_layers.new(name='Weave')
    vid=np.empty(len(me.loops),np.int32)
    me.loops.foreach_get('vertex_index',vid)
    u.data.foreach_set('uv',np.array(UV,dtype='f')[vid].flatten())
    ob=bpy.data.objects.new(name,me);sc.collection.objects.link(ob)
    groups=collections.defaultdict(lambda:collections.defaultdict(list))
    for i,w in enumerate(W):
        for n,val in w.items():groups[n][round(val,5)].append(i)
    for n,vs in groups.items():
        g=ob.vertex_groups.new(name=n)
        for wt,ii in vs.items():g.add(ii,wt,'REPLACE')
    print('Geometry',name,len(P),len(F),len(groups),'bones',flush=True)
    return ob
def reset():
    for a in (P,W,C,F,I,UV,smoothFaces,parts):a.clear()
X=V((1,0,0));Y=V((0,1,0));Z=V((0,0,1))
def ball(center,rad,w,h,m='Skin',n=16,k=10,rot=None,expn=1.):
    c=V(center)
    def fn(u,v):
        a=tau*u;b=(v-.5)*(pi-.007)
        f=powr(cos(b),expn)
        p=V((powr(cos(a),expn)*f*rad[0],powr(sin(a),expn)*f*rad[1],powr(sin(b),expn)*rad[2]))
        p=c+(rot@p if rot else p)
        return p, w(p) if callable(w) else w,h(p) if callable(h) else h
    surf(fn,n,k,m,True,caps=True)
def tube(pts,r,w,h,m='Textile',n=9,axis=X,twist=0,mod=None,close=False):
    # parallel-transported ellipses, radius along projected reference then across
    rows=[];cs=list(map(V,pts));last=None
    if len(cs)<2:return
    for j,c in enumerate(cs):
        u=j/(len(cs)-1)
        t=(cs[min(len(cs)-1,j+1)]-cs[max(0,j-1)]).normalized()
        ref=axis if last is None else last
        xx=ref-t*t.dot(ref)
        if xx.length<.01:
            xx=(Y if abs(t.y)<.9 else X).cross(t)
        xx.normalize();last=xx.copy()
        if twist:xx=Quaternion(t,twist*u)@xx
        yy=t.cross(xx)
        sz=r[j] if isinstance(r,list) else r
        rx,ry=sz if isinstance(sz,tuple) else (sz,sz)
        line=[]
        for i in range(n):
            a=tau*i/n
            p=c+xx*rx*cos(a)+yy*ry*sin(a)
            if mod:p=mod(p,u,a)
            ww=w(p,u,a) if callable(w) else w
            hh=h(p,u,a) if callable(h) else h
            line.append(pt(p,ww,hh,(i/n,u)))
        rows.append(line)
    if close:rows.append(rows[0])
    sheet(rows,m,True,not close)
def cord(points,r,w,h,m='Textile',n=7,sub=3,axis=X):
    q=along(points,sub)
    tube(q,[r(i/(len(q)-1)) for i in range(len(q))] if callable(r) else r,w,h,m,n,axis)
def block(c,rad,w,h,mat='Textile',rot=None,expn=.2):
    ball(c,rad,w,h,mat,16,10,rot,expn)
def panel(border,w,h,mat='Textile',push=.06):
    # curved cut panel with a thin wrapped edge
    a=[V(v) for v in border]
    if sum(v.y*q.z-q.y*v.z for v,q in zip(a,a[1:]+[a[0]]))<0:a.reverse()
    center=sum(a,V((0,0,0)))/len(a);center.x+=push
    rings=[]
    for f,k,c in ((1,-.15,.8),(1,0,.91),(.977,.05,1.),(.65,.05,1.),(.3,.05,1.)):
        ring=[]
        for v in a:
            p=center.lerp(v,f)+X*k
            ring.append(pt(p,w(p) if callable(w) else w,shade(h,k*0+c),(p.y/10,p.z/10)))
        rings.append(ring)
    sheet(rings,mat,True,True)
def tag(s):return '.L' if s>0 else '.R'
def on(n,s):return n+tag(s)
def fk(n,s=None):return n if s==None else on(n,s)
def weights(centers,z):
    if z<=centers[0][0]:return centers[0][1]
    for (a,w),(b,q) in zip(centers,centers[1:]):
        if z<=b:return blend(w,q,smooth(z,a,b))
    return centers[-1][1]
