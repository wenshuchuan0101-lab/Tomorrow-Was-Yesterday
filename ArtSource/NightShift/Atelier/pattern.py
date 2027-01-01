# Tailored armhole. Each edge shares vertices between sleeve and vest, the same
# bone influences, and a ribbed neck/arm trim follows the opening under load.
ahz=126.48
ahh=6.904
ahx=.684
segmentcount=26
knotz=[row[0] for row in steps(vest,4) if row[0]<ahz-ahh]
knotz+=[ahz-ahh*cos(pi*j/segmentcount) for j in range(segmentcount+1)]
knotz+=[row[0] for row in steps(vest,4) if row[0]>ahz+ahh]
edgepos={1:[], -1:[]}
@lru_cache(None)
def pattern_vertex(z,a):
    x,_,d0,r=curve(vest,z)
    pos=cutknit(V((x+d0*cos(a),r*sin(a),z)),a)
    rim=max(0.,6.88*(hypot(cos(a)/ahx,(z-ahz)/ahh)-1.))
    rib=smooth(rim,1.51,.99)
    if rib>.0:
        pos+=V((cos(a),sin(a),.14))*rib*(.051+.044*sin(140.*atan2((z-ahz)/ahh,cos(a)/ahx)))
    c=vestpaint(pos,a)
    if rib>.0:
        step=atan2((z-ahz)/ahh,cos(a)/ahx)
        c=tonu(c,shade('405260',.988+.067*cos(step*31)+.115*bell(rim,.36,.29)),rib)
    return pt(pos,torso(pos),c,(a/tau,(z-105.82)/30.59))
for s0 in (1,-1):
    for back in (False,True):
        lines=[]
        for z in knotz:
            key=(z-ahz)/ahh
            maxa=acos(ahx*sqrt(max(.0,1-key*key))) if abs(key)<.999999 else pi*.5
            ring=[]
            for j in range(55):
                a=maxa*j/54.
                a%=tau
                if back:a=pi-a
                a=(a*s0)%tau
                if abs(a-tau)<.000001:a=0.
                ring.append(pattern_vertex(round(z,7),round(a,7)))
            lines.append(ring)
            if abs(key)<1.0000001 and (not back or abs(key)<.999999):
                edgepos[s0].append(ring[-1])
        sheet(lines,'Knit',inv=(s0<0)!=back)
    initial=edgepos[s0]
    edgepos[s0]=initial[:segmentcount+1]+initial[segmentcount+1:][::-1]
    assert len(set(edgepos[s0]))==2*segmentcount
    assert P[edgepos[s0][segmentcount]][2]>133.2

