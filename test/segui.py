# confronto con lo spartito di registrazioni vere: precisione e attacchi fantasma
import sys;sys.path.insert(0,'/tmp')
from mid import notes
import numpy as np
W={7:(0,34),8:(0,27),12:(0,21)}
for i,(a0,b0) in W.items():
    n=[x for x in notes('/home/claude/ref/tech/P3_music/midi/midi_%02d.mid'%i) if a0<=x[0]<b0 and x[1]-x[0]>.09]
    T=np.loadtxt('/tmp/t%02d'%i);t=T[:,0];p=T[:,1];tr=np.loadtxt('/tmp/k%02d'%i,ndmin=2);tr=tr[(tr[:,0]>=a0)&(tr[:,0]<b0)]
    ok=tot=0;lat=[]
    for x in n:
        q=(t>=x[0]+.04)&(t<x[1]);tot+=q.sum();ok+=(abs(p[q]-x[2])<.6).sum();h=np.flatnonzero((t>=x[0]-.01)&(t<x[0]+.12)&(abs(p-x[2])<.6));lat+= [t[h[0]]-x[0]] if len(h) else []
    good=0
    for a,m in tr:good+=any(x[0]-.03<=a<=x[1]+.03 and abs(m-x[2])<.75 for x in notes('/home/claude/ref/tech/P3_music/midi/midi_%02d.mid'%i))
    print('brano %d: giusto %.0f%%  attacchi %d su %d note, sbagliati %.0f%%  ritardo mediano %.0f ms'%(i,100*ok/tot,len(tr),len(n),100*(1-good/len(tr)),1000*np.median(lat)))
