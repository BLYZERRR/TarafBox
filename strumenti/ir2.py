import numpy as np,soundfile as sf
from scipy.signal import csd,welch,correlate,resample_poly
S=48000;D='/home/claude/ref/tech/P3_music/audio/';N=8192;f=np.fft.rfftfreq(N,1/S);H=[];W=[]
for i in range(1,13):
    x,_=sf.read(D+'directinput/directinput_%02d.wav'%i,always_2d=True);y,_=sf.read(D+'micamp/micamp_%02d.wav'%i,always_2d=True)
    if i==1:print('canali DI/mic correl',np.corrcoef(x.T)[0,1],np.corrcoef(y.T)[0,1])
    x=x.mean(1);y=y[:,0];n=min(len(x),len(y));x,y=x[:n],y[:n]
    # stima IR a finestra lunga, poi allineo sul picco e ricalcolo
    best=None
    for lag in range(0,400,8):
        pass
    _,a=csd(x,y,S,nperseg=N,noverlap=N*3//4,window='hann');_,b=welch(x,S,nperseg=N,noverlap=N*3//4);h=np.fft.irfft(a/(b+b.max()*1e-7));p=np.argmax(abs(h));sg=np.sign(h[p]);p=p if p<N//2 else p-N
    if p>=0:x2,y2=x[:n-p],y[p:]
    else:x2,y2=x[-p:],y[:n+p]
    _,a=csd(x2,y2,S,nperseg=N,noverlap=N*3//4);_,b=welch(x2,S,nperseg=N,noverlap=N*3//4);_,d=welch(y2,S,nperseg=N,noverlap=N*3//4);C=abs(a)**2/(b*d+1e-30);h=a/(b+b.max()*1e-8)*sg;H.append(h);W.append(C)
    q=lambda p:20*np.log10(abs(h)[(f>p*.92)&(f<p*1.09)].mean());r=q(700);print(i,'picco',p,int(sg),[round(q(z)-r) for z in(80,110,160,250,400,900,1300,2000,2800,3800,5000,6500,8000,11000)],'coer %.2f'%C[(f>80)&(f<6000)].mean())
H=np.array(H);W=np.array(W);np.savez('/tmp/ir2.npz',f=f,H=H,W=W)
