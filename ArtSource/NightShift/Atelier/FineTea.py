from pathlib import Path
p=Path(__file__).resolve().parent/'Vessel.py'
exec(compile(p.read_text('utf8'),str(p),'exec'),globals())
# Three house cups. Their rings and the four o'clock shadows are drawn in the clay.
def cup(k):
    c,d=[(jade,blue),(orange,red),(violet,indigo)][k]
    layers=[(0,-4.6),(2.47,-4.6),(2.65,-4.62),(2.72,-4.2),(3.25,-4.08),(3.56,-3.66),(3.72,-2.01),(3.76,-1.75),(3.83,.13),(3.9,3.21),(3.95,3.6),(3.96,4.18),(3.84,4.41),(3.53,4.4),(3.42,4.22),(3.38,3.57),(3.27,1.7),(3.11,-2.94),(2.8,-3.38),(0,-3.39)]
    col=[d,d,d,cream,c,c,cream,c,cream,cream,d,c,white,cream,c,cream,'e4c493','d1ad79','e4bb8c']
    lathe((0,0,0),layers,lambda j,i:col[j],n=32)
    if k!=2:
        level=1.23-.7*k
        disc((0,0,level),3.28,.18,brown if not k else 'a76635')
        ring((0,0,level+.07),3.19,.081,brass)
        oval((-.9,-1.8,level+.13),(1.2,.16,.037),'d6975b',(0,0,-21),n=10)
    for j in range(8):
        theta=(j*2+1)*pi/8
        x,y=3.8*cos(theta),3.8*sin(theta)
        oval((x,y,1.39),(.26,.56,.53),c if j%2 else d,(0,0,degrees(theta)),12)
    side=[-1.,1.,1.][k];t=[-1.8+i*3.6/24 for i in range(25)]
    tube([(side*(3.92+2.58*cos(u)),.22-.6*cos(u),.29+2.55*sin(u)) for u in t],
        [.5+.12*cos(2*u)+.36*abs(u/1.8)**5 for u in t],d)
    if k==0:
        tube([(1,.74,1.42),(1.3,2.22,3.87),(1.72,3.33,4.6),(1.6,3.86,4.1),(1.59,3.84,1.1)],.033,cream,6)
        oval((1.59,3.92,1.08),(1.03,.084,1.31),sun,(0,0,-20),20,.29)
        oval((1.63,3.99,1.12),(.35,.062,.51),red,(0,0,-20),10)
    export('Cup'+str(k))
for k in range(3):cup(k)
# An enamel vacuum jug. Swept handle, inset lid, pouring lip with dark mouth and enameled pin.
def jug():
    palette0=[indigo,blue,blue,cream,cream,'ffeac7',cream,red,sun,jade,jade,blue,blue,'2e4657']
    lathe((0,0,0),[(0,-11.05),(7.6,-11.05),(8.45,-10.74),(9.07,-9.55),(9.36,-9.01),(9.58,-7.61),(9.56,1.2),(9.47,2.4),(9.37,3.81),(9.3,4.26),(8.8,7.38),(7.77,9.71),(7.62,10.45),(7.62,10.88),(0,10.88)],lambda j,i:palette0[j])
    for i in range(24):
        u=tau*i/24;v=degrees(u)
        oval((9.47*cos(u),9.47*sin(u),-4.17),(.17,.59,2.42),brass if i%6==0 else 'e4bc81',(0,0,v),n=10,p=.56)
    for z,r,c in [(11.04,7.6,sun),(12.1,7.35,jade),(12.87,7.2,blue),(13.05,5.53,blue)]:
        ring((0,0,z),r,.38,c)
    lathe((0,0,0),[(0,11.05),(7.74,11.2),(7.74,12.3),(7.45,12.98),(0,13.19)],blue)
    lathe((0,0,0),[(.02,13.09),(1.76,13.09),(2.35,14.38),(2.39,15.4),(2.09,15.68),(.02,15.69)],red,n=24)
    disc((0,0,15.64),1.78,.21,sun,n=24)
    tube([(7.8,0,7.47),(9.74,0,8.93),(12.27,0,8.83),(13.45,0,8.1),(13.95,0,6.41),(14.4,0,.74),(14.5,0,-2.57),(14.15,0,-3.54),(13.35,0,-4.04),(9.,0,-4.47)],
        [1.7,1.51,1.45,1.43,1.56,1.43,1.36,1.2,1.27,1.33],blue,14)
    tube([(-7.,0,5.26),(-9.85,0,6.3),(-11.37,0,7.71),(-12.8,0,10.14),(-13.72,0,11.22)],[4.,3.3,2.58,1.93,1.94],jade,24)
    ring((-13.72,0,11.22),1.84,.24,sun,(0,-46,0));disc((-13.76,0,11.3),1.65,.13,indigo,(0,-46,0))
    for x,z,c in [(0,7,white),(0,7,orange)]:
        r=1.6 if c==white else 1.35
        oval((x,8.96+(.13 if c!=white else 0),z),(r,.33,r),c,(-11,0,0))
jug();export('Jug')
def tea():
    layers=[(0,-7.38),(8.24,-7.38),(9.14,-6.79),(9.21,-6.19),(9.2,-5.77),(9.17,3.96),(9.14,4.34),(9.59,4.57),(9.68,6.4),(9.27,6.71),(8.98,6.91),(0,6.94)]
    cl=[coal,red,red,sun,'c73b4a',cream,sun,blue,sun,red,brown]
    lathe((0,0,0),layers,lambda j,i:cl[j],(1.12,1.,1.),powr=.25)
    oval((0,9.19,-.6),(6.72,.31,3.7),cream,(0,0,0),n=32,p=.46)
    oval((-2.69,9.53,-.68),(2.29,.09,2.38),sun)
    for j in range(3):
        oval((1.1+j*1.47,9.52,-.57),(1.31,.12,.57),jade if j==1 else blue,(0,-62 if j!=1 else 44,0),18)
    disc((0,0,6.94),7.41,.1,brass);disc((0,0,7.04),6.98,.12,blue)
    oval((0,0,7.32),(1.65,1.65,1.62),sun)
    for i in range(12):
        a=i*pi/6;oval((4.6*cos(a),4.6*sin(a),7.17),(.72,.47,.16),cream if i%2 else mint,(0,0,degrees(a)))
