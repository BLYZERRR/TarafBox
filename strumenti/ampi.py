import sys;sys.path.insert(0,'.')
from amps import lstm,par,CAB,D as DP
import numpy as np,soundfile as sf
from scipy.signal import welch,fftconvolve
from scipy.ndimage import gaussian_filter1d
S=48000;R='/home/claude/ref/tech/P3_music/audio/';T=2048;M=16384;F=np.fft.rfftfreq(M,1/S)
z=np.load('/tmp/ir2.npz');f=z['f'];w=np.clip(z['W']-.6,.001,1);H=(z['H']*w).sum(0)/w.sum(0)
# riflessione: y = diretto + a*ritardato
best=None
band=(f>500)&(f<6500);
for d in np.arange(.00034,.00044,.000002):
    for a in np.arange(.3,.95,.05):
        L=20*np.log10(abs(H/(1+a*np.exp(-2j*np.pi*f*d)))+1e-9)[band];s=np.abs(np.diff(gaussian_filter1d(L,3),2)).sum()+.02*np.abs(np.diff(L)).sum()
        if best is None or s<best[0]:best=(s,d,a)
_,d,a=best;print('riflessione %.3f ms, ampiezza %.2f'%(d*1e3,a));Hd=H/(1+a*np.exp(-2j*np.pi*f*d));mg=20*np.log10(abs(Hd)+1e-9)
lf=np.log2(np.maximum(F,15));lg=np.linspace(np.log2(15),np.log2(24000),1200)
def sm(db_on_F,oct_):y=np.interp(lg,lf,db_on_F);return np.interp(lf,lg,gaussian_filter1d(y,oct_/ (lg[1]-lg[0]) /2.355,mode='nearest'))
real=np.interp(F,f,mg);real[F>9500]=np.minimum(real[F>9500],np.interp(9500,F,real)-28*np.log2(F[F>9500]/9500));real[F<55]=np.interp(55,F,real)-20*np.log2(55/np.maximum(F[F<55],8));real=sm(real,.10);real=.68*real+.32*sm(real,1.1);real-=real[(F>200)&(F<3000)].mean()
print('voce reale',[(p,round(float(np.interp(p,F,real)))) for p in(80,110,160,250,400,650,900,1300,2000,2800,3800,5000,6500,8000,11000)])
tex=real-sm(real,1.3)
def cabdb(c,edge):
    if c==0:y=real.copy()
    else:
        q,d_,_s=CAB[c];y=np.interp(np.log(np.maximum(F,15)),np.log(q),d_);sh=(1,1.13,.86)[c];y=.55*y+.45*sm(real,1.3)+np.interp(F/sh,F,tex)*.8
    if edge:y=y+np.interp(np.log(np.maximum(F,15)),np.log([20,150,1500,3000,6000,20000]),[.5,1,0,-4,-7.5,-10])
    return y-y[(F>200)&(F<3000)].mean()
def minph(db):
    lm=np.log(10**(np.maximum(db,-90)/20));full=np.r_[lm,lm[-2:0:-1]];c=np.fft.ifft(full).real;w=np.zeros(M);w[0]=1;w[1:M//2]=2;w[M//2]=1;h=np.fft.ifft(np.exp(np.fft.fft(c*w))).real[:T];h[T//2:]*=np.cos(np.linspace(0,np.pi/2,T//2))**2;return h
def di(i,a,b):
    x,_=sf.read(R+'directinput/directinput_%02d.wav'%i,start=int(a*S),stop=int(b*S));return x.mean(1)
X=[];
for i,a_,b_ in((5,14,19),(1,40,45),(4,24,29),(8,6,10),(12,15.8,20.8),(2,1,5),(9,20,25)):
    x=di(i,a_,b_);X.append(x/abs(x).max()*.4)
X=np.concatenate(X).astype(np.float32)
def lt(x):q,p=welch(x,S,nperseg=8192);return sm(np.interp(F,q,10*np.log10(p+1e-14)),.5)
Y=lt(fftconvolve(X,minph(real))[:len(X)]);rng=np.random.default_rng(0)
AMP=[('PrincetonAmp_Clean',.5,1.),('DumbleKit_LowG_DirectOut',.5,1.),('MatchlessSC30_Ch1_DirectOut',.5,.5),('DumbleKit_HighG_DirectOut',.5,.7),('Mesa_IICplus_DriveKnob_DirectOut',.5,1.)]
PED=['TS9_DriveKnob','ProteinBlue_pedal_DriveKnob','XoticBB_pedal_GainKnob']
B=b'';hdr='#pragma once\nstruct AmpM{int I,skip,off;};static const AmpM AMPM[]={'
for n in [a_[0] for a_ in AMP]+PED:
    Wi,Wh,b,lw,lb,sk=par(n);assert len(lw)==40,(n,len(lw));hdr+='{%d,%d,%d},'%(Wi.shape[1],sk,len(B)//4);B+=Wi.T.tobytes()+Wh.T.tobytes()+b.tobytes()+lw.tobytes()+np.float32(lb).tobytes()
irs=[];g0=[]
tilt=[0,.5,1,1.5,1]
for k,(n,g,drv) in enumerate(AMP):
    p=par(n);y=lstm(*p[:5],(X*drv).astype(np.float32),g,p[5]);y-=y.mean();L=lt(y);nz=lt(lstm(*p[:5],(rng.standard_normal(S*2)*.01).astype(np.float32),g,p[5]));q=lambda v,h:np.interp(h,F,v)
    print(n,'cresta %.1f rms %.3f'%(abs(y).max()/y.std(),y.std()),'risposta piccolo segnale',[round(q(nz,h)-q(nz,700)) for h in(80,160,320,1500,3000,5000,8000,12000)])
    hascab=q(nz,9000)-q(nz,1500)<-14
    # voce: porta lo spettro finale su quello dell'ampli reale microfonato, con un po' piu' di medi sui canali saturi
    base=L if hascab else L+cabdb(0,0);cor=Y-base;cor=sm(cor,1.0);mid=(F>150)&(F<4000);cor-=cor[mid].mean();cor+=tilt[k]*np.exp(-.5*(np.log2(np.maximum(F,15)/750)/1.0)**2)*1.4;cor=np.clip(cor*.85,-11,11);cor[F>9000]=np.minimum(cor[F>9000],0)
    print('   con cassa' if hascab else '   diretto','correzione',[round(q(cor,h)) for h in(80,160,320,640,1500,3000,5000,8000)])
    for c in range(3):
        for e in(0,1):
            cb=cabdb(c,e)-(sm(real,1.0) if hascab else 0);h=minph(cor+cb);o=fftconvolve(y,h)[:len(y)];h*=.13/o.std();irs.append(h.astype(np.float32))
hdr+='};static const int NAMP=5,NPED=3,CABOFF=%d,CABN=%d;\n'%(len(B)//4,T);B+=np.concatenate(irs).tobytes();open('/home/claude/taraf/src/amps.hpp','w').write(hdr);open('/home/claude/taraf/src/amps.bin','wb').write(B);print(len(B)/1e6,'MB')
for n in PED:
    p=par(n);print(n,p[0].shape[1],[ '%.3f'%lstm(*p[:5],X[:S*3],g,p[5]).std() for g in(.1,.5,.9)],'ing %.3f'%X[:S*3].std())
