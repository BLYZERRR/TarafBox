import numpy as np,soundfile as sf
from scipy.signal import welch
S=48000;B=[60,120,250,500,1000,1800,3000,5000,8000,14000];N=[l.split('|')[4] for l in open('/tmp/r3.log')];cat=[0]*10+[1]*10+[2]*10+[3]*10
def sp(x):
    f,p=welch(x,S,nperseg=8192);v=np.array([10*np.log10(p[(f>=a)&(f<b)].sum()+1e-14) for a,b in zip(B[:-1],B[1:])]);return v-v[1:5].max()
R=[]
for i,a,b in ((5,14,22),(12,15.95,24.2),(8,5,13),(10,8,16)):
    x,_=sf.read('/home/claude/ref/tech/P3_music/audio/micamp/micamp_%02d.wav'%i,start=int(a*S),stop=int(b*S));R.append(sp(x.mean(1)));print('VERO',R[-1].round().astype(int))
for i in range(40):
    x,_=sf.read('test/out/%02d.wav'%i);v=sp(x.mean(1));print('%2d %-22s'%(i,N[i]),v.round().astype(int),'scarto %.1f'%np.sqrt(((v-R[cat[i]])[:8]**2).mean()),'cresta %.1f'%(20*np.log10(abs(x).max()/x.std())))
