from ritmica import *
import io
src=open('/home/claude/taraf/src/bank.hpp').read();blob=open('/home/claude/taraf/src/bank.bin','rb').read()
ent=[eval('('+l.strip()[1:-2].replace('f,',',')+')') for l in src.splitlines() if l.startswith('{')];ent=[e for e in ent if e[0] not in(13,14)];blob=blob[:max(e[7]+e[8] for e in ent)]
for inst,am,g,drv,cb,iv in((13,2,.42,.55,3,(0,7,12)),(14,3,0,.9,4,(0,7,12))):
    for r in(40,42,44,46,48,50):
        ch=[]
        for s,rr in enumerate(('rr1','rr2')):
            x=sum(np.pad(note(r+q,'f',rr)[:int(2.6*S)],(int((.004*k+.003*s)*S),0))[:int(2.6*S)]*(1-.15*k) for k,q in enumerate(iv));x=x/abs(x).max()*drv*.5;y=amp(SEL[am],x,g);y-=y.mean();y=fftconvolve(y,cab(cb+s))[:len(x)];ch.append(y)
        y=np.stack(ch,1);n=len(y);y[-int(.5*S):]*=np.linspace(1,0,int(.5*S))[:,None]**1.5;y[:20]*=np.linspace(0,1,20)[:,None];y*=.5/abs(y).max();fn='/tmp/c.ogg'
        with sf.SoundFile(fn,'w',S,2,format='OGG',subtype='VORBIS',compression_level=.45) as F:
            for i in range(0,n,4096):F.write(y[i:i+4096])
        b=open(fn,'rb').read();ent.append((inst,1,float(r),0,0,n,2,len(blob),len(b)));blob+=b
h=src[:src.index('BANK[]={')+9]+''.join('{%d,%d,%.4ff,%d,%d,%d,%d,%d,%d},\n'%e for e in ent)+'};\n';open('/home/claude/taraf/src/bank.hpp','w').write(h);open('/home/claude/taraf/src/bank.bin','wb').write(blob);print(len(ent),len(blob)/1e6)
# riff DI per la demo e i test
import os;os.makedirs('/home/claude/taraf/test/di',exist_ok=True)
def W(n,x):x=x/abs(x).max()*.5;sf.write(f'/home/claude/taraf/test/di/{n}.wav',x.astype(np.float32),S,subtype='FLOAT');print(n,len(x)/S)
strum=lambda t,ns,d,v:[(t+i*.011,p,d-i*.011,v*(.95+.05*(i%2))) for i,p in enumerate(ns)]
b=60/96
W('pulito',play(sum([strum(i*2*b,c,1.9*b,.5)+[(i*2*b+b,c[-1]+0,.4*b,.4),(i*2*b+1.5*b,c[-2],.45*b,.42)] for i,c in enumerate(((45,52,57,60,64),(41,48,57,60,65),(48,55,60,64),(43,50,59,62,67)))],[]),8*b+1.5))
r=.27;W('metal',play([x for q in range(2) for x in [(q*8*r+k*r*.5,p,d*r*.5,.95) for k,p,d in((0,40,.9),(1,40,.9),(2,40,.9),(3,47,1.),(4,40,.9),(5,46,1),(6,40,.9),(7,45,1.8),(9,40,.9),(10,40,.9),(11,43,1),(12,42,1),(13,40,2.9))]],16*r+1))
L=[(0,69,.5),(.5,72,.5),(1,74,1),(2,76,1.5),(3.5,74,.25),(3.75,72,.25),(4,74,.5),(4.5,72,.5),(5,69,1.6),(7,67,.5),(7.5,69,2)]
W('lead',play([(t*b,p,d*b*.97,.7) for t,p,d in L],10*b+1))
M=[(0,57,.9),(1,60,.45),(1.5,62,.45),(2,64,1.4),(3.5,65,.45),(4,64,.9),(5,62,.45),(5.5,60,.45),(6,59,.9),(7,60,.4),(7.5,62,.4),(8,57,2.5)]
W('melodia',play([(t*b,p,d*b*.98,.65) for t,p,d in M],11*b+1));W('melodia_alta',play([(t*b*.8,p+12,d*b*.8*.98,.65) for t,p,d in M],11*b*.8+1))
bh=60/128;H=[(0,57,.45),(.5,59,.45),(1,60,.45),(1.5,59,.45),(2,60,.45),(2.5,62,.45),(3,64,.9),(4,65,.45),(4.5,64,.45),(5,62,.45),(5.5,60,.45),(6,59,.45),(6.5,60,.45),(7,57,.9)]
W('hora',play([(t*bh,p+12,d*bh*.95,.65) for t,p,d in H]+[((16+t)*bh,p+12,d*bh*.95,.65) for t,p,d in H],34*bh))
bb=60/92;BL=[(0,60,.6),(.67,63,.3),(1,64,.9),(2,67,.6),(2.67,69,.3),(3,67,.9)];BL2=[(0,72,.6),(.67,70,.3),(1,69,.6),(1.67,67,.3),(2,64,.6),(2.67,63,.3),(3,60,1.4)]
W('blues',play([(t*bb,p,d*bb*.95,.7) for t,p,d in BL]+[((8+t)*bb,p,d*bb*.95,.7) for t,p,d in BL2],17*bb))
