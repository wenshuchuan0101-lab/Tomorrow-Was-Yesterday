"""The authorization press. Eight internal post slots close on the employee cards.
Coordinates in centimetres. +X out of the wall. In the UE set the press faces south.
Build in Blender with: blender -b --factory-startup -P registry.py
"""
from pathlib import Path
a=Path(__file__).resolve().parent/'atelier.py'
exec(compile(a.read_text(encoding='utf8'),str(a),'exec'),globals())
run('binding')
dest=here.parent/'Registry'
run('deliver')
reset()
# Each slot has a key, a soft controllable catch and a separately weighted ID.
families=['ed6653','d94058','e45362','c94051','ee7057','e15269','dd604e','ec554c']
def ang(i):return tau*(i+.5)/8
def basis(i):return RX(degrees(ang(i))).to_3x3()
def pos(i,x,y,z):return basis(i)@V((x,y,z))
def name(g,i):return f'{g}_{i+1:02d}'
def ring(x,r,rx,ry,h,group='core',u=72,n=9):
    def fn(s,t):
        a=tau*s;b=tau*t
        return V((x+rx*sin(b),cos(a)*(r+ry*cos(b)),sin(a)*(r+ry*cos(b)))),group,h
    rows=[]
    for j in range(n):
        rows.append([pt(*fn(i/u,j/n),(i/u,j/n)) for i in range(u)])
    rows.append(rows[0]);sheet(rows,'Brass',True)
def capsule(x,r,w,h,group='core',n=40):
    ball((x,0,0),(w,r,r),group,h,'Hide',n,18,None,.98)
def gloss(ps,q,g,h):
    cord(ps,lambda t:q*(.12+.88*sin(pi*t)**.47),g,h,'Textile',8,4,Z)
# Deep tissue, file folders nestled into gills.
capsule(-1,77,12,'49203e','root',60)
capsule(0,64,18,'862046')
ring(5,74,4.3,6.,'702947','root')
ring(11,65,5.3,5.7,'a23247')
for i in range(8):
    a=ang(i)
    v=basis(i)
    def pt0(x,y,z):return v@V((x,y,z))
    def pillow(c,r,g,h,expo=.84,spin=0,n=19,m=13):
        ball(pt0(*c),r,g,h,'Textile',n,m,v@RY(spin).to_3x3(),expo)
    def draw(nodes,r0,g,h,seg=9):
        cord([pt0(*p0) for p0 in nodes],r0,g,h,'Textile',seg,3,X)
    case=name('case',i);slot=name('slot',i);card=name('card',i);key=name('key',i)
    sector=RX(degrees(ang(i)+tau/16)).to_3x3()
    def border(t):return sector@V(t)
    # An uninterrupted loop with paired muscle ropes down to the brass register.
    ns=[(16.,0.,28.),(22.,0.,40.),(12.,0.,60.),(8.,0.,73.),(14.,0.,82.),(11.,0.,88.),(-7.,0.,91.)]
    cord([border(p0) for p0 in ns],5.8,'core','76203e','Hide',9,3,X)
    cord([border((p0[0]+5.,1.1,p0[2])) for p0 in ns],1.43,'core','ea5954','Textile',7,3,X)
    for k in range(4):
        p=border((19.4,-.17,38+6.5*k))
        ball(p,(6,6.6,4.7),'core',['b54251','d2435b','912048','d44549'][k],'Textile',12,7,sector)
    # Scalloped lip and the accordion signature slot beneath it.
    def lobe(u,t):
        a=u*tau
        x,l,d,h=curve([(0,8,28,5,4),(.19,17,41,14,11),(.42,19,57,19,13),(.7,12,74,24,14),(.92,8,83,15,9),(1,9,86,1,2)],t)
        p=pt0(x+h*cos(a),d*sin(a),l-6*t*sin(a)**2)
        w=blend('core',case,smooth(t,.015,.44))
        tint=tonu('601f45',families[i],smooth(cos(a),-.39,.6))
        tint=tonu(tint,'ff9966',smooth(t,.7,1)*.86)
        return p,w,tint
    surf(lobe,22,20,'Textile',True,caps=True)
    for s in (-1,1):
        draw([(22,s*3,30),(26,s*10,41),(22,s*17,58),(17,s*21,70),(12,s*13,81),(13,s*5,84)],
             lambda t:.34+2.35*sin(pi*t)**.42,case,'ff9b69',8)
        draw([(20,s*11,45),(22,s*14,55),(20,s*18,66),(16,s*17,72)],lambda t:.15+.89*sin(pi*t),case,'ffcea0',6)
        for k in range(4):
            pillow((24-.9*k,s*(14.2+.89*k),57+3.84*k),(1.42,3.4,.66),case,'ffb980',.64,2,11,6)
    pillow((27,0,57),(3.6,14.7,15.6),case,'641737',.52)
    pillow((30,0,57),(2,12.2,14.8),case,'30152c',.5)
    # Off-white employee record, punched tabs. Vary the marks across the eight desks.
    pillow((31.2,0,61),(.89,9.2,14.91),card,'f4bb86',.19)
    pillow((31.9,0,62),(.8,9.1,14.83),card,'ffdfb2',.19)
    pillow((32.8,0,73),(.34,8.91,2.08),card,'8aa9b1' if i%2 else 'd8493b',.23,0,13,8)
    pillow((33.4,4,67),(.46,2.31,2.38),card,'442937',.99,0,11,8)
    pillow((33.4,4,63.9),(.47,3.35,1.46),card,'4a3645',.6,0,11,7)
    for k in range(3):
        pillow((33.,-3.2,68.-k*2.21),(.34,3.6-.31*((i+k)%3),.41),card,'71444e',.26,0,11,6)
        if (i+1)&(1<<k):pillow((33.4,-6.43+2.45*k,73),(.23,.66,1.15),card,'fff0c0',.3,0,9,5)
    pillow((30,0,48),(7,16.2,7.36),slot,'bd3f56',.69,0,19,12)
    pillow((33,0,50),(6.2,14.8,5.41),slot,'ec6763',.66,0,19,10)
    draw([(34,-15,49),(39,-10,50),(39.45,0,49),(39,10,50),(34,15,49)],1.1,slot,'ffb275')
    for j in range(3):
        pillow((36,-7.4+j*7.4,53.1),(2.3,2.24,3.22),slot,'ffe6bc',.61,-8,11,7)
    # The soft armature has a brass key. Key angles are readable on silhouette.
    pillow((26,0,37),(5,7.5,12.05),key,'7b243e',.73,-12)
    pillow((30,0,38),(4.97,5.86,9.37),key,'d67b49',.57,-12)
    pillow((35,0,37.5),(2.59,4.32,6.68),key,'edaf66',.47,-14,16,9)
    pillow((37,0,36.),(2.19,2.56,3.61),key,'ffdfa4',.89,0,13,7)
