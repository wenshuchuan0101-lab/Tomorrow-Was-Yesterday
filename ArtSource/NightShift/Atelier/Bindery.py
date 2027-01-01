"""Wrapped forms, paper offcuts, toner cylinders and upright transaction books.
Reused by the physical copy room. +X faces the room from the supply shelf."""
from pathlib import Path
p=Path(__file__).resolve().parent/'Vessel.py'
exec(compile(p.read_text('utf8'),str(p),'exec'),globals())
dest=base/'Bindery';dest.mkdir(parents=True,exist_ok=True)
milk='fff1d9';ivory='f0dcca';shadow='b49c9b';bay='16425e';depth='1e203e';yellow='ffbd33';gilt='d47745';rasp='e23453';teal='00bcc3'
warm='bb5861';tape=[rasp,yellow,teal];carbon=['912545','ab6531','1c7486']
def box(at,d,c,r=.10,n=16,rot0=(0,0,0)):
    oval(at,tuple(v*.5 for v in d),c,rot0,n=n,p=r,h=6)
def ream(i):
    # the last few pages are slightly shifted in their jacket
    body=fade(ivory,teal,i*.056)
    box((0,0,0),(31.2,51.62,8.82),body,.09,24)
    for j in (-1.8,0,2.5):box((15.53,0,j),(.21,49.,.12),shadow)
    for s in (-1,1):
        y=s*19.6
        box((0,y,0),(31.72,8.5,9.26),tape[i],.075,24)
        box((0,y+s*3,0),(31.93,1.14,9.38),carbon[i],.084,16)
        box((15.88,y,0),(.35,4.11,3.81),milk,.27)
        for j in range(i+1):box((16.08,y+.84*(j-i*.5),.09),(.16,.46,2.25),depth,.28,12,(-11,0,0))
    box((15.63,0,0),(.41,29,8.47),carbon[i],.05,24)
    for j in range(3):box((11,1,4.46+j*.12),(6.1,8.73,.21),tape[(i+j)%3],.12,16,(0,0,21*j))
    export('Ream'+str(i))
def row():
    # The bands reveal exactly what the same pressure does to other jobs.
    for j in range(5):
        y=(j-2)*10.83;x=1.41*sin(1.73*j)
        h=30.+2.1*cos(j*3.1)
        n=(j+2)%3
        box((x,y,h*.5),(24.5,9.57,h-.84),milk,.1,16)
        for s in (-1,1):
            box((x,y+s*5.04,h*.5),(25.13,.66,h),carbon[n],.066)
        box((x+12.54,y,h*.5),(1.75,10.66,h),tape[n],.17)
        box((x+13.34,y,h*.65),(.45,7.74,h*.49),cream,.1)
        for k in range(3):box((x+13.55,y,h*.76-1.38*k),(.18,5.34,.57),carbon[n],.11,12)
        for k in range(n+1):box((x+13.55,y+1.3*(k-.5*n),h*.51),(.18,.73,2.91),carbon[n],.11,12,(-13,0,0))
        disc((x+13.51,y,5.7),1.82,.29,depth,(0,90,0),16)
        ring((x+13.72,y,5.7),1.89,.37,brass,(0,90,0),n=16)
        box((x+13.45,y,2.0),(.24,7.4,.76),carbon[n])
    export('Contracts')
def rolls():
    for j in range(6):
        s=j%3
        y=(s-1)*16.51+2*(j//3)
        x=(j//3-.5)*16.3
        h=21.3+6.7*cos(j*2)
        lathe((x,y,0),[(6.1,.28),(7.97,.63),(7.97,h-.6),(7.31,h),(6.1,h),(5.9,h-.41),(5.91,.33)],lambda k,a:[carbon[s],tape[s],tape[s],cream,brown,depth,depth][k],n=28,closed=True)
        for a in [1.,h-2.1]:disc((x,y,a),8.03,1.17,carbon[s],n=28)
        box((x+7.83,y,.5*h),(.83,5.1,6.3),cream,.12)
        for k in range(2):box((x+8.27,y,.5*h+1.53*k),(.17,3.5,.56),depth)
        for a in (0,1):ring((x,y,h+.02),6.46+a*.51,.115,shadow,n=24)
    export('Toner')
def backlog(name,n):
    # Six individually bound packets with a rotating stack of loose top forms.
    for i in range(n):
        az=sin(i*2.51)*3+2.77*cos(i*1.84)
        a=rot((0,0,az))
        h=i*5.3
        q=V((sin(i*2.91)*.97,cos(i*5.7)*1.28,h))
        t=(2*i+i//4)%3
        def b(pt,d,co):box(q+a@V(pt),d,co,.064,16,(0,0,az))
        b((0,0,2.64),(35.,29.34,5.22),[ivory,milk,white][t])
        for j in range(2):b((.23,.19,1.41+j*1.37),(35.22,29.54,.31),shadow)
        b((0,0,.32),(36.3,30.15,.64),carbon[t])
        b((0,.03,4.99),(36.2,30.17,.54),tape[t])
        b((-10.2,0,2.63),(4.16,30.34,5.32),carbon[t])
        b((7.63,0,2.63),(12.47,30.42,5.26),tape[t])
        b((8.51,15.2,2.73),(7.94,.27,3.19),milk)
        for k in range(1+t):b((7.64+k*1.51,15.37,2.74),(.92,.29,2.38),carbon[t])
    export(name)
for i in range(3):ream(i)
row()
rolls()
backlog("Packet",4)
backlog("Deadline",8)
savebook("Triplicate")
