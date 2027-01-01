import re,io,os,glob,numpy as np,soundfile as sf,sys
sys.path.insert(0,'.')
from scipy.signal import butter,sosfilt
S=48000;O='/home/claude/taraf_v21/src/'
h=open(O+'bank.hpp').read();B=open(O+'bank.bin','rb').read();E=[[float(x.rstrip('f')) for x in m.split(',')] for m in re.findall(r'\{([-\d.,f]+)\}',h)]
ent=[];blob=b''
def put(inst,layer,root,n,ch,data):
    global blob
    ent.append((inst,layer,root,n,ch,len(blob),len(data)));blob+=data
for e in E:
    i=int(e[0])
    if i in(10,12,20,21):put(i,int(e[1]),e[2],int(e[5]),int(e[6]),B[int(e[7]):int(e[7])+int(e[8])])
def enc(x,q):
    b=io.BytesIO()
    with sf.SoundFile(b,'w',S,1 if x.ndim==1 else 2,format='OGG',subtype='VORBIS',compression_level=1-q) as f:
        for i in range(0,len(x),4096):f.write(x[i:i+4096])
    return b.getvalue()
sf2=lambda x,k,f,o=2:sosfilt(butter(o,f,k,fs=S,output='sos'),x,axis=0)
# pianoforte Steinway B (VCSL, CC0)
N={'C':0,'C#':1,'D':2,'D#':3,'E':4,'F':5,'F#':6,'G':7,'G#':8,'A':9,'A#':10,'B':11,'Db':1,'Eb':3,'Gb':6,'Ab':8,'Bb':10}
fs={}
for f in sorted(glob.glob('vcsl/Chordophones/Zithers/Grand*/Sus/*')):
    m=re.search(r'([A-G][#b]?)(-?\d)',os.path.basename(f).split('Sus')[-1]) or re.search(r'_([A-G][#b]?)(-?\d)',f)
    if not m:continue
    v=re.search(r'vl(\d)',f);fs.setdefault(N[m[1]]+12*(int(m[2])+1),{})[int(v[1]) if v else 1]=f
ks=[k for k in sorted(fs) if 36<=k<=90];last=-9
for k in ks:
    if k-last<4:continue
    last=k;vs=sorted(fs[k]);f=fs[k][vs[len(vs)//2]];x,sr=sf.read(f,always_2d=True)
    if sr!=S:
        from scipy.signal import resample_poly;from math import gcd;g=gcd(sr,S);x=resample_poly(x,S//g,sr//g,axis=0)
    x=x[:,:2] if x.shape[1]>1 else np.repeat(x,2,1);e=abs(x).max(1);on=max(0,int(np.argmax(e>.03*e.max()))-60);x=x[on:on+int(3.6*S)];x=sf2(x,'hp',30);n=len(x);c=int(1.2*S);x[-c:]*=(np.linspace(1,0,c)**1.5)[:,None];x[:16]*=np.linspace(0,1,16)[:,None];x*=.5/abs(x).max()
    # intonazione reale
    seg=x[4800:4800+32768].mean(1)*np.hanning(min(32768,len(x)-4800));F=abs(np.fft.rfft(seg,1<<18));f0=440*2**((k-69)/12);lo,hi=int(f0*.965*(1<<18)/S),int(f0*1.035*(1<<18)/S);p=(lo+np.argmax(F[lo:hi]))*S/(1<<18);r=69+12*np.log2(p/440);put(13,0,round(r,3) if abs(r-k)<.1 else k-.02,n,2,enc(x.astype('f4'),.45));print('piano',k,round(r-k,2),os.path.basename(f))
# kit elettronico, sintetizzato qui: cassa, clap, charleston, aperto, rim
rng=np.random.default_rng(5);T=lambda d:np.arange(int(d*S))/S
def ek(piece,layer,x,g):
    x=np.asarray(x);x=x if x.ndim==2 else np.c_[x,x];x[-240:]*=np.linspace(1,0,240)[:,None];x=x/abs(x).max()*g;put(22,layer,float(piece),len(x),2,enc(x.astype('f4'),.5))
t=T(.55);ph=2*np.pi*np.cumsum(47+190*np.exp(-t*55)+60*np.exp(-t*14))/S;k=np.tanh(1.6*np.sin(ph)*np.exp(-t*6.5))+.25*sf2(rng.standard_normal(len(t)),'hp',3000)*np.exp(-t*260)
for l in range(4):ek(0,l,k,.72+.06*l)
t=T(.42);c=np.zeros((len(t),2))
for ch in(0,1):
    n=rng.standard_normal(len(t));n=sf2(sf2(n,'hp',850),'lp',8200)
    for d,a in((0,.7),(.011,.8),(.021,.9),(.031,1)):
        u=t-d;c[:,ch]+=n*a*np.where(u>=0,np.exp(-np.maximum(u,0)*(230 if d<.03 else 17)),0)
sn=(np.sin(2*np.pi*np.cumsum(178+90*np.exp(-t*60))/S)*np.exp(-t*26))[:,None]
for l,g in enumerate((.35,.6,.8,.95)):ek(1,l,c*.8+sn*.9*c.max(),g)
t=T(.06);ek(2,0,(np.sin(2*np.pi*1720*t)+.6*np.sin(2*np.pi*2650*t))*np.exp(-t*110),.6)
def hat(d,dec):
    t=T(d);m=sum(np.sign(np.sin(2*np.pi*f*t+p)) for f,p in((3240,0),(4870,1),(5420,2),(6130,3),(7310,4),(8455,5)));o=np.zeros((len(t),2))
    for ch in(0,1):o[:,ch]=sf2(m*.5+rng.standard_normal(len(t))*2.2,'hp',7600,4)*np.exp(-t*dec)
    return o
for l,g in enumerate((.25,.33,.42,.5,.58,.66)):ek(3,l,hat(.11,62-3*l),g)
ek(4,0,hat(.5,9),.5)
for e in E:
    if int(e[0])==20 and int(e[2])in(5,6):put(22,int(e[1]),e[2],int(e[5]),int(e[6]),B[int(e[7]):int(e[7])+int(e[8])])
H='#pragma once\n// strumento, strato, nota o pezzo, campioni, canali, posizione, byte\nstruct BankE{short inst,layer;float root;int n,ch,off,size;};\nstatic const BankE BANK[]={\n'+''.join('{%d,%d,%.3ff,%d,%d,%d,%d},\n'%e for e in ent)+'};\n'
D='/home/claude/taraf/src/';open(D+'bank.hpp','w').write(H);open(D+'bank.bin','wb').write(blob)
import collections;print(len(ent),collections.Counter(e[0] for e in ent),len(blob)/1e6,'MB; ram',sum(e[3]*e[4] for e in ent)*2/1e6)
