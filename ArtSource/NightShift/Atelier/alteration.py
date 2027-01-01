# Cut each uniform over the same pattern and then change the grade and proportions.
palette2={
 'Yao':('42465c','fff3d9','393745','ed9953'),
 'Man':('b65a45','ffebc7','424b67','fcc762'),
 'Yan':('39394d','adbed2','323146','a5534d'),
 'Yu': ('257675','acdfcf','394961','e38955')
}
knit,cotton,trouser,trim=palette2[subject]
def alter():
    bound=list(parts.items())+[('full',len(P))]
    for (name,start),(_,end) in zip(bound,bound[1:]):
        for j in range(start,end):
            c=V(C[j]);x,y,z=P[j]
            brightness=sum(c)/3
            if name in ['head','eyes','lips','bob']:
                grade={'Yao':.979,'Man':1.027,'Yan':1.047,'Yu':1.075}[subject]
                jawfactor={'Yao':-.055,'Man':.032,'Yan':.112,'Yu':.068}[subject]
                y=y*(grade+jawfactor*bell(z,146.3,4.2))
                if subject=='Yan':
                    if name=='head' and z<152 and z>143.:c=tonu(c,'77636a',.26*bell(z,144.5,1.74))
                    x+=.32*bell(z,149.4,1.52)*bell(y,0,1.33)
                if name in ('eyes','head','lips'):
                    if subject=='Yu':c=c*V((.921,.818,.781))
                    elif subject=='Yan':c=c*V((.931,.854,.789))
                    elif subject=='Yao':c=c*V((1.,1.,1.018))
                if subject=='Man':
                    z=153+(z-153)*.966
                elif subject=='Yao':
                    x+=.12*bell(z,146.1,2.4)*bell(y,0,4.3)
                elif subject=='Yu':
                    z-=.58*bell(z,144,5.1)
            elif name=='vest':
                c=shade(knit,.25+2.01*brightness)
                if subject=='Yu' and abs(z-112.6)<.81:c=col('e2c680')
            elif name=='oxford' or name.startswith(('cap','cuff','sleeves')):
                c=shade(cotton,brightness*1.116)
                if name.startswith('cuff') and subject=='Yu' and z<102.:c=col('2a8c8c')
            elif name=='pants' and z>15.5 and z<102.:
                c=shade(trouser,.083+brightness*3.09)
            elif name=='badge':
                if c.x>.53 and c.y<.48:c=col(trim)
            elif (subject in ('Yu','Yan')):c=c*V((.92,.835,.779))
            if (subject in ('Yan','Yu')):
                w0=bell(z,114,21.)*smooth(abs(y),24,14)
                x*=1.+(.107 if subject=='Yan' else .173)*w0
                y*=1.+(.115 if subject=='Yan' else .084)*w0
            if subject=='Yan' and name in ('vest','badge'):x-=.42*bell(z,121,5.34)*smooth(x,0.,6.)
            C[j]=tuple(limit(v) for v in c);P[j]=(x,y,z)
alter()
part('insignia')
if subject=='Yan':
    cord([(vf(0,132,2.11),0,132),(vf(0,129,1.71),0,129),(vf(0,124,1.33),0,124),(vf(0,121,1.41),0,121)],[(1.2,1.61),(.92,1.05),(.7,1.18),(.07,.06)],lambda p,u,a:torso(p),'913b50','Knit',11,sub=1)
    block((vf(0,132,2.21),0,132),(.77,1.43,1.08),'chest','733043','Knit',expn=.45)
    for s in (-1,1):
        seam([(s*10.5,131,.97),(s*10.5,124,1.17),(s*8.58,116,1.7),(s*8.22,110,1.28)],.11,'ab8c6b')
if subject=='Yao':
    seam([(-9.8,132,.72),(-6.31,127,.52),(-1.31,121.4,.42),(-.08,120.64,.54),(5.7,126.38,.55),(9.7,132,.73)],.147,'e0ae72')
    for i in range(3):
        ball((vf(-8.8+i*.39,123.3-i*1.31,.74),-8.8+i*.39,123.3-i*1.31),(.18,.52,.52),'chest','e6ba80','Brass')
if subject=='Man':
    for i in range(5):
        a=tau*i/5
        ball((vf(-6.9,126.4,.82),-6.9+.78*cos(a),126.4+.78*sin(a)),(.43,.47,.47),'chest','ffcb61','Cotton')
    ball((vf(-6.9,126.4,1.06),-6.9,126.4),(.53,.53,.53),'chest','fef3bf','Textile')
if subject=='Yu':
    block((10.36,0,111.97),(.4,7.2,4.28),'spine.01','305968','Cotton',expn=.29)
    block((10.85,0,115.56),(.34,7.11,.54),'spine.01','ffce86','Textile',expn=.26)
    for i in range(3):
        block((10.54,-3.26+i*1.41,117.75),(.34,.47,1.66),'spine.01','efdabc','Textile',expn=.36)