tea();export('Tin')
def tray():
    lathe((0,0,0),[(0,-.83),(10.48,-.83),(11.08,-.67),(11.61,-.22),(11.81,.97),(11.5,1.18),(10.97,.92),(10.49,.48),(0,.49)],lambda j,i:[indigo,blue,blue,blue,cream,cream,indigo,blue][j],(1.825,1.,1.),powr=.218)
tray();export('Tray')
# Confectionery tin is a miniature port beneath the robot. Candy-colored candy shells.
def cradle():
    cl=[coal,blue,blue,blue,cream,jade,cream,red,orange,sun,cream,cream,cream,blue]
    lathe((0,0,0),[(0,0),(8.3,.01),(8.93,.52),(9.13,.9),(8.89,1.35),(8.93,1.79),(8.93,5.98),(8.96,6.23),(9.25,6.55),(9.31,7.66),(9.25,8.29),(8.78,8.79),(8.22,8.91),(7.56,8.48),(0,8.51)],lambda j,i:cl[j],n=48)
    ring((0,0,8.54),6.89,.119,cream)
    for j in range(11):
        t=j*tau/11;v=degrees(t)
        oval((8.87*cos(t),8.87*sin(t),3.98),(.21,.99,.98),sun if j%2==0 else cream,(0,0,v),14)
        for sign in (1,-1):
            q=t+.157*sign
            oval((8.9*cos(q),8.9*sin(q),4.04),(.139,.57,.75),red,(0,0,degrees(q)),10,p=.47)
    for s in (-1,1):
        tube([(2*s,-1,8.64),(3*s,0,8.64),(4*s,1,8.64),(5*s,1.1,8.64)],[.41,.44,.29,.04],white)
    oval((0,-.6,8.59),(2.5,2.2,.14),orange)
cradle();export('SweetDock')
def sweet():
    oval((0,0,0),(1.64,1.13,.97),sun,(0,0,0),n=22,p=.71)
    for i in range(-1,2):
        ring((i*.8,0,.04),1.146 if not i else 1.08,.119,red,tilt=(0,90,0),sz=(.874,1,1))
    for sign in [-1,1]:
        lathe((0,0,0),[(.15,1.38),(.22,1.58),(.32,1.92),(1.25,2.87),(1.06,3.05)],lambda j,i:orange if i%2 else red,(.37,1.,1.),(13*sign,90*sign,0),n=12,soft=False)
sweet();export('Wrapped')
# A tiny bird that distracts the tea-counter clerk. Rigged in UE as head, wings and tail pieces.
def bird():
    def cover(k,j):
        return [cream,cream,cream,sun,orange,orange,orange,blue,blue,blue,indigo][min(10,k)]
    oval((0,0,0),(7.81,4.12,4.41),cover,(0,-21,0),n=32,h=11)
    for sign in [-1,1]:
        tube([(1.,2*sign,-2.21),(1.21,2*sign,-5.7),(2.,2.2*sign,-6.68)],[.37,.29,.21],brass)
        for i in [-1,0,1]:tube([(2.,2.2*sign,-6.66),(3.,2.2*sign+i*.67,-6.67),(3.5,2.2*sign+i*.87,-7.1)],[.24,.17,.065],brass)
    for i in [-1,0,1]:
        oval((-8.1,i*1.04,1.12),(5.47,1.31,.52),blue if i else indigo,(0,12,i*-10))
        oval((-11.92,i*1.69,2.2),(.91,1.19,.39),cream,(0,12,i*-10))
    export('Visitor')
    oval((.18,0,.2),(4.42,4.6,4.32),lambda j,i:(cream if j<4 else sun if j<7 else red if j==7 else blue),n=32,h=12)
    for s in [-1,1]:
        oval((1.91,s*3.24,.3),(2.18,1.35,1.83),indigo,(0,17,s*-39))
        oval((2.31,s*3.52,.31),(1.19,1.14,1.28),'191636')
        oval((2.84,s*4.19,.84),(.41,.43,.41),white,n=12)
        oval((1.19,s*3.9,-1.14),(1.13,.62,.66),'ffc4a7',n=18)
    tube([(3.1,0,-.57),(5.8,0,-.82),(6.82,0,-1.07)],[1.38,.59,.04],brown)
    tube([(3.51,0,-.21),(5.32,0,-.42),(6.84,0,-.79)],[1.24,.72,.043],brass)
    oval((-1.89,.24,3.75),(2.59,1.29,.91),jade,(0,27,0))
    export('Curious')
    for s in [-1,1]:
        oval((-1.86,1.78*s,0),(4.24,2.09,.67),blue,(0,9,-s*14))
        for i in range(5):
            oval((-5.13+i*1.48,(2.+i*.83)*s,0),(4.79-i*.34,1.29,.49),indigo if i<3 else jade,(0,0,-s*(i*10+18)))
            oval((-4.86+i*1.32,(2.12+.98*i)*s,.27),(2.47-i*.21,.85,.48),cream if i==1 else jade if i==2 else blue,(0,0,-s*(i*10+18)))
        export('VisitorL' if s<0 else 'VisitorR')
bird()
savebook()
