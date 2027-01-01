# cassa armonica: porta una chitarra elettrica verso il timbro di un'acustica con corde d'acciaio
import re,numpy as np
src=open('/home/claude/smp/herta.py').read();a=src.index('# --- cassa base');exec(src[:a]);b=src.index('X=np.concatenate');c=src.index('Y=lt(');exec(src[b:c])
D='/home/claude/taraf/src/';B=open(D+'amps.bin','rb').read();H_=open(D+'amps.hpp').read();bank=np.frombuffer(B,'f4')
off=int(re.search(r'CABOFF=(\d+)',H_).group(1));cab0=bank[off:off+T].astype(float)
rows=re.findall(r'\{"([^"]+)",(\d),(\d+),(\d+),(-?\d+),(\d+),',H_.split('AMPN[]={')[1]);co=int([r for r in rows if r[0]=='Petalo'][0][3]);cor=bank[co:co+TC].astype(float)
Xs=X[:S*16];y=nam(ix('Tim R JCM2000 Clean'),Xs,-16+.34*26);y=y-y.mean();y=fftconvolve(y,cor)[:len(y)];L0=lt(y)
tg=np.interp(np.log(np.maximum(F,15)),np.log([20,45,60,80,100,130,200,300,500,800,1200,2000,3000,5000,8000,12000,16000,24000]),[-40,-24,-14,-7,-2,0,0,-3,-7,-11,-14.5,-18,-20.5,-23.5,-29,-37,-50,-70])
d=tg-L0;m=(F>150)&(F<3000);d-=d[m].mean();d=np.clip(sm(d,.35),-26,13);d[F>9000]=np.minimum(d[F>9000],np.interp(9000,F,d)-20*np.log2(F[F>9000]/9000))
def pk(f0,g,q):return g/(1+((F/f0-f0/np.maximum(F,1))*q)**2)
out=[]
rng=np.random.default_rng(11)
for e in(0,1):
    t=d.copy()
    # modi del piano armonico e dell'aria
    for f0,g,q in((102,4.5,7),(192,4.5,9),(228,-3,8),(282,2.5,10),(365,-3,9),(410,2.5,11),(540,-2.5,10),(655,2,12),(840,-2,12),(1080,1.8,13),(1400,-1.8,13),(1900,1.5,14),(2600,1.5,8)):t=t+pk(f0,g,q)
    if e:t=t+np.interp(np.log(np.maximum(F,15)),np.log([20,120,400,2500,6000,20000]),[1,2,0,-2,-5,-8]) # piu' vicino alla buca: caldo
    h=minph(t)
    # coda del legno: modi che si spengono, 43 ms
    n=np.arange(T)/S;w=np.zeros(T)
    for f0,a_,t6 in((102,.9,.16),(192,1.,.11),(282,.55,.09),(410,.5,.07),(655,.35,.05),(1080,.25,.035),(1900,.18,.022),(3100,.12,.015)):w+=a_*np.sin(2*np.pi*f0*n+rng.uniform(0,6.28))*np.exp(-6.9*n/t6)
    w*=np.linspace(0,1,96).repeat(1).tolist()+[1]*(T-96) if False else np.r_[np.linspace(0,1,96),np.ones(T-96)]
    w*=np.cos(np.linspace(0,np.pi/2,T))**.7;h=h+w*abs(h).max()*.0022;h[-256:]*=np.cos(np.linspace(0,np.pi/2,256))**2
    o=fftconvolve(y,h)[:len(y)];o0=fftconvolve(y,cab0)[:len(y)];h*=np.sqrt((o0**2).mean()/(o**2).mean());out.append(h)
    r=lt(fftconvolve(y,h)[:len(y)]);r-=r[m].mean();tt=tg-tg[m].mean();print('bersaglio/risultato',[(p,round(float(np.interp(p,F,tt))),round(float(np.interp(p,F,r)))) for p in(80,120,200,400,800,1600,3000,5000,8000,12000)])
if 'ACOFF' in H_:B=B[:int(re.search(r'ACOFF=(\d+)',H_).group(1))*4];H_=re.sub(r'static const int ACOFF.*\n','',H_)
ao=len(B)//4;B+=np.concatenate(out).astype('f4').tobytes();H_+='static const int ACOFF=%d;\n'%ao;open(D+'amps.bin','wb').write(B);open(D+'amps.hpp','w').write(H_);print(len(B)/1e6)
import soundfile as sf
sf.write('/tmp/ac_dopo.wav',fftconvolve(y,out[0])[:len(y)]*2,S)
