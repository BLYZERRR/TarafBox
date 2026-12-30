import sys;sys.path.insert(0,'.')
import json,numpy as np,glob,os,re
from numba import njit
from an import load,f0,m
from scipy.signal import fftconvolve,resample
import soundfile as sf
S=48000;D='tl/Proteus/';SEL=['BluesJrAmp_VolKnob','MatchlessSC30_Ch1_DirectOut','Mesa_IICplus_DriveKnob_DirectOut','6505Plus_Red_DirectOut','TS9_DriveKnob']
def par(n):
    j=json.load(open(D+n+'.json'));sd=j['state_dict'];a=lambda k:np.array(sd[k],np.float32);return a('rec.weight_ih_l0'),a('rec.weight_hh_l0'),a('rec.bias_ih_l0')+a('rec.bias_hh_l0'),a('lin.weight')[0],a('lin.bias')[0],j['model_data'].get('skip',1)
@njit(fastmath=True)
def lstm(Wi,Wh,b,lw,lb,x,g,skip):
    H=len(lw);h=np.zeros(H,np.float32);c=np.zeros(H,np.float32);o=np.zeros_like(x);z=np.zeros(4*H,np.float32)
    for n in range(len(x)):
        for i in range(4*H):
            s=b[i]+Wi[i,0]*x[n]
            if Wi.shape[1]>1:s+=Wi[i,1]*g
            for k in range(H):s+=Wh[i,k]*h[k]
            z[i]=s
        y=lb
        for i in range(H):
            c[i]=c[i]/(1+np.exp(-z[H+i]))+np.tanh(z[2*H+i])/(1+np.exp(-z[i]));h[i]=np.tanh(c[i])/(1+np.exp(-z[3*H+i]));y+=lw[i]*h[i]
        o[n]=y+(x[n] if skip else 0)
    return o
def amp(n,x,g=.5):
    p=par(n);return lstm(*p[:5],x.astype(np.float32),g,p[5])
def minph(fr,dbv,seed,N=1024):
    M=8192;F=np.fft.rfftfreq(M,1/S);r=np.random.default_rng(seed);t=np.interp(np.log(np.maximum(F,15)),np.log(fr),dbv)
    # risonanze e cancellazioni del cono
    for _ in range(26):
        c=np.exp(r.uniform(np.log(350),np.log(7500)));w=r.uniform(.03,.13);t+=r.normal(0,1.9)*np.exp(-.5*(np.log(np.maximum(F,15)/c)/w)**2)
    lm=np.log(10**(t/20));full=np.r_[lm,lm[-2:0:-1]];cep=np.fft.ifft(full).real;w=np.zeros(M);w[0]=1;w[1:M//2]=2;w[M//2]=1;h=np.fft.ifft(np.exp(np.fft.fft(cep*w))).real[:N]
    h*=np.r_[np.ones(N//2),np.cos(np.linspace(0,np.pi/2,N//2))**2];return h
CAB=[ # 1x12 aperta, 2x12, 4x12
 ([20,60,80,110,200,400,800,1500,2500,3500,5000,6500,9000,13000,20000],[-30,-14,-7,1,2,-1,-2,0,4,5,0,-8,-22,-40,-60],11),
 ([20,60,80,110,200,400,800,1500,2300,3800,4800,6000,8000,12000,20000],[-30,-12,-5,1,1,-2,-3,0,5,5,2,-6,-20,-40,-60],23),
 ([20,55,75,100,130,220,400,650,1000,1600,2600,3500,4500,5400,7000,10000,20000],[-28,-12,-3,2,3,0,-4,-4,-1,1,5,5,1,-7,-19,-36,-60],37)]
if __name__=='__main__':
    B=b'';hdr='#pragma once\nstruct AmpM{int I,skip,off;};static const AmpM AMPM[5]={'
    for n in SEL:
        Wi,Wh,b,lw,lb,sk=par(n);hdr+='{%d,%d,%d},'%(Wi.shape[1],sk,len(B)//4);B+=Wi.T.tobytes()+Wh.T.tobytes()+b.tobytes()+lw.tobytes()+np.float32(lb).tobytes()
    irs=[]
    for f,d,s in CAB:
        for edge in(0,1):
            dd=np.array(d,float);fa=np.array(f)
            if edge:dd=dd+np.interp(np.log(fa),np.log([20,150,1500,3000,6000,20000]),[1,1.5,0,-4.5,-9,-12])
            h=minph(f,dd,s);# livello pari su rumore rosa
            n=np.random.default_rng(1).standard_normal(48000);X=np.fft.rfft(n);X[1:]/=np.sqrt(np.arange(1,len(X)));n=np.fft.irfft(X);n/=n.std();h/=fftconvolve(n,h)[:48000].std();irs.append(h.astype(np.float32))
    hdr+='};static const int CABOFF=%d,CABN=1024;\n'%(len(B)//4);B+=np.concatenate(irs).tobytes();open('/home/claude/taraf/src/amps.hpp','w').write(hdr);open('/home/claude/taraf/src/amps.bin','wb').write(B);print(len(B))
    for n in SEL:
        t=np.arange(S//2)/S;x=.3*sum(np.sin(2*np.pi*110*k*t)*np.exp(-t*3)/k for k in range(1,25));x=x/abs(x).max()*.3;F=np.fft.rfftfreq(len(x),1/S);r=np.random.default_rng(0).standard_normal(len(x))*.03
        for g in(.2,.8):
            Y=abs(np.fft.rfft(amp(n,r,g)))**2;b=lambda a,c:10*np.log10(Y[(F>a)&(F<c)].mean());print(n,g,'rms %.3f'%amp(n,x,g).std(),[round(float(b(a,c)-b(800,1500)),1) for a,c in((60,100),(100,200),(2e3,3e3),(3e3,4500),(4500,6e3),(6e3,8e3),(8e3,12e3))])
