"""Comet, a three-roller forms duplicator. Original office set dressing in cm.
The perforated, printed strips are generated in the game, not part of the mask."""
from pathlib import Path
p=Path(__file__).resolve().parent/'Vessel.py'
exec(compile(p.read_text('utf8'),str(p),'exec'),globals())
dest=base/'CopyWorks';dest.mkdir(parents=True,exist_ok=True)
milk='fff1d9';ivory='f0dcca';shadow='b49c9b';bay='16425e';depth='1e203e';yellow='ffbd33';gilt='d47745';rasp='e23453';teal='00bcc3'
over='af4c46';tape=[rasp,yellow,teal];carbon=['912545','ab6531','1c7486']
def box(at,d,c,r=.1,n=24,rot0=(0,0,0)):
    oval(at,tuple(v*.5 for v in d),c,rot0,n=n,p=r,h=8)
def rim(x,y,z,r,co,face=True):
    for i in range(2):
        disc((x,y+i*.17,z),r*(1-i*.35),.25,[depth,co][i],(90,0,0),n=16)
    box((x,y+.35,z),(1.01*r,.12,r*.17),cream,.42,12,rot0=(0,32,0))
def three(at,scale,c):
    x,y,z=at
    for i in [-1,0,1]:box((x+.84*i*scale,y,z+.23*i*scale),(.57*scale,.26*scale,1.85*scale),c,.16,12,(0,9,0))
def copier():
    # Recessed casters. Sides and cartridge rails are not symmetric.
    box((0,0,7),(81,69,6.8),depth,.18)
    for s in (-1,1):
        for a in (-1,1):
            disc((35*s,a*28,3.28),3.21,4.6,depth,(90,0,0),24)
            disc((35*s,a*30.32,3.28),1.57,.41,shadow,(90,0,0),16)
        for y in [-26,19]:
            box((s*40.74,y,43),(1.91,5.1,59),bay,.27)
        box((s*41.3,2,58),(1.37,33.,17.),shadow)
        for j in range(6):
            box((s*41.92,1,53.15+1.82*j),(1,29.,.73),depth,.21,12)
    box((0,0,43),(83,69,71),ivory,.11,32)
    box((2,33.63,44),(69,5,66),bay,.17)
    for j in range(3):
        z=21+21*j
        box((1.21,35.21,z),(65.17,4.68,19.83),milk,.12)
        box((1.23,37.21,z+2),(28,2.36,6.7),shadow,.34)
        box((1.23,37.71,z+2.32),(26,2.39,5.3),depth,.35)
        box((1.23,38.66,z+4.58),(26.94,2.25,2.24),bay,.48)
        box((24,37.61,z),(10.44,.79,7.17),bay,.21)
        box((24.65,38.06,z),(8.23,.52,5.25),tape[j],.21)
        for i in range(1+j):box((22.1+i*1.9,38.49,z),(1.,.45,3.3),depth,.27,12)
    for z in range(24,66,5):box((-37,35.52,z),(3.5,1.17,2.2),bay,.36,12)
    # Output gutter with rollers and a fan of staggered pages.
    box((0,-1,80.1),(86,72,7),bay,.19)
    box((0,-18.,91),(83,36,20),depth,.22)
    for i in range(6):
        box((.56*i,16+i*4.29,84.42+.28*i),(35.,48.,.27),[white,milk,cream][i%3],.054,24,(1,0,i*.43))
        box((-11.,38+i*4.29,84.93+.28*i),(6.,1.8,.16),tape[i%3],.21)
    for x in [-36.,36.]:
        box((x,4.,94),(13,61,26),ivory,.19)
        box((x,34.86,96),(9.8,2.7,18.2),bay,.3)
        for j in range(4):
            oval((x,36.06,90+j*3.83),(2.17,.72,.55),tape[j%3] if x>0 else shadow,n=12,p=.32)
    for j in range(5):
        x=-21+j*10.5
        disc((x,4.2,92),3.1,4.5,shadow,(0,90,0),18)
        ring((x,4.2,92),3.11,.72,coal,(0,90,0),n=18)
    # Scanner shroud and a piano-like control desk.
    box((0,0,104),(87,74,9.12),bay,.16)
    box((0,-1.,109.2),(86,73,4),milk,.17)
    box((0,-2.,112.2),(81.,69.,3.3),depth,.18)
    box((0,-3.,114.81),(82,67.,4.5),ivory,.17)
    box((0,6.83,117.2),(66,39.8,1.42),bay,.19)
    box((0,6.55,118),(63.19,36.58,.99),depth,.18)
    # Galvanised rear outlets, matching the three valves in the dark room.
    box((0,-25.,118.54),(84,20,9.7),bay,.2)
    for j in range(3):
        x=(j-1)*27
        box((x,-23,122.16),(26.77,17.5,6.52),cream,.23)
        box((x,-22.65,125.24),(24.73,6.74,1.47),depth,.31)
        for s in (-1,1):
            box((x+s*11.62,-22,125.41),(2.1,14.6,2.7),tape[j],.22)
            box((x+s*11.79,-21.7,128.61),(1.31,11.75,6.65),carbon[j],.3)
        disc((x,-25.02,125.96),2.11,20.7,shadow,(0,90,0),22)
    box((0,36.,108.43),(64,11,14.57),depth,.21)
    for s in [-1,1]:
        box((30.1*s,39.2,108.),(3.94,6.,12.6),bay,.34)
        rim(30.1*s,42.28,104.,.77,brass)
    for i in range(3):
        for j in range(3):
            box((9.1+i*3.54,42.4,104.6+j*3.6),(2.71,2.1,2.67),ivory,.3,12)
    box((22,42.8,110.1),(7.2,4.37,8.76),jade,.45)
    box((22,44.83,110.1),(4.2,.66,4.32),mint,.34)
    box((-10,41.55,109),(32.,1.49,11.95),bay,.18)
    box((-10,42.4,109),(30.67,.85,10.78),depth,.18)
    three((0,34.69,118),1.1,gilt)
    for s in (-1,1):
        for j in range(3):
            x=33.*s
            disc((x,-4.+j*8,117.52),1.79,.78,carbon[j],n=18)
            disc((x,-4.+j*8,118.17),1.47,.96,tape[j],n=18)
    for i in range(4):box((35.5,-24.+i*5,75.4),(7.7,3.17,1.81),mint,.28,12)
    export('Comet')
