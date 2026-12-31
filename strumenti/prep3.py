import sys;sys.path[:0]=['.','new']
src=open('prep.py').read();head=src[:src.index("G=lambda p:")].replace("for f in glob.glob(OUT+'/*'):os.remove(f)","").replace("OUT='bank'","OUT='bank3'")
exec(head)
from imp import harm
import re,shutil
for f in glob.glob('bank3/*'):os.remove(f)
G=lambda p:sorted(glob.glob(p))
def sus2(f,inst,layer,x=None,thr=.18,win=.35,**k):
    # come sustain, ma accetta audio gia' pronto e una finestra di livello piu' lunga (non schiaccia il vibrato vero)
    global load
    o=load
    if x is not None:load=lambda *_a,**_k:x
    code=head[head.index('def sustain'):head.index('def pluck')].replace('int(.35*S)','int(%f*S)'%win);ns=dict(globals());exec(code,ns)
    try:ns['sustain'](f,inst,layer,thr=thr,**k)
    except Exception as e:print('salto',f,e)
    load=o
# --- NAI: Milton Paredes
for i in range(0,20,2):
    f=G('new/pan/%02d_*.wav'%i)[0];sus2(f,6,1,thr=.12,win=.8,tail=2.6,lsmin=1.2)
# --- VIOLINO: Universita' dell'Iowa. Per ogni semitono il candidato col loop migliore
import contextlib
CV=[]
for m_ in range(55,92):
    f='new/vln/%d.aif'%m_
    if os.path.exists(f):CV.append((m_,'ff',load(f)))
def scale(d,L,tag):
    for f,lo,hi in L:
        x=load('new/%s/%s.aif'%(d,f));e=env(x,int(.05*S));on=e>np.percentile(e,97)*.10;dd=np.flatnonzero(np.diff(on.astype(int)));a=None
        for i in dd:
            if on[i+1]:a=i
            elif a is not None and i-a>.7*S:
                y=x[max(0,a-int(.1*S)):i+int(.1*S)]
                try:n=m(f0(y[int(len(y)*.35):int(len(y)*.35)+16384],lo=150)[0])
                except Exception:continue
                k=round(n)
                if lo<=k<=hi and abs(n-k)<.45:CV.append((k,tag,y))
scale('vmf',(('sulG.G3B3',55,59),('sulG.C4B5',60,63),('sulD.D4B4',62,69),('sulA.A4B4',69,71),('sulA.C5B5',72,77),('sulE.E5B5',76,83),('sulE.C6B6',84,90)),'mf')
scale('vpp',(('sulG.G3B3',55,59),('sulG.C4B4',60,63),('sulD.D4B4',62,68),('sulA.A4B5',69,77),('sulE.E5B5',76,83),('sulE.C6B6',84,90)),'pp')
best={}
for k,tag,x in CV:
    buf=io.StringIO();n0=len(ent)
    with contextlib.redirect_stdout(buf):sus2('v',4,0 if tag=='pp' else 1,x=x,thr=.28,win=.30,tail=1.5,lsmin=.5)
    if len(ent)==n0:continue
    r=float(re.search(r'loop r=([-\d.]+)',buf.getvalue())[1]);e=ent.pop();b=open('bank3/%03d.ogg'%n0,'rb').read()
    if abs(e[2]-k)>.55:continue
    q=(k,e[1])
    if q not in best or r+(.02 if tag=='mf' else 0)>best[q][0]:best[q]=(r+(.02 if tag=='mf' else 0),e,b,tag)
for l in(0,1):
    ks=sorted(k for k,q in best if q==l and best[(k,q)][0]>(.80 if l else .9))
    if l==0:ks=ks[::2]
    print('violino livello',l,[(k,best[(k,l)][3],round(best[(k,l)][0],2)) for k in ks])
    for k in ks:open('bank3/%03d.ogg'%len(ent),'wb').write(best[(k,l)][2]);ent.append(best[(k,l)][1])
# --- ȚAMBAL: Steinway percosso, rifatto sull'impronta del cimbalom vero
T={51:[-10,-4,-3,-10,-15,-17,-22,-20,-22,-28,-33,-35,-38,-40],61:[0,-14,-16,-20,-22,-25,-29,-30,-33,-36,-39,-40,-42,-44],70:[0,-12,-19,-21,-26,-28,-34,-39,-42,-46,-48,-50,-52,-54],84:[0,-14,-24,-30,-36,-42,-46,-50,-54,-56,-58,-60,-60,-60]}
def tgt(p):
    k=sorted(T);p=min(max(p,k[0]),k[-1]);return np.array([np.interp(p,k,[T[q][h] for q in k]) for h in range(14)])
