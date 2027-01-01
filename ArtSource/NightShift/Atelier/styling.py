# Four coworkers share the deformation reference, never face props in the socket area of the inner version.
hair,light,dyed={'Yao':('231e2b','543743','ba633e'),'Man':('76372b','c7643e','f9b134'),'Yu':('473b42','99878a','78b4ab'),'Yan':('26202d','51455a','456071')}[subject]
for i in range(parts['bob'],len(C)):
    C[i]=tuple(tonu(hair,light,.15+1.28*sum(C[i])/3))
# Back sweep and small flyaways.
for s in (-1,1):
    for j in range(6):
        a=1.32+.315*j;sn,co=sin(a),cos(a)
        nape=dict(Yao=141.6,Man=148.2,Yu=149.2,Yan=149.9)[subject]
        xend=dict(Yao=-9.6,Man=-7.,Yu=-9.,Yan=-5.3)[subject]
        yend=4.7*sn*s
        w=1. if subject!='Man' else 1.08
        lock([(3*co-.8,s*3*sn,165.46),(8.8*co-.66,s*9.1*sn,161.06),
              (10.1*co-1,s*9.34*sn,156.15),(10.75*co-1.42,s*9.12*sn,152.43),
              (xend+co*3,s*sn*7.44,nape+2.31),(xend+co*3.36,yend,nape+.55*cos(j+s))],
              [.67,2.58,2.64,2.69,2.25,.067],[.33,1.49*w,1.66*w,1.51,1.07,.02],
              hair,light,'bob.back' if j>1 else on('bob',s),(co,s*sn,.1),s*.24)
    lock([(6.,s*5.8,162.16),(6.9,s*7.32,158.11),(5.4,8.3*s,154.75),(3.5,s*8.1,151.12)],
             [.47,1.51,.93,.015],[.28,.97,.65,.009],hair,light)
if subject=='Yao':
    # Long half-up hair with rolled ends, tied at the nape with a folded swallow.
    for side in (-1,1):
        for j in range(4):
            x=-8.-1.6*j
            lock([(x+5,side*5,161.6),(x,side*(7.1-j*1.4),155.5),(x-.3,side*(5.3-j),146.8),
                  (x-.8,side*(4.3-.85*j),139.6),(x-2.2,side*(5.2-.88*j),132.8),(x-2.3,side*(7.26-j),128.+2*j)],
                 [.5,2.66,3.04,3.38,2.19,.074],[.3,1.94,1.44,1.43,.73,.026],hair,light,'bob.back',(-1,side*.3,0),side*.7)
        lock([(5.8,-1.28,164.93),(7.68,1.97*side-.64,163.54),(9.48,4.85*side-.63,160.42),
              (8.18,7.58*side,157.4),(6.11,9.44*side,155.69),(1.25,10*side,154.11)],
             [.37,2.31,2.7,2.23,1.94,.017],[.21,1.52,1.56,1.03,.66,.019],hair,light,on('bob',side),(1,.12*side,0),side*.4)
        lock([(5.8,7.27*side,159.8),(6.02,7.82*side,154.96),(5.2,7.39*side,150.61),
              (4.96,7.57*side,146.14),(5.8,8.46*side,144.15),(6.9,8.1*side,142.74)],
             [.35,1.12,.99,.84,.57,.035],[.23,.67,.6,.49,.29,.01],hair,light,on('bob',side),(1,0,0),side*.63)
    block((-11,0,145),(3.25,7.49,1.97),'bob.back','cc5943','Knit',expn=.63)
    # Hair fastener repeats the paper swallow in the ticket and in the flight.
    for s in (-1,1):
        panel([(8.32,7.75,157.3),(7.66,8.17+1.84*s,158.1+1.45*s),(7.86,8.31+2.4*s,159.3+.26*s)],'head','f8c16d','Brass',.2)
    ball((8.08,8.31,158.04),(.5,.43,.38),'head','fef0be','Brass')
