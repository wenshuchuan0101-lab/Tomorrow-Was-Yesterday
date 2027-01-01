"""Skin correctives / canine surface volumes.
This module creates editable Blender shape keys. No simulation cache or
Python is required for playback. Values are authored for the silhouette
and are not intended as measured muscle forces or diagnostic information.
"""
import numpy as np
from form import step,gauss
# The proximal forelimb, ribcage sling, lateral hindlimb, and back each
# get an independent timing envelope. The skeleton supplies the basic
# flexion. None of these shapes is allowed to change pad placement.
zones=[
    ('Glide','ForeScapula','肩胛前送 / Reach'),
    ('Absorb','ForeUpper','撑地缓冲 / Load'),
    ('Fold','HindUpper','收腿 / Gather'),
    ('Drive','HindUpper','后肢推进 / Push'),
    ('Hock','HindShin','跗关节蹬伸 / Hock extension'),
    ('Round','Spine','腰背拱起 / Flexion'),
    ('Long','Spine','躯干伸展 / Extension')
]
def channels():
    for label,bone,note in zones:
        for si in (('.L','.R') if label not in ('Long','Round') else ('',)):
            yield label+si,bone+si,label,note

def vec(d,x,y,z):
    return (d[:,None]*np.stack(np.broadcast_arrays(x,y,z,d)[:3],axis=1)).astype('f')

def formkeys(v):
    # 'v' uses the sculpt rest coordinates in scene cm. All masks have a
    # continuous falloff in depth, length and height, including the midline.
    x,y,z=v.T
    clamp=step(12.1,20.1,z)*step(64.,57.6,z)
    def m(w,u,v,h,l,d,s=0.):
        return gauss(x-w+(z-v)*s,h)*gauss(z-v,d)*gauss(np.abs(y)-u,l)*clamp
    split=step(2.,10.6,np.abs(y))
    for sign,si in ((1.,'.L'),(-1.,'.R')):
        a=step(.8,9.4,y*sign)
        # scapular blade directed from high caudal edge to cranial humerus
        blade=m(17.,12.3,51.1,7.8,4.72,10.41,.54)*a
        cuff=m(22.,12.8,45.,6.08,5.,6.96,-.12)*a
        flank=m(9.,13.,46.,6.05,4.9,7.3,.49)*a
        yield 'Glide'+si,(vec(blade,1.16,sign*.81,.63)+vec(cuff,.47,sign*.55,-.24)
                           +vec(flank,.56,-sign*.32,.0))
        # Weight on front limb: upper triceps rounds, serratus sling
        # supports the ribcage. Narrow front edge recoils a little.
        tri=m(15.5,13.2,37.9,6.52,5.01,8.84,.06)*a
        sling=m(12.,9.3,32.,10.,5.84,5.2,-.07)*a
        bar=m(27.,11.8,41.,6.3,4.83,9.92,-.136)*a
        yield 'Absorb'+si,(vec(tri,-.34,sign*1.06,.43)+vec(sling,-.41,sign*.61,-.53)
                           +vec(blade,-.92,sign*.47,1.19)+vec(bar,-.47,sign*.21,.18))
        # Gathering shortens the front of the thigh; push transfers the
        # fullness to the gluteal cap and the caudolateral thigh instead.
        quad=m(-14.8,14.31,35.,6.58,6.66,9.38,.53)*a
        glute=m(-26.36,11.39,49.,10.15,6.92,9.53,-.14)*a
        rump=m(-29.,12.17,42.,7.3,6.07,11.86,.59)*a
        ham=m(-26.61,15.28,34.18,7.09,6.98,10.14,.084)*a
        hollow=m(-12.8,13.2,46.,7.35,4.71,6.8,-.15)*a
        yield 'Fold'+si,(vec(quad,.41,sign*.98,.94)+vec(ham,.35,sign*.24,.47)
                       +vec(glute,.41,-sign*.28,.29)+vec(hollow,.16,-sign*.31,.34))
        yield 'Drive'+si,(vec(glute,-.39,sign*.71,.94)+vec(rump,-.8,sign*.49,-.19)
                        +vec(ham,-.37,sign*.71,.36)+vec(quad,-.26,-sign*.26,-.18))
        calf=m(-24.15,12.86,24.94,5.8,6.03,7.22,-.66)*a
        yield 'Hock'+si,vec(calf,-.52,sign*.66,.37)
    loins=m(-7.,5.86,54.,14.,9.6,9.8,.05)
    tuck=m(-6.,8.,32.87,11.8,9.75,7.3,-.21)
    wings=m(4.,12.9,44.72,14.,6.57,11.65,0.)
    yield 'Round',(vec(loins,-.23,y*.021,1.2)+vec(tuck,.18,-y*.031,1.69)+vec(wings,.43,y*.037,.18))
    yield 'Long',(vec(loins,.32,-y*.028,-.493)+vec(tuck,.19,-y*.013,1.13)+vec(wings,.42,-y*.028,.437))

def offsets(obj,is_socket=False):
    n=len(obj.data.vertices)
    base=np.empty((n,3),'f')
    obj.data.vertices.foreach_get('co',base.ravel())
    p=(base[::4] if is_socket else base)*100.
    return base,p

def correctives(arm,coat,socket):
    names={}
    for chan,k,prop,note in channels():
        b=arm.pose.bones[k]
        b[prop]=0.
        b.id_properties_ui(prop).update(min=0.,max=1.,default=0.,description=note)
        names[chan]='pose.bones["'+k+'"]["'+prop+'"]'
    for obj in (coat,socket):
        if obj is None:continue
        is_socket=obj is socket
        base,p=offsets(obj,is_socket)
        assert obj.data.shape_keys is None
        obj.shape_key_add(name='Base',from_mix=False)
        for name,off in formkeys(p):
            # Offsetting the 3 unit vectors as well prevents a sliding coat.
            # The armature subsequently transforms these frames as one unit.
            if is_socket:off=np.repeat(off,4,axis=0)
            key=obj.shape_key_add(name=name,from_mix=False)
            key.data.foreach_set('co',(base+off*.01).ravel())
            key.value=0.
            d=key.driver_add('value').driver;d.type='AVERAGE'
            v=d.variables.new();v.type='SINGLE_PROP';v.name='tension'
            v.targets[0].id=arm;v.targets[0].data_path=names[name]
            if not is_socket:print('FACET',name,'cm @ 1',np.round(np.linalg.norm(off,axis=1).max(),3))
    arm['Surface']='12 个独立控制。肩胛、上臂、后腿、腰背。曲面与被毛共用形变。'

def envelopes(p):
    return {chan:float(np.clip(p.get(chan,0.),0.,1.)) for chan,_,_,_ in channels()}
