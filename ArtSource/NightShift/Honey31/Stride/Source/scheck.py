from pathlib import Path
import sys
src=Path(__file__).resolve().parent
sys.path.insert(0,str(src))
from analyse import *
def sample(t):
    x=steps(t,'bound')
    b=solve(x)
    pp=[b[k][0] for k in ('Pelvis','Chest','Neck','Head','Nose')] if 'Nose' in b else [b[k][0] for k in ('Pelvis','Chest','Neck','Head')]
    stretch=[length(b[key][0]-origin(key,b)) for key in ('HindUpper.L','HindUpper.R','ForeScapula.L','ForeScapula.R')]
    def fmt(q):return ' '.join(str(int(round(i))).rjust(2) for i in q)
    return ('%4.1f '%t)+fmt(p[2] for p in pp)+'  |  '+fmt(stretch)+' | '+' '.join(fmt(x[k][0][::2])+';' for k in feet)
if __name__=='__main__':
    for name,d,fn,speed in [('trot',16,lambda t:steps(t,'trot'),76/16),('bound',14,lambda t:steps(t,'bound'),160/14)]:
        print('DYNAMICS',name)
        evaluate(fn,d,speed)
        track=[]
        for t in np.arange(0,d,.125):
            x=fn(t);b=solve(x)
            toes=np.array([b[k][0] for k in ('ForeToe.L','ForeToe.R','HindToe.L','HindToe.R')])
            track.append(dict(zip(['kneeL','kneeR','feetL','feetR'],(length(b['HindUpper.L'][0]-origin('HindUpper.L',b)),length(b['HindUpper.R'][0]-origin('HindUpper.R',b)),length(toes[0]-toes[2]),length(toes[1]-toes[3])))))
        for k in track[0]:
            x=np.array([p[k] for p in track])
            print(k,round(x.min(),2),x.argmin()/8,round(x.max(),2),x.argmax()/8)
    print('time  Hip/Ch/Nk/Hd  |  HL HR FL FR | fore x/z hind x/z')
    for t in np.arange(0,14,.5 if 'sub' in sys.argv else 1):print(sample(t))
    for t in range(354):_q=solve(roll(t))
    print('End')

def crowd(b):
    def get(si,k,v):
        return vector_at(k+si,b,comp(k+si)+v)
    def centres(si,key):
        fore=key=='Fore'
        return np.array([get(si,key+k,v) for k,v in [
            ('Toe',(3.,.0,-.5)),('Paw',(1.,.0,-1.8 if fore else -.32)),('Arm' if fore else 'Hock',(3.6 if fore else 1.1,.0,-12.8 if fore else -4.5))]])
    zones={'f'+s:centres(s,'Fore') for s in ('.L','.R')}
    zones.update({'h'+s:centres(s,'Hind') for s in ('.L','.R')})
    out=[]
    for a,c in [('f.L','f.R'),('h.L','h.R'),('f.L','h.L'),('f.R','h.R')]:
        d=np.linalg.norm(zones[a][:,None]-zones[c][None],axis=-1)
        out.append(d.min())
    return out
def test2():
    for d,fn in [(14,lambda t:steps(t,'bound')),(16,lambda t:steps(t,'trot'))]:
        qs=np.asarray([crowd(solve(fn(t))) for t in np.arange(0,d,.125)])
        print('feet min',qs.min(0).round(2),'when',qs.argmin(0)/8)
    def fmt(a):return ''.join(str(round(x)).rjust(4) for x in a)
    for t in range(14):
        b=solve(steps(t,'bound'))
        L='.R'
        names=['ForeToe','ForeArm','HindToe','HindShin','HindHock','HindPaw']
        angles=[math.degrees(math.atan2(b[k+L][1][0,2],b[k+L][1][2,2])) for k in ['HindUpper','HindShin','HindHock','HindPaw']]
        print(str(t).rjust(2),' | '.join(fmt(b[k+L][0]) for k in names),' abs',fmt(angles))
test2()
