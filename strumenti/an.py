import soundfile as sf,numpy as np,subprocess,sys,glob,os
from scipy.signal import resample_poly
def load(f,mono=True):
    if f.endswith('.mp3'):
        subprocess.run(['ffmpeg','-y','-loglevel','error','-i',f,'/tmp/_.wav'],check=True);f='/tmp/_.wav'
    x,s=sf.read(f,always_2d=True)
    if mono:x=x.mean(1)
    if s!=48000:
        g=np.gcd(s,48000);x=resample_poly(x,48000//g,s//g,axis=0)
    return x
def f0(x,lo=27,hi=2500,s=48000,exp=None):
    n=min(len(x),16384);x=x[:n]*np.hanning(n);X=np.fft.rfft(x,2*n);r=np.fft.irfft(abs(X)**2);w=np.fft.irfft(abs(np.fft.rfft(np.hanning(n),2*n))**2);r=r[:n//2]/w[:n//2];r/=r[0]
    if exp: lo,hi=exp/1.5,exp*1.5
    a,b=int(s/hi),int(s/lo);seg=r[a:b];m=seg.max()
    k=next(i for i in range(1,len(seg)-1) if seg[i]>.93*m and seg[i]>=seg[i-1] and seg[i]>=seg[i+1]) + a
    d=r[k-1]-2*r[k]+r[k+1];o=.5*(r[k-1]-r[k+1])/d
    return s/(k+o),r[k]
m=lambda f:69+12*np.log2(f/440)
if __name__=='__main__':
    L=lambda p,n=6:(lambda g:g[::max(1,len(g)//n)][:n+1])(sorted(glob.glob(p)))
    for nm,p in dict(sax='sax/Samples/alto/*_rr1*',ten='vcsl/Aero*/Reed*/Tenor*/Non*/*',clar='vsco/Wood*/Clar*/sus*/*',vln='vsco/Str*/Solo*/Arco*/*',vla='vsco/Str*/Viola*/susvib/*',vc='vsco/Str*/Cello*/susvib/*',tr='vsco/Brass/Trumpet/sus/*',trv='vsco/Brass/Trumpet/susvib/*',nai='gm/FluidR3_GM/pan_flute-mp3/*[4567].mp3',acc='gm/FluidR3_GM/accordion-mp3/*[345].mp3',tango='gm/FluidR3_GM/tango_accordion-mp3/*[345].mp3',dul='gm/FluidR3_GM/dulcimer-mp3/*[3456].mp3',dulF='gm/FatBoy/dulcimer-mp3/*[3456].mp3',eb='ebass/Samples/babyblue/reg/*_f_rr1*',db='dbass/pizz/pizz_*_f*',rh='rhodes/jRhodes3d-mono/*_4.flac',em='emily/notes/*mf_rr1*').items():
        print('==',nm,len(glob.glob(p)))
        for f in L(p,5):
            try:
                x=load(f);pk=abs(x).max();e=np.convolve(x*x,np.ones(480)/480,'same')**.5;on=np.argmax(e>.1*e.max());at=np.argmax(e>.6*e.max());y=x[at+9600:at+9600+16384]
                fr,c=f0(y) if len(y)>4000 else (0,0);S=abs(np.fft.rfft(y*np.hanning(len(y))))**2;F=np.fft.rfftfreq(len(y),1/48000);cs=np.cumsum(S)/S.sum();
                hf=F[np.where(10*np.log10(S+1e-20)>10*np.log10(S.max())-75)[0][-1]]
                print('  %-34s dur%.1f pk%.2f on%dms att%dms midi%.2f c%.2f hf%.0f'%(os.path.basename(f),len(x)/48000,pk,on/48,(at-on)/48,m(fr) if fr else 0,c,hf))
            except Exception as E:print('  ',f,E)