def gear():
    # One moving wheel; crossed punched slots and needle indicator.
    gearface=[(0,-1.42),(2.31,-1.42),(2.54,-1.01),(6.81,-.84),(7.4,-1.28),(8.1,-1.28),(8.3,-1.05),(8.3,1.08),(7.82,1.38),(7.41,1.38),(6.7,.69),(2.8,.69),(2.2,1.1),(0,1.1)]
    palette0=[depth,over,brass,yellow,brass,milk,bay,brass,milk,over,gilt,over,depth]
    lathe((0,0,0),gearface,lambda a,k:palette0[a],n=36)
    for j in range(12):
        t=tau*j/12.
        a=degrees(t)
        x,y=cos(t),sin(t)
        box((x*8.69,y*8.69,0),(2.63,2.49,2.07),bay,.31,12,(0,0,a))
        if j%2==0:
            for s in (-1,1):oval((x*4.64,y*4.64,.98*s),(1.7,.83,.17),depth,(0,0,a),n=12,p=.6)
    disc((0,0,0),2.1,4.75,brass,n=18)
    for s in [-1,1]:
        box((0,0,2.44*s),(2.8,.69,.34),depth,.2,12,(0,0,41))
        box((0,6.91,s*1.54),(1.68,2.21,.31),cream,.21,12)
    export('Teeth')
def pad():
    # An accordion-folded, untrimmed stack. Readable paper edges on both sides.
    for i in range(17):
        z=-2.49+.308*i
        paper0=fade(cream,milk,random.random())
        box((random.uniform(-.31,.31),0,z),(28.1,20.87,.37),paper0 if i not in (4,9) else 'dba583',.051,16,rot0=(0,0,random.uniform(-2.,2.)))
        if i%2==0:
            box((13.52 if i%4 else -13.52,0,z+.17),(1.17,20.9,.56),shadow,.21,16)
    box((0,-2,2.59),(28.9,4.54,.32),over,.11)
    export('FoldedStack')
copier()
gear()
pad()
savebook('CarbonPress')
