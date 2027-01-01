# ampli (catture NAM + una LSTM), voce di ogni ampli, casse vere ricavate da coppie di catture con/senza cassa
import sys,subprocess,json;sys.path.insert(0,'/home/claude/smp')
import os;os.chdir('/home/claude/smp')
from amps import lstm,par,CAB
import numpy as np,soundfile as sf
from scipy.signal import welch,fftconvolve
from scipy.ndimage import gaussian_filter1d
S=48000;R='/home/claude/ref/tech/P3_music/audio/';T=2048;TC=256;M=16384;F=np.fft.rfftfreq(M,1/S);N='/home/claude/nuovi/w/'
lf=np.log2(np.maximum(F,15));lg=np.linspace(np.log2(15),np.log2(24000),1200)
def sm(d,o):y=np.interp(lg,lf,d);return np.interp(lf,lg,gaussian_filter1d(y,o/(lg[1]-lg[0])/2.355,mode='nearest'))
def minph(db,n=T):
    lm=np.log(10**(np.maximum(db,-90)/20));full=np.r_[lm,lm[-2:0:-1]];c=np.fft.ifft(full).real;w=np.zeros(M);w[0]=1;w[1:M//2]=2;w[M//2]=1;h=np.fft.ifft(np.exp(np.fft.fft(c*w))).real[:n];h[n//2:]*=np.cos(np.linspace(0,np.pi/2,n-n//2))**2;return h
def nam(i,x,g=0):return np.frombuffer(subprocess.run(['/tmp/namrun',N+f'{i}.bin',str(g)],input=x.astype('f4').tobytes(),stdout=subprocess.PIPE).stdout,'f4').astype(float)
nomi=open(N+'nomi.txt').read().split('\n');ix=lambda s:nomi.index(s)
# --- cassa base (Guitar-TECHS) come in 3.0
z=np.load('/tmp/ir2.npz');f=z['f'];w=np.clip(z['W']-.6,.001,1);H=(z['H']*w).sum(0)/w.sum(0);best=None;band=(f>500)&(f<6500)
for d in np.arange(.00034,.00044,.000002):
    for a in np.arange(.3,.95,.05):
        L=20*np.log10(abs(H/(1+a*np.exp(-2j*np.pi*f*d)))+1e-9)[band];s=np.abs(np.diff(gaussian_filter1d(L,3),2)).sum()+.02*np.abs(np.diff(L)).sum()
        if best is None or s<best[0]:best=(s,d,a)
_,d,a=best;mg=20*np.log10(abs(H/(1+a*np.exp(-2j*np.pi*f*d)))+1e-9)
real=np.interp(F,f,mg);real[F>9500]=np.minimum(real[F>9500],np.interp(9500,F,real)-28*np.log2(F[F>9500]/9500));real[F<55]=np.interp(55,F,real)-20*np.log2(55/np.maximum(F[F<55],8));real=sm(real,.10);real=.68*real+.32*sm(real,1.1)
ref=lambda y:y-y[(F>200)&(F<3000)].mean()
real=ref(real);tex=real-sm(real,1.3)
# --- casse vere: rumore piccolo segnale nelle due catture
rng=np.random.default_rng(1);ns=rng.standard_normal(S*12)*.02
def coppia(a,b):
    ya,yb=nam(ix(a),ns),nam(ix(b),ns);n=8192;w=np.hanning(n);A=B=0
    for i in range(4800,len(ns)-n,n//2):X=np.fft.rfft(ya[i:i+n]*w);Y=np.fft.rfft(yb[i:i+n]*w);A=A+Y*np.conj(X);B=B+abs(X)**2
    fr=np.fft.rfftfreq(n,1/S);db=np.interp(F,fr,20*np.log10(abs(A/B)+1e-9));db[F>12000]=np.minimum(db[F>12000],np.interp(12000,F,db)-24*np.log2(F[F>12000]/12000));db[F<50]=np.interp(50,F,db)-18*np.log2(50/np.maximum(F[F<50],8));return ref(sm(db,.05))
v1=coppia('Phillipe P JVM-CL-GR-NoDrive-ESR0,005','Phillipe P JVM-CL-GR-NoDrive-Cab-ESR0,007')
v2=coppia('Phillipe P Bug333-Clean-ESR0,002','Phillipe P Bug333-Clean-Cab-ESR0,007')
def base(c):
    if c==0:return real.copy()
    if c in(1,2):q,d_,_s=CAB[c];y=np.interp(np.log(np.maximum(F,15)),np.log(q),d_);sh=(1,1.13,.86)[c];return .55*y+.45*sm(real,1.3)+np.interp(F/sh,F,tex)*.8
    return v1 if c==3 else v2
pr=lambda y:[(p,round(float(np.interp(p,F,y)))) for p in(80,120,250,500,1000,2000,3000,4000,5500,7000,10000)]
CABS=[]
X=np.concatenate([(lambda x:x/abs(x).max()*.4)(sf.read(R+'directinput/directinput_%02d.wav'%i,start=int(a*S),stop=int(b*S))[0].mean(1)) for i,a,b in((5,14,19),(1,40,45),(4,24,29),(8,6,10),(12,15.8,20.8),(2,1,5),(9,20,25))]).astype('f4')
def lt(x):q,p=welch(x,S,nperseg=8192);return sm(np.interp(F,q,10*np.log10(p+1e-14)),.5)
Y=lt(fftconvolve(X,minph(real))[:len(X)])
for c in range(5):
    print('cassa',c,pr(ref(base(c))))
    for e in(0,1):
        y=ref(base(c))
        if e:y=y+np.interp(np.log(np.maximum(F,15)),np.log([20,150,1500,3000,6000,20000]),[.5,1,0,-4,-7.5,-10])
        h=minph(ref(y));CABS.append(h/np.sqrt((fftconvolve(X,h)[:len(X)]**2).mean())*np.sqrt((X**2).mean()))
# --- ampli: (nome, cattura, dB minimo, escursione, forza correzione)
A=[('Limpido','Tim R Fender TwinVerb Vibrato Bright',-14,24,.8),('Perla','Tim R Magnatone Super 59 Mkii Ch2 Norm',-14,26,.75),('Campana','Phillipe P VOXAC15-JonAr3',-20,30,.7),('Ambra','Tim R Magnatone Super 59 MKii Bridged Driven',-12,28,.75),('Cristallo','Tim R JCM2000 Crunch',-24,32,.75),('Velluto','DumbleKit_HighG_DirectOut',-20,28,.8),('Fumo','Sascha S DirtyShirleyMini_crunch_G6',-24,32,.75),('Rubino','Roman A LT_MESA_MARKIV_1',-24,30,.75),('Tuono','Tim R Splawn Pro Mod 2nd Gear - G12',-22,28,.75),('Acciaio','Tim R 5152 Lead No Boost',-20,24,.75),
 ('Petalo','Tim R JCM2000 Clean',-16,26,.8),('Miele','Tim R Magnatone Super 59 Mkii Bridged BR Bias',-12,28,.75),('Campo','Phillipe P VOXAC15-JonAr2',-20,30,.7),('Sole','Tim R JCM90050WDualVerbChBG8',-16,30,.75),('Fiamma','Tim R Splawn Pro Mod 1st Gear - G12',-24,32,.75)]
PED=['TS9_DriveKnob','ProteinBlue_pedal_DriveKnob','XoticBB_pedal_GainKnob']
B=b'';L_=[];out=[];cors=[]
def put(b):
    global B
    o=len(B)//4;B+=b;return o
def lstmput(n):
    Wi,Wh,b,lw,lb,sk=par(n);o=put(Wi.T.astype('f4').tobytes()+Wh.T.astype('f4').tobytes()+b.astype('f4').tobytes()+lw.astype('f4').tobytes()+np.float32(lb).tobytes());return Wi.shape[1],sk,o
h='#pragma once\nstruct AmpM{int I,skip,off;};struct AmpN{const char*nome;int lstm,off,cor;float lo,rng,lv[6];};\nstatic const AmpM LSM[]={'
pd=[lstmput(n) for n in PED];vel=lstmput('DumbleKit_HighG_DirectOut');h+=','.join('{%d,%d,%d}'%t for t in pd+[vel])+'};\n'
Xs=X[::1][:S*16]
rows=[]
for n,c,lo,rn,st in A:
    def run(g,x=Xs):
        pg=10**((lo+g*rn)/20)
        if n=='Velluto':p=par(c);return lstm(*p[:5],(x*pg).astype('f4'),min(max(g,.03),.97),p[5]).astype(float)
        return nam(ix(c),x,lo+g*rn)
    off=-1 if n=='Velluto' else put(open(N+f'{ix(c)}.bin','rb').read())
    y=run(.45);y=y-y.mean();cor=Y-(lt(y)+ref(real));cor=sm(cor,1.0);mid=(F>150)&(F<4000);cor-=cor[mid].mean();cor+=(1.5 if lo<=-20 else .3)*np.exp(-.5*(np.log2(np.maximum(F,15)/750))**2);cor=np.clip(cor*st,-16,16);cor[F>8000]=np.minimum(cor[F>8000],3);hc=minph(cor,TC)
    lv=[]
    for g in(0,.2,.4,.6,.8,1.):
        y=run(g);y=y-y.mean();o=fftconvolve(fftconvolve(y,hc)[:len(y)],CABS[0])[:len(y)];lv.append(-18-10*np.log10((o**2).mean()+1e-14))
    # il livello segue il gain solo in parte: resta la dinamica
    print(n,'corr',[round(float(np.interp(p,F,cor))) for p in(80,160,320,640,1500,3000,5000,8000)],'dB uscita',[round(v) for v in lv]);rows.append((n,off,hc,lo,rn,lv))
co=[put(r[2].astype('f4').tobytes()) for r in rows];cb=put(np.concatenate(CABS).astype('f4').tobytes())
h+='static const AmpN AMPN[]={'+','.join('{"%s",%d,%d,%d,%d,%d,{%s}}'%(r[0],r[1]<0,max(r[1],0),co[i],r[3],r[4],','.join('%.2ff'%v for v in r[5])) for i,r in enumerate(rows))+'};\nstatic const int CABOFF=%d,CABN=%d,CORN=%d,NCAB=5;\n'%(cb,T,TC)
D='/home/claude/taraf/src/';open(D+'amps.hpp','w').write(h);open(D+'amps.bin','wb').write(B);print(len(B)/1e6,'MB')
