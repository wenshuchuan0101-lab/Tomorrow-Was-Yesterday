"""In-house illustration assets. Coordinates in centimetres in the running office.
Geometry has separate, softly tinted bands along rims and recessed joins. All
graphics, including the folded birds on the tins, are geometry or authored ink.
No textures from photographs. Run in background in Blender 5.2.
"""
import bpy, bmesh, mathutils, random, sys
from pathlib import Path
from math import *
from mathutils import Vector as V, Matrix, Euler
base=Path(__file__).resolve().parent.parent
dest=base/'Cupboard'
dest.mkdir(parents=True,exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
sc=bpy.context.scene;sc.unit_settings.system='METRIC';sc.unit_settings.scale_length=.01
random.seed(417)
allobs=[];vertices=[];faces=[];palette=[];smooths=[]
cream='ffeac1';white='fff9da';blue='14788d';jade='37b5aa';mint='a9e9cc';coal='38334c';red='dc524a';orange='ff8543';sun='ffc24f';brown='853d4b';violet='826393';brass='df823c';indigo='32325b'
def tint(x):return V(tuple(int(x[i:i+2],16)/255 for i in (0,2,4))) if type(x) is str else V(x)
def fade(a,b,t):return tint(a).lerp(tint(b),t)
def face(ids,c,soft=True):
    if len(ids)<3:return
    faces.append(ids);palette.append(tint(c));smooths.append(soft)
def vert(p):
    vertices.append((p[0],-p[1],p[2]))
    return len(vertices)-1
def rot(deg):return Euler(tuple(radians(x) for x in deg)).to_matrix()
def wall(rings,c,close=False,soft=True):
    for k in range(len(rings)-1+int(close)):
        a,b=rings[k],rings[(k+1)%len(rings)];n=max(len(a),len(b))
        for i in range(n):
            j=(i+1)%n
            poly=[a[i],a[j],b[j],b[i]] if len(a)==len(b) else [a[0],b[j],b[i]] if len(a)==1 else [a[i],a[j],b[0]]
            face(poly,c(k,i) if callable(c) else c,soft)
def rr(t,p):return copysign(abs(t)**p,t)
def lathe(at,rings,col,sz=(1,1,1),tilt=(0,0,0),n=40,powr=1,soft=True,closed=False):
    a=V(at);rot0=rot(tilt);r=[]
    for radius,z,*q in rings:
        pts=[]
        for j in range(n if radius>.0001 else 1):
            theta=j*tau/n
            v=V((radius*rr(cos(theta),powr),radius*rr(sin(theta),powr),z))
            if q:v+=V((q[0],q[1] if len(q)>1 else 0,0))
            pts.append(vert(a+rot0@(V(sz)*v)))
        r.append(pts)
    wall(r,col,closed,soft)
def oval(at,rad,col,tilt=(0,0,0),n=24,p=1.0,h=None):
    h=h or n//2
    lathe(at,[(rr(sin(j*pi/h),p),-rr(cos(j*pi/h),p)) for j in range(h+1)],col,rad,tilt,n,p)
def ring(at,r,t,c,tilt=(0,0,0),sz=(1,1,1),n=32):
    lathe(at,[(r+t*cos(j*tau/8),t*sin(j*tau/8)) for j in range(8)],c,sz,tilt,n,closed=True)
def disc(at,r,h,c,tilt=(0,0,0),n=36):
    lathe(at,[(0,-h/2),(r*.93,-h/2),(r,-h*.42),(r,h*.42),(r*.93,h/2),(0,h/2)],c,tilt=tilt,n=n)
def tube(pts,rs,c,n=10,soft=True):
    r=[];ps=list(map(V,pts));b=None
    for i,p in enumerate(ps):
        forward=(ps[min(len(ps)-1,i+1)]-ps[max(0,i-1)]).normalized()
        if b is None:b=forward.orthogonal().normalized()
        tangent=b.cross(forward).normalized()
        b=forward.cross(tangent).normalized()
        radius=rs[i] if isinstance(rs,(list,tuple)) else rs
        r.append([vert(p+radius*(tangent*cos(j*tau/n)+b*sin(j*tau/n))) for j in range(n)])
    wall(r,c,soft=soft)
    face(r[0][::-1],c if not callable(c) else c(0,0),False)
    face(r[-1],c if not callable(c) else c(len(pts)-2,0),False)
def ribbon(a,b,c,col):face([vert(a),vert(b),vert(c)],col,False)
def export(name):
    me=bpy.data.meshes.new('SM_'+name);me.from_pydata(vertices,[],faces);me.update()
    obj=bpy.data.objects.new(me.name,me);sc.collection.objects.link(obj)
    # Correct orientation separately on each separate shell.
    bm=bmesh.new();bm.from_mesh(me);bmesh.ops.recalc_face_normals(bm,faces=bm.faces[:]);bm.to_mesh(me);bm.free();me.update()
    attr=me.color_attributes.new(name="Pigment",type="BYTE_COLOR",domain="CORNER");uv=me.uv_layers.new()
    lo=min(p[2] for p in vertices);hi=max(p[2] for p in vertices)
    for i,f in enumerate(me.polygons):
        f.use_smooth=smooths[i]
        for k in f.loop_indices:
            v=me.vertices[me.loops[k].vertex_index].co
            t=(v.z-lo)/(hi-lo+.01);q=palette[i]*(.835+.166*t)
            attr.data[k].color=(min(1,q.x+.02*t),q.y,min(1,q.z+.04*(1-t)),1)
            uv.data[k].uv=(.5+v.x*.01,.5+v.z*.01)
    me.update()
    bpy.ops.object.select_all(action='DESELECT');obj.select_set(True);bpy.context.view_layer.objects.active=obj
    bpy.ops.export_scene.fbx(filepath=str(dest/(obj.name+'.fbx')),use_selection=True,object_types={'MESH'},
        apply_unit_scale=True,apply_scale_options='FBX_SCALE_UNITS',axis_forward='-Y',axis_up='Z',add_leaf_bones=False,
        bake_anim=False,path_mode='AUTO',use_mesh_modifiers=True,mesh_smooth_type='FACE',colors_type='LINEAR',prioritize_active_color=True)
    allobs.append(obj)
    print(obj.name,len(vertices),len(me.polygons),flush=True)
    vertices.clear();faces.clear();palette.clear();smooths.clear()
def savebook(name="ServingTray"):
    for i,o in enumerate(allobs):o.location=(52*(i%5),60*(i//5),0)
    for area in bpy.context.screen.areas if bpy.context.screen else []:
        if area.type=="VIEW_3D":
            for v in area.spaces:
                if v.type=='VIEW_3D':
                    v.shading.color_type='VERTEX';v.region_3d.view_distance=235
                    v.region_3d.view_location=(92,43,2)
    bpy.ops.wm.save_as_mainfile(filepath=str(dest/(name+'.blend')),compress=True)
