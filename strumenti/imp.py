import sys;sys.path.insert(0,'..')
import numpy as np,soundfile as sf
from an import f0,m
S=48000
def harm(x,f,n=8192,H=14):
    X=np.abs(np.fft.rfft(x[:n]*np.hanning(min(n,len(x[:n]))),4*n))**2;d=S/(4*n);o=[]
    for h in range(1,H+1):
        c=f*h*np.sqrt(1+4e-4*h*h) if h>1 else f
        if c>15000:o.append(np.nan);continue
        a,b=int((c-f*.18)/d),int((c+f*.22)/d);o.append(10*np.log10(X[a:b].max()+1e-14))
    return np.array(o)
def ref():
    x,_=sf.read('ref.wav');R=[]
    for a,b in((26*60+42,29*60),(32*60+22,37*60+18)):
        y=x[a*S:b*S];hop=256;n=1024;E=np.array([np.abs(np.fft.rfft(y[i:i+n]*np.hanning(n)))[20:300] for i in range(0,len(y)-n,hop)]);fl=np.maximum(0,np.diff(np.log(E+1e-3),axis=0)).mean(1)
        pk=[i for i in range(3,len(fl)-3) if fl[i]==fl[i-3:i+4].max() and fl[i]>np.median(fl)*2.6]
        for k,i in enumerate(pk):
            s=(i+1)*hop;nx=(pk[k+1]*hop if k+1<len(pk) else len(y))-s
            if nx<S*.20:continue
            w=y[s+int(.03*S):s+int(.03*S)+8192]
            if len(w)<8192:continue
            try:fr,c=f0(w,lo=95,hi=1300)
            except StopIteration:continue
            if c<.85:continue
            h=harm(w,fr);h2=harm(y[s+int(min(nx/S-.12,.45)*S):],fr,4096) if nx>.4*S else None
            R.append((m(fr),h-np.nanmax(h),nx/S,(h2-harm(w[:4096],fr,4096))/(min(nx/S-.12,.45)-.03) if h2 is not None else None))
    return R
if __name__=='__main__':
    R=ref();print(len(R),'note isolate')
    for lo,hi in((46,57),(57,65),(65,73),(73,88)):
        q=[r for r in R if lo<=r[0]<hi];d=[r[3] for r in q if r[3] is not None]
        if q:print(lo,hi,len(q),'armoniche',np.nanmedian([r[1] for r in q],0).round().astype(object)[:12],'| calo dB/s',np.nanmedian(d,0).round()[:8] if d else '')
    from an import load
    import glob
    for nm,p in(('steinway','../vcsl/Chord*/Zith*/Grand Piano, Steinway B/Sus/*_%s_vl4*'),('tranh','../vcsl/Chord*/Zith*/Dan Tranh/Normal/%s_ff_1.wav'),('dulcimer','../gm/FluidR3_GM/dulcimer-mp3/%s.mp3')):
        for n in ('C4','D4','C5','C#4','F#3','D#4','A3'):
            for f in glob.glob(p%n)[:1]:
                x=load(f);e=np.convolve(x*x,np.ones(64)/64,'same');s=np.argmax(e>.05*e.max());fr,c=f0(x[s+2400:s+2400+16384],lo=60);h=harm(x[s+int(.03*S):],fr);h2=harm(x[s+int(.45*S):],fr,4096)-harm(x[s+int(.03*S):],fr,4096);print(nm,n,'%.1f'%m(fr),(h-np.nanmax(h)).round()[:12],'calo',(h2/.42).round()[:8])
