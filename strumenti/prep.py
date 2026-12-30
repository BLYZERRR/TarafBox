import sys;sys.path.insert(0,'.')
from an import load,f0,m
import numpy as np,soundfile as sf,glob,os,re,io
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.ndimage import uniform_filter1d
S=48000;OUT='bank';os.makedirs(OUT,exist_ok=True)
for f in glob.glob(OUT+'/*'):os.remove(f)
ent=[]
def env(x,n):return np.sqrt(uniform_filter1d(x*x,n)+1e-14)
def sosf(x,k,f,o=2):return sosfilt(butter(o,f,k,fs=S,output='sos'),x,axis=0)
def write(id_,inst,layer,root,x,ls,le,q=.55):
    fn='%s/%03d.ogg'%(OUT,id_);b=io.BytesIO()
    with sf.SoundFile(fn,'w',S,1 if x.ndim==1 else x.shape[1],format='OGG',subtype='VORBIS',compression_level=1-q) as F:
        for i in range(0,len(x),4096):F.write(x[i:i+4096])
    ent.append((inst,layer,root,ls,le,len(x),1 if x.ndim==1 else 2))
def add(*a,**k):write(len(ent),*a,**k)
def sustain(f,inst,layer,thr=.18,attcap=.05,exp=None,tail=1.7,lsmin=.75):
    x=load(f);x=sosf(x,'hp',35);e=env(x,240);hi=int(S*1.5);ref=np.median(e[np.argmax(e>.3*e.max()):][int(.2*S):hi]) if len(x)>2.2*S else e.max()
    on=int(np.argmax(e>thr*ref));x=x[on:]
    fr,c=f0(x[int(.4*S):int(.4*S)+16384]);root=m(fr)
    # livella il sostegno
    E=env(x,int(.35*S));k=np.arange(len(x));w=np.clip((k-.12*S)/(.3*S),0,1);t0=np.median(E[int(.25*S):int(1.4*S)]);g=(t0/np.maximum(E,t0*.12))**w;x=x*g/t0*.13
    # punto di loop: massima somiglianza
    P=S/fr;n=int(.10*S);best=(-9,0,0);end=int(min(len(x)-.15*S,(lsmin+tail+.75)*S))
    for ls in np.arange(lsmin,lsmin+.5,.1):
        a=int(ls*S)
        if a+int(1.0*S)+n>end:continue
        T=x[a-n//2:a+n//2];lo=a+int(min(1.0,(end-a)/S*.6)*S);seg=x[lo-n//2:end+n//2]
        cc=fftconvolve(seg,T[::-1],'valid');en=np.sqrt(np.maximum(np.cumsum(np.r_[0,seg**2])[len(T):]-np.cumsum(np.r_[0,seg**2])[:-len(T)],1e-9)*(T@T));r=cc/en;j=int(np.argmax(r))
        if r[j]>best[0]:best=(r[j],a,lo+j)
    r,ls,le=best;cf=int(.09*S);w=np.linspace(0,1,cf);A=x[le-cf:le].copy();B=x[ls-cf:ls];rc=max(0,min(1,r));nrm=np.sqrt((1-w)**2+w**2+2*rc*w*(1-w));x[le-cf:le]=(A*(1-w)+B*w)/nrm
    x=x[:le+64].copy();x[le:le+64]=x[ls:ls+64];fi=int(.003*S);x[:fi]*=np.linspace(0,1,fi)**.7;add(inst,layer,root,np.clip(x,-1,1),ls,le);print(inst,layer,os.path.basename(f),'%.2f'%root,'loop r=%.3f %.2fs'%(r,(le-ls)/S),'on %dms'%(on/48),'pk %.2f'%abs(x).max())
def pluck(f,inst,layer,dur,pk=.5,eq=None,on_thr=.05,q=.55):
    x=load(f);x=sosf(x,'hp',28);e=env(x,48);on=max(0,int(np.argmax(e>on_thr*e.max()))-24);x=x[on:on+int(dur*S)];i=np.argmax(env(x,480));fr,c=f0(x[i+2400:i+2400+16384]) ;root=m(fr)
    if eq:x=eq(x)
    n=len(x);k=int(min(.4*S,n*.4));x[-k:]*=np.linspace(1,0,k)**2;x[:24]*=np.linspace(0,1,24);x*=pk/abs(x).max();add(inst,layer,root,x,0,0,q=q);print(inst,layer,os.path.basename(f),'%.2f'%root)
G=lambda p:sorted(glob.glob(p))
seen=set()
for f in G('sax/Samples/alto/*_rr1_*'):
    n=os.path.basename(f).split('_');
    if (n[0],n[1]) in seen or 'dnm' in f and os.path.exists(f.replace('dnm','cnd')):continue
    note=n[0]
    if note in('a2','b2','db2','eb2','f2','g2','a3','b3','db3','eb3','f3','g3','a4','b4','db4','eb4','f4','g4'):seen.add((n[0],n[1]));sustain(f,1,0 if n[1]=='p' else 1)
for f in G('vcsl/Aero*/Reed*/Tenor*/Non*/*'):
    if re.search(r'_(G#1|A#1|C2)_vl(2|3)',f):sustain(f,1,int(re.search(r'vl(\d)',f)[1])-2)
for f in G('vsco/Wood*/Clar*/sus*/*'):
    v=int(re.search(r'_v(\d)',f)[1])
    if v in(1,3):sustain(f,2,0 if v==1 else 1,thr=.22)
for f in G('gm/FluidR3_GM/dulcimer-mp3/*'):
    n=os.path.basename(f)[:-4]
    if re.fullmatch(r'(C|Eb|Gb|A)[2-5]|C6',n):
        def eq(x):
            h=sosf(x,'hp',3000);return x+.8*h+.25*sosf(np.tanh(6*h/(abs(h).max()+1e-9))*abs(h).max(),'hp',7000)
        pluck(f,3,1,3.0,eq=eq)
for f in G('vsco/Str*/Solo*/Arco*/*'):
    if not re.search('A6|C7|G6',f):sustain(f,4,0 if f.endswith('_p.wav') else 1,thr=.33,tail=2.0,lsmin=.9)
for f in G('vsco/Str*/Cello*/susvib/*'):
    if re.search(r'_(E1|A#1|A1|D2|F2)_v3_1',f):sustain(f,4,1,thr=.4,tail=2)
for f in G('vsco/Brass/Trumpet/susvib/*')+G('vsco/Brass/Trumpet/sus/*_v3_*'):
    if '/sus/' in f:
        if not re.search('F2|A2',f):sustain(f,5,1)
    elif '_v1_' in f:sustain(f,5,0)
for f in G('gm/FluidR3_GM/pan_flute-mp3/*'):
    if re.fullmatch(r'(D|F|Ab|B)[3-6]',os.path.basename(f)[:-4]):sustain(f,6,1,thr=.15,tail=.7,lsmin=.7)
for f in G('gm/FluidR3_GM/tango_accordion-mp3/*'):
    if re.fullmatch(r'(C|E|Ab)[2-6]',os.path.basename(f)[:-4]):sustain(f,7,1,thr=.3,tail=.7,lsmin=.6)
for f in G('gm/FluidR3_GM/accordion-mp3/*'):
    if re.fullmatch(r'(C|E|Ab)[2-6]',os.path.basename(f)[:-4]):sustain(f,7,0,thr=.35,tail=.7,lsmin=.6)
# basso elettrico 10, contrabbasso 11, piano elettrico 12
d=0
for f in G('ebass/Samples/babyblue/reg/*_f_rr1*')+G('ebass/Samples/babyblue/reg/*_ff_rr1*'):
    n=os.path.basename(f).split('_')
    if n[1] in('e2','f2','ab2','b2','d3','f3','ab3','b3','d4','f4','ab4','b4'):pluck(f,10,0 if n[2]=='f' else 1,3.2,pk=.6,q=.45)
for f in G('dbass/pizz/pizz_*_fa.wav'):pluck(f,11,1,2.2,pk=.6,q=.45)
for f in G('rhodes/jRhodes3d-mono/*_[24].flac'):
    if not re.search('A_08|F1|B1',f):pluck(f,12,0 if f.endswith('_2.flac') else 1,3.5,pk=.42,q=.45,eq=lambda x:x+.6*sosf(x,'hp',1200))
# batteria: miscela di microfoni e leggera compressione. root = pezzo
def drum(kit,piece,layer,mix,dur,gain,shape=None):
    y=None
    for f,g in mix:
        x=load(f,False);x=np.repeat(x,2,1) if x.shape[1]==1 else x
        x=x[:int(dur*S+4800)]
        if y is None:y=np.zeros((int(dur*S+4800),2))
        y[:len(x)]+=x*g
    e=env(y.mean(1),32);on=max(0,int(np.argmax(e>.06*e.max()))-20);y=y[on:on+int(dur*S)]
    if shape:y=shape(y)
    y/=abs(y).max();E=env(y.mean(1),240);gr=np.where(E>.12,(E/.12)**-.35,1);y=np.tanh(y*gr[:,None]*2.2)
    k=len(y)//3;y[-k:]*=(np.linspace(1,0,k)**1.6)[:,None];y[:8]*=np.linspace(0,1,8)[:,None];y*=gain/abs(y).max();add(20+kit,layer,float(piece),y.astype(np.float32),0,0,q=.5);print('kit',kit,piece,layer)
eqK=lambda y:y+.7*sosf(sosf(y,'lp',95),'hp',45)-.35*sosf(sosf(y,'lp',500),'hp',250)+.5*sosf(y,'hp',2800)
eqS=lambda y:y+.35*sosf(sosf(y,'lp',260),'hp',150)+.45*sosf(y,'hp',4500)
D='drums/Samples/'
def dm(p,n,ws):return [(D+f'{a}/{p}/{a}_{n}.flac',w) for a,w in ws if os.path.exists(D+f'{a}/{p}/{a}_{n}.flac')]
K=(('oh',.45),('mid',.5),('kickmic',1.0));H=(('oh',.8),('mid',.5))
for l,v in enumerate((2,4)):
    for r in(1,2):drum(0,0,l*2+r-1,dm('kick',f'kick_snoff_vl{v}_rr{r}',K),.6,.55+.35*l,eqK)
for l,v in enumerate((8,20,28,33)):drum(0,1,l,dm('snare',f'snare_center_vl{v}',H),.55,(.25,.5,.75,.95)[l],eqS)
drum(0,2,0,dm('snare','snare_crossstick_vl5',H),.35,.7)
for l,v in enumerate((2,3,4)):
    for r in(1,2):drum(0,3,l*2+r-1,dm('hh',f'hh_closed_vl{v}_rr{r}',H),.25,.3+.3*l)
drum(0,4,0,dm('hh','hh_open_vl3_rr1',H),.9,.8);drum(0,5,0,dm('ride','ride_ride_vl2_rr1',H),2.0,.6);drum(0,6,0,dm('crash','crash_crash_vl3_rr1',H),2.8,.9)
drum(0,7,0,dm('htom','htom_center_vl13',H),.8,.9);t=G(D+'oh/ltom/*vl14.flac') or G(D+'oh/ltom/*');n=os.path.basename(t[0])[3:-5];drum(0,8,0,dm('ltom',n,H),1.0,.95)
R='rusty/Samples/'
def rm(d_,n,ws):return [(R+f'{d_}/{a}/{n}.flac',w) for a,w in ws if os.path.exists(R+f'{d_}/{a}/{n}.flac')]
for l,v in enumerate((9,13)):
    for r in(1,3):drum(1,0,l*2+(r>1),rm('kick_24/kick',f'k_vl{v}_rr{r}',(('kick',1),('oh',.35),('sn',.25))),.6,.7+.25*l,eqK)
sn=sorted(set(re.sub(r'.*/snare_14/','',f) for f in G(R+'snare_14/*/*/*')));print(sorted(set(s.rsplit('/',2)[0]+'/'+s.rsplit('/',2)[1] for s in sn)),sn[:5])
art=sorted(set(s.split('/')[0] for s in sn));pref=[a for a in ('ce','cent','center','sn','reg','hit') if a in art] or [art[0]]
A=pref[0];mics=[s for s in sorted(set(x.split('/')[1] for x in sn if x.startswith(A+'/')))]
names=sorted(set(x.split('/')[2] for x in sn if x.startswith(A+'/')),key=lambda s:[int(t) if t.isdigit() else t for t in re.split(r'(\d+)',s)]);print(A,mics,len(names),names[-3:])
for l,fr in enumerate((.3,.6,.85,.99)):n=names[int(fr*(len(names)-1))][:-5];drum(1,1,l,rm('snare_14/'+A,n,[(mi,.5 if mi=='oh' else 1) for mi in mics]),.6,(.3,.55,.8,.97)[l],eqS)
for l,v in enumerate((3,4,5)):
    for r in(1,2):
        mm=rm('hihat_14/cl',f'ht_cl_vl{v}_rr{r}',(('cl',.7),('oh',.7)))
        if mm:drum(1,3,l*2+r-1,mm,.25,.35+.28*l)
ho=sorted(set(os.path.basename(f)[:-5] for f in G(R+'hihat_14/ho/*/*')));drum(1,4,0,rm('hihat_14/ho',ho[-1],(('cl',.7),('oh',.7))),1.1,.85)
cr=sorted(set(os.path.basename(f)[:-5] for f in G(R+'crash_17/cr/*/*')));drum(1,6,0,rm('crash_17/cr',cr[-1],(('cl',.6),('oh',.8))),3.0,.95)
blob=b'';h='#pragma once\n// inst,layer,root,loopStart,loopEnd,frames,ch,offset,size\nstruct BankE{short inst,layer;float root;int ls,le,n,ch,off,size;};\nstatic const BankE BANK[]={\n'
for i,e in enumerate(ent):
    b=open('%s/%03d.ogg'%(OUT,i),'rb').read();h+='{%d,%d,%.4ff,%d,%d,%d,%d,%d,%d},\n'%(*e,len(blob),len(b));blob+=b
open('/home/claude/taraf/src/bank.hpp','w').write(h+'};\n');open('/home/claude/taraf/src/bank.bin','wb').write(blob);print(len(ent),'campioni',len(blob)/1e6,'MB',sum(e[5]*e[6] for e in ent)*2/1e6,'MB ram')