elif subject=='Man':
    # Small bunches and a saffron hair tie.
    for s in (-1,1):
        ball((-7.47,s*8.26,160.51),(5.25,4.83,5.4),on('bob',s),hair,'Tresses',28,18)
        for j in range(7):
            a=tau*j/7
            lock([(-6,8*s,159.),(-8,10*s,163.),(-11,8.4*s+3.13*sin(a),161.58+3*cos(a)),
                  (-12.9,7.4*s+3.64*sin(a),161.3+3.13*cos(a)),(-10.2,7.4*s,158.2)],
                 [.26,1.52,2.15,1.9,.12],[.12,1.33,1.41,1.2,.09],hair,light,on('bob',s),(0,0,1),.5)
        ball((-4.8,s*8.65,159.5),(1.89,2.74,2.93),'head',dyed,'Knit')
        cord([(-4.68,10*s,159.),(-4.12,12.2*s,157.),(-4.5,11.15*s,153.5)],.51,'head','ffb63e','Textile')
    for j in range(8):
        y=(j-3.5)*2.04
        x=sqrt(max(0,1-(y/9.3)**2))
        lock([(3.55,y*.36,165.12),(7.01*x,y*.85,163.51),(10.04*x,y,160.77),(10.2*x,y,158.65),(10.7*x,y-.41,157.12+sin(j*1.7)*.96)],
             [.26,1.69,1.65,1.25,.02],[.32,1.43,1.48,.68,.035],hair,light,None,(1.,0,.11),.18)
    if not blind:
        for s in (-1,1):
            for j in range(4):
                ball(facepoint(s*(3.26+.58*j),150.46+.39*sin(3.7*j),.043),(.049,.11,.101),'head','bd6b4a','Skin',8,4)
elif subject=='Yu':
    ball((-10.18,0,158.72),(6.3,6.84,6.66),'bob.back',hair,'Tresses',32,19)
    for j in range(5):
        y=(j-2)*1.98
        lock([(5.64,y*.45+2,164.98),(8.1,y*.66-1.61,163.41),
              (7.8,y*.61-4,160.69),(6.04,y*.41-7,158.22),(1.43,y*.33-9.74,155.5)],
              [.1,2.6,2.9,2.03,.11],[.19,1.31,1.6,1.34,.11],hair,'aea3a0',None,(1,-.1,.14),.44)
    ball((-.51,0,165.79),(10.77,10.59,4.77),'head','397779','Knit',39,18,expn=.73)
    ball((7.5,0,163.09),(6.53,10.24,.77),'head','aed9c6','Textile',34,11,Matrix.Rotation(-.12,3,'Y'),.61)
    for s in (-1,1):block((2.4,s*10.,165.2),(5.59,.38,.53),'head','b9e5ca','Textile')
    for s in (-1,1):
        cord([facepoint(s*p,z,.056) for p,z in [(3.6,148.25),(4.7,147.1),(5.04,146.2)]],.047,'head','b56a52','Skin')
else:
    for i in range(8):
        u=(i-3.5)/3.9
        lock([(8.3-abs(u)*2,7.13*u,158.2+1.12*u),(9.64-3.41*u*u,6.82*u,161.37),
              (7.62-2.8*u*u,6.37*u+1.16,165.26),(1.51,7.5*u+1.71,166.31),(-6.4,5.7*u,163.7),(-9.4,5*u,156.4)],
            [.22,1.42,1.94,1.94,1.02,.03],[.18,1.04,1.93,1.48,1.16,.27],hair,light,None,(0,0,1),.12)
    if not blind:
        for s in (-1,1):
            loop=[(11.26-.97*powr(cos(tau*i/68),.78),s*(4.57+3.91*powr(cos(tau*i/68),.68)),153.1+2.45*powr(sin(tau*i/68),.78)) for i in range(68)]
            tube(loop,.164,'head','332837','Hide',9,axis=X,close=True)
            cord([(10.31,s*8.39,153.53),(9.15,s*8.67,153.44),(1.,s*9.1,154.)],.17,'head','664452','Hide')
        cord([(12.,-1.,153.34),(12.38,0,153.76),(12.,1.,153.34)],.184,'head','53313b','Brass')
    # Broad mature jaw, subtle smile lines.
    for s in (-1,1):
        cord([facepoint(s*p,z,.06) for p,z in [(3.26,148.22),(4.31,147.38),(4.7,145.94)]],.052,'head','b57256','Skin')
