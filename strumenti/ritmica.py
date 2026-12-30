from amps import *
import re
N={}
for f in glob.glob('emily/notes/*'):
    n=os.path.basename(f)[:-4].split('_');N.setdefault((n[1],n[2]),{})[n[0]]=f
nm={'c':0,'db':1,'d':2,'eb':3,'e':4,'f':5,'gb':6,'g':7,'ab':8,'a':9,'bb':10,'b':11}
mid=lambda s:nm[s[:-1]]+12*(int(s[-1])+1)
C={}
def note(p,dyn,rr):
    d=N[(dyn,rr)];k=min(d,key=lambda s:abs(mid(s)-p))
    if d[k] not in C:x=load(d[k]);C[d[k]]=x[:int(4*S)]
    x=C[d[k]];r=2**((p-mid(k))/12);return np.interp(np.arange(0,len(x)-1,r),np.arange(len(x)),x)
def cab(i):
    a=np.fromfile('/home/claude/taraf/src/amps.bin',np.float32);return a[-6*1024:].reshape(6,1024)[i]
def play(ev,dur,dyn=None):
    o=np.zeros(int(dur*S)+S);i=0
    for t,p,d,v in ev:
        i+=1;x=note(p,dyn or('f' if v>.75 else 'mf' if v>.45 else 'mp'),'rr%d'%(i%3+1))[:int(d*S)+1400].copy();k=min(1400,len(x));x[-k:]*=np.linspace(1,0,k)**2;a=int(t*S);x=x[:len(o)-a];o[a:a+len(x)]+=x*v
    return o[:int(dur*S)]
if __name__=='__main__':
    from prep_tail import add_extra
