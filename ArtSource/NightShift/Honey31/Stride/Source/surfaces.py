"""Offline tracking views. This file changes only disposable render sessions.
The graphic is a map of deformation regions, NOT an internal anatomy scan.
"""
import sys,bpy as B, numpy as np
from pathlib import Path
D=B.data
def lin(v):
    a=np.asarray([int(v[i:i+2],16) for i in (0,2,4)],float)/255.
    return np.where(a>.04045,((a+.055)/1.055)**2.4,a/12.92)
def smooth(a,b,t):
    t=np.clip((t-a)/(b-a),0,1)
    return t*t*(3.-2.*t)
def layer_view(which):
    for n in ('Silk   ·   Coat',):
        D.objects[n].hide_render=True
    o=D.objects['Coat']
    if which=='base':return
    me=o.data
    count=len(me.vertices)
    rest=np.empty((count,3),'f');me.vertices.foreach_get('co',rest.ravel())
    x,y,z=rest.T*100
    weights={}
    def delta(name):
        q=np.empty_like(rest)
        me.shape_keys.key_blocks[name].data.foreach_get('co',q.ravel())
        return np.linalg.norm(q-rest,axis=1)*100
    for a in ('Absorb','Glide','Drive','Fold','Hock'):
        weights[a]=delta(a+'.L')+delta(a+'.R')
    weights['Back']=np.maximum(delta('Long'),delta('Round'))
    # Palette paints the editable envelopes, attenuated where they fall off.
    colors=(('Glide','278589'),('Absorb','5C4772'),('Back','608C9F'),
            ('Drive','C35138'),('Fold','E89D42'),('Hock','C27967'))
    w=np.stack([weights[k] for k,c in colors],axis=1)
    w[:,1]*=smooth(48.,43.,z)
    w[:,2]*=.86;w[:,3]*=.946;w[:,5]*=1.37
    mx=w.max(1)
    first=w**6.
    pigment=(first@np.array([lin(c) for k,c in colors]))/np.maximum(first.sum(1)[:,None],1.e-7)
    e=smooth(.069,.289,mx)
    tone=np.array(lin('EBC684'))*.73+lin('F5DDC3')*.27
    base=me.color_attributes['Base']
    # Fade into the original down when close to the paw, and toward the neck.
    rgba=np.ones((count,4),'f')
    rgba[:,:3]=tone+(pigment-tone)*e[:,None]
    base.data.foreach_set('color',rgba.ravel())
    me.update()
