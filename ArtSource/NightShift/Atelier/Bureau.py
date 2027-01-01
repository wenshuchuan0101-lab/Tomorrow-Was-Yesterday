"""Clothing fasteners for the terminal counter and precision parts for the mechanical proxy.
Cuff axis along X. The top clasp is an enamel staff pass, with the same three steps as the desk."""
from pathlib import Path
p=Path(__file__).resolve().parent/'Vessel.py'
exec(compile(p.read_text('utf8'),str(p),'exec'),globals())
dest=base/'Bindings';dest.mkdir(parents=True,exist_ok=True)
saffron='ffc74c';metal='d98f52';leaf='b54252';nacre='fff1bf';gasket='28213e';burg='6d2544'
line='955239'
def bolt(x,y,z,r=.22):
    disc((x,y,z),r,.10,metal,n=12)
    oval((x,y,z+.065),(r*.84,r*.145,.032),line,(0,0,37),n=10,p=.42)
def stepmark(at,s,light):
    for j in range(3):oval(V(at)+V(((j-1)*.68*s,0,0)),(.26*s,(.59+.1*j)*s,.091*s),light,(0,0,9),n=12,p=.29)
def band():
    profile=[(3.12,-1.66),(3.34,-1.76),(3.52,-1.82),(3.68,-1.83),(3.76,-1.76),(3.76,-1.49),(3.67,-1.32),(3.64,1.34),(3.82,1.53),(3.86,1.76),(3.68,1.85),(3.31,1.83),(3.04,1.78),(2.94,1.51),(2.91,-1.48)]
    lathe((0,0,0),profile,lambda j,i:[gasket,metal,saffron,metal,metal,nacre,burg,saffron,saffron,metal,metal,gasket,gasket,gasket,gasket][j],sz=(.87,1,1),tilt=(0,90,0),n=48,closed=True)
    for k in range(12):
        phi=(k+.5)*tau/12
        oval((-.02,3.65*cos(phi),3.17*sin(phi)),(.31,.21,.18),leaf if k%3 else metal,(degrees(phi),0,0),n=12)
    oval((-.1,0,3.09),(2.37,2.86,.73),metal,(0,0,-5),n=28,p=.47)
    oval((-.13,0,3.52),(2.18,2.59,.38),gasket,(0,0,-5),n=28,p=.47)
    oval((-.21,0,3.81),(1.93,2.24,.21),burg,(0,0,-5),n=28,p=.4)
    for s in (-1,1):
        bolt(-1.67,s*1.72,4.04,.17)
    stepmark((-1.24,-.04,4.08),.61,saffron)
    disc((.51,0,4.11),1.39,.36,metal)
    disc((.51,0,4.3),1.24,.35,leaf)
    ring((.51,0,4.57),1.27,.18,nacre)
    disc((.51,0,4.68),1.13,.46,burg)
    oval((.51,0,4.99),(1.01,1.01,.41),leaf)
    export('Pledge')
def upright():
    # Three toothed bands, throat bellows and deployable stamp in one mesh.
    rings=[(0,-1.33),(4.84,-1.33),(5.11,-1.28),(5.11,-.63),(5.49,-.57),(5.66,-.45),(5.66,-.11),(5.54,.03),
           (5.35,.19),(5.22,.35),(5.22,1.69),(5.52,1.82),(5.60,2.16),(5.53,2.45),(4.73,2.46),(4.53,2.68),(0,2.68)]
    rg=[leaf,burg,leaf,gasket,saffron,metal,saffron,line,nacre,burg,metal,nacre,metal,metal,line,gasket]
    lathe((0,0,0),rings,lambda j,i:rg[j],n=52)
    for i in range(30):
        t=tau*(i+.5)/30
        oval((5.23*cos(t),5.23*sin(t),1.17),(.11,.14,.41),metal,(0,0,degrees(t)),n=8,p=.43)
    body=[(0,2.64),(3.77,2.64),(3.97,2.75),(4.11,3.11),(4.16,4.44),(4.15,7.43),(3.97,8.21),(3.66,8.54),(3.28,8.77),(2.94,9.36),(0,9.38)]
    lathe((0,0,0),body,lambda j,i:[gasket,metal,nacre,leaf,'b43552',leaf,'d54d4d',metal,nacre,burg][j],sz=(1.,.88,1.),n=40,powr=.43)
    for i in (-1,1):
        for j in (-1,1):
            oval((i*3.13,j*2.83,5.29),(.29,.24,2.31),metal,(0,0,38*i*j),n=16,p=.51)
    for s in (-1,1):
        # Knurled indicator on either side of the tool. Three enamel bars.
        disc((s*4.09,0,5.74),2.11,.36,metal,(0,90,0),n=28)
        disc((s*4.31,0,5.74),1.73,.19,burg,(0,90,0),n=28)
        for i in range(3):oval((s*4.45,(i-1)*.74,5.59+.21*i),(.12,.26,.77+.17*i),nacre,(0,0,0),n=12,p=.33)
        oval((0,s*3.65,5.47),(1.26,.23,.78),burg,(0,0,-17),n=16,p=.42)
        for j in (-1,0,1):oval((.7*j,s*3.88,5.47),(.17,.15,.47),metal,(0,0,-17),n=10,p=.32)
    for j in range(4):
        r=2.91-.23*j
        oval((0,0,9.52+j*.93),(r,r,.8),leaf if j%2 else burg,n=24,p=.86)
    disc((0,0,12.43),2.84,.66,metal)
    ring((0,0,12.93),2.56,.27,nacre)
    oval((0,0,13.24),(2.74,2.74,1.66),leaf)
    export('ArmatureBell')
band()
upright()
savebook('ProxyPress')