# Central rotary seal. The same 8 panes are printed on the façade.
capsule(29,35,5.06,'53183e','crown')
ring(29,32,4.14,3.65,'902346','crown')
ring(34,30,1.2,1.3,'ffc27a','crown')
for j in range(32):
    a=tau*j/32
    mat=RX(-degrees(a)).to_3x3()
    ball(mat@V((36.,0,29.13)),(1.8,.94,2.58 if j%4==0 else 1.49),'crown','ffd27e' if j%4==0 else 'a75d4e','Brass',9,6,mat,.38)
capsule(37.,27.65,7.36,'892139','platen')
ring(40,23.5,5.6,3.26,'ea5743','platen')
ring(42,21.6,4.3,1.22,'ff9564','platen')
capsule(43,20,3.5,'501733','platen')
for i in (-1,1):
    for j in range(4):
        z=6.21*(j-1.5)
        m=RY(-z*.46).to_3x3()
        block((46.-abs(z)*.054,i*5.5,z),(1.37,4.26,2.16),'platen','ffb55d' if j%2 else 'ffc882','Brass',m,.3)
    block((46.,i*12.,0),(1.,.65,12.9),'platen','ff8862','Brass')
ring(46,17,.4,.56,'f79e64','platen')
staff=objmesh('SK_Registry')
rig=mkarm('OfficeRegistry')
bn('root',(0,0,0),(3.,0,0));bn('core',(2,0,0),(17,0,0),'root')
bn('crown',(15,0,0),(33,0,0),'core')
bn('platen',(27,0,0),(47.,0,0),'crown')
for i in range(8):
    def limb(n,a,b,par):
        bn(name(n,i),pos(i,*a),pos(i,*b),par if par=='core' else name(par,i))
    limb('case',(8,0,31),(14,0,65),'core')
    limb('card',(31,0,47),(32,0,77),'case')
    limb('slot',(26,0,42),(32,0,55),'case')
    limb('key',(19,0,29),(32,0,39),'core')
finishrig([staff])

def beat(i,resting=False):
    d={'root':I4}
    def spin(n,yaw,pitch,roll,x=0):
        d[n]=d[parent[n]]@T(V((x,0,0)))@pivot(bind[n],axes(yaw,pitch,roll))
    v=i/30.
    a=v*tau
    # All eight sectors pull in sequence. A platen strike every second.
    stop=smooth(v,.12,1.5) if resting else 0
    strike=(.5+.5*cos(a))**5
    spin('core',0,0,2.67*sin(a*.25)*(1-stop),1.94*sin(a-.28)*(1-stop)-1.41*stop)
    spin('crown',0,0,8.2*sin(a*.25)*(1-stop)+stop*18.,x=2.*strike*(1-stop))
    spin('platen',0,0,3.2*sin(a)*(1-stop),x=-4.52+6*strike*(1-stop)-2*stop)
    for j in range(8):
        c='case_'+str(j+1).zfill(2)
        phase=a*.25-j*pi/4
        lift=(.5+.5*cos(phase))**6
        slack=smooth(v,j*.21+.05,j*.21+1.69) if resting else 0
        press=(.5+.5*cos(a+.38))**3*(1.-slack)
        delta=pos(j,0,0,(3.5*lift+sin(phase)*1.5)*(1-slack)+slack*3)
        axis=RX(degrees(ang(j)));back=axis.inverted()
        def rocker(n,r,t,y,x,k=0):
            n=name(n,j)
            local=axis@axes(r,t,y)@back
            d[n]=d[parent[n]]@T(pos(j,x,0,k))@pivot(bind[n],local)
        rocker('case',0,(4.18*sin(phase)+2.34*press)*(1-slack)-4*slack,0,press*1.49,delta.length)
        rocker('key',0,9.26*press-26*slack,1.3*lift,3.41*press-5.98*slack)
        rocker('slot',0,9.81*press+2.34*lift-24*slack,0,.97*sin(phase)-.51*slack)
        rocker('card',0,1.76*sin(phase)*(1-slack)+14*slack,0,0,2.96*lift-1.78*press+12.3*slack)
    return d
run1=newclip('Pressure',120,lambda i:beat(i),True)
run2=newclip('Disengage',118,lambda i:beat(i,True))
ship('SK_Registry',staff)
ship('AN_Pressure',clip=run1)
ship('AN_Disengage',clip=run2)
save_source(dest/'Timekeeper.blend',run1,staff,focus=(20,0,0),span=232)