NM='C C# D D# E F F# G G# A A# B'.split();P=G('../smp/vcsl/Chord*/Zith*/Grand Piano, Steinway B/Sus/*Close*')
st={}
for f in P:
    q=re.search(r'Close_([A-G]#?)(\d)_vl(\d)',f);st[(NM.index(q[1])+12*(int(q[2])+1),int(q[3]))]=f
def shift(x,semi):r=2**(semi/12);return np.interp(np.arange(0,len(x)-2,r),np.arange(len(x)),x)
rng=np.random.default_rng(5);rep=[]
for p in range(45,92,3):
    for layer,vl in((0,3),(1,4)):
        k=min((q for q in st if q[1]==vl),key=lambda q:abs(q[0]-p));x=load(st[k]);e=env(x,48);s0=max(0,int(np.argmax(e>.04*e.max()))-30);x=x[s0:s0+int(5.5*S)];fr,c=f0(x[4800:4800+16384],lo=60);x=shift(x,p-m(fr));fq=440*2**((p-69)/12)
        for it in range(2): # ripesa le armoniche verso il bersaglio
            h=harm(x[int(.03*S):],fq);h-=np.nanmax(h);g=np.clip(np.nan_to_num(tgt(p)-h),-22,16);hz=fq*np.arange(1,15);M=4096;F=np.fft.rfftfreq(M,1/S);gg=np.interp(F,np.r_[0,hz*.75 if 0 else hz],np.r_[g[0]-8,g],right=g[-1]-6);ir=np.fft.irfft(10**(gg/20));ir=np.roll(ir,M//2)*np.hanning(M);y=fftconvolve(x,ir)[M//2:M//2+len(x)];w=np.exp(-np.arange(len(x))/(.007*S))*(.30 if layer else .12);x=y/abs(y).max()+w*x/abs(x).max()
        n=int(4.2*S);t=np.arange(n)/S;x=np.pad(x,(0,max(0,n-len(x))))[:n]
        # corde multiple: battimento lento fra le corde dello stesso coro
        z=x*.62+.42*np.pad(shift(x,.055),(50,n))[:n]+.34*np.pad(shift(x,-.045),(96,n))[:n]
        a=int(.06*S);E=lambda t0:20*np.log10(env(z[int(t0*S):int((t0+.15)*S)],1200).mean());dec=(E(1.0)-E(.08))/.92;wa=-11. if p<72 else -16.;r=np.clip(wa-dec,-10,26);z*=10**(r*np.minimum(t,1.9)/20);b=rng.standard_normal(n);kn=sosf(sosf(b,'hp',500),'lp',2600)*np.exp(-t/.0045);z=z/abs(z).max()+kn*(.16 if layer else .07)
        z[-int(1.3*S):]*=np.linspace(1,0,int(1.3*S))**1.7;z=sosf(z,'hp',fq*.6);z[:16]*=np.linspace(0,1,16);z*=.55/abs(z).max();add(3,layer,float(p),z,0,0,q=.6)
        if layer and p in(51,60,69,78):h=harm(z[int(.03*S):],fq);rep.append((p,(h-np.nanmax(h)).round()[:9],'calo %.0f->%.0f dB/s'%(dec,(E(1.0)-E(.08))/.92)))
for r in rep:print('tambal',*r)
# --- fondi con la banca esistente
old=open('/tmp/bank_v2.hpp').read();blob0=open('/tmp/bank_v2.bin','rb').read();E0=[eval('('+l.strip()[1:-2].replace('f,',',')+')') for l in old.splitlines() if l.startswith('{')]
blob=b'';out=[]
for e in E0:
    if e[0] in(3,4,6):continue
    out.append(e[:7]+(len(blob),e[8]));blob+=blob0[e[7]:e[7]+e[8]]
for i,e in enumerate(ent):
    b=open('bank3/%03d.ogg'%i,'rb').read();out.append(tuple(e)+(len(blob),len(b)));blob+=b
open('/home/claude/taraf/src/bank.hpp','w').write(old[:old.index('BANK[]={')+9]+''.join('{%d,%d,%.4ff,%d,%d,%d,%d,%d,%d},\n'%e for e in out)+'};\n');open('/home/claude/taraf/src/bank.bin','wb').write(blob);print(len(out),'campioni',len(blob)/1e6,'MB',{k:sum(1 for e in ent if e[0]==k) for k in(3,4,6)})
