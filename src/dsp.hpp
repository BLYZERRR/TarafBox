// Blocchi comuni: filtri, intonazione, calore, riverberi
#pragma once
#include <cmath>
#include <vector>
#include <cstring>
#include <algorithm>
#include <cstdint>
namespace tb {
static const float PIf=3.14159265f;
inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;}
inline float mtof(float m){return 440.f*std::pow(2.f,(m-69.f)/12.f);}
inline float ftom(float f){return 69.f+12.f*std::log2(f/440.f);}
inline float db(float d){return std::pow(10.f,d/20.f);}
struct Rng{uint32_t s=22222;float u(){s=s*1664525u+1013904223u;return (s>>8)*(1.f/16777216.f);}float b(){return u()*2-1;}int i(int n){return int(u()*n)%n;}};
struct Biq{
 float b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
 float p(float x){float y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}
 void n(float B0,float B1,float B2,float A0,float A1,float A2){float i=1/A0;b0=B0*i;b1=B1*i;b2=B2*i;a1=A1*i;a2=A2*i;}
 static float w(float f,float fs){return 2*PIf*clampf(f,5,fs*.47f)/fs;}
 void lp(float f,float q,float fs){float o=w(f,fs),c=cosf(o),a=sinf(o)/(2*q);n((1-c)/2,1-c,(1-c)/2,1+a,-2*c,1-a);}
 void hp(float f,float q,float fs){float o=w(f,fs),c=cosf(o),a=sinf(o)/(2*q);n((1+c)/2,-1-c,(1+c)/2,1+a,-2*c,1-a);}
 void bp(float f,float q,float fs){float o=w(f,fs),c=cosf(o),a=sinf(o)/(2*q);n(a,0,-a,1+a,-2*c,1-a);}
 void pk(float f,float q,float g,float fs){float o=w(f,fs),c=cosf(o),a=sinf(o)/(2*q),A=powf(10,g/40);n(1+a*A,-2*c,1-a*A,1+a/A,-2*c,1-a/A);}
 void ls(float f,float g,float fs){float o=w(f,fs),c=cosf(o),A=powf(10,g/40),s=sinf(o)*.70710678f*2*sqrtf(A);n(A*((A+1)-(A-1)*c+s),2*A*((A-1)-(A+1)*c),A*((A+1)-(A-1)*c-s),(A+1)+(A-1)*c+s,-2*((A-1)+(A+1)*c),(A+1)+(A-1)*c-s);}
 void hs(float f,float g,float fs){float o=w(f,fs),c=cosf(o),A=powf(10,g/40),s=sinf(o)*.70710678f*2*sqrtf(A);n(A*((A+1)+(A-1)*c+s),-2*A*((A-1)+(A+1)*c),A*((A+1)+(A-1)*c-s),(A+1)-(A-1)*c+s,2*((A-1)-(A+1)*c),(A+1)-(A-1)*c-s);}
};
struct Sm{float y=0,a=.001f;void t(float ms,float fs){a=1-expf(-1000.f/(ms*fs));}float p(float x){return y+=a*(x-y);}};
struct Line{std::vector<float>b;int w=0,m=0;void init(int n){int s=1;while(s<n+4)s<<=1;b.assign(s,0);m=s-1;w=0;}
 void put(float x){b[w]=x;w=(w+1)&m;}
 float at(float d)const{int i=(int)d;float f=d-i;float x=b[(w-1-i)&m],y=b[(w-2-i)&m];return x+f*(y-x);}};

// ---------------------------------------------------------------- intonazione
struct Tracker{
 int dec=4,cnt=0,fill=0,hop=0;float fsd=12000;Biq l1,l2;static const int N=512,W=256;float ring[N];int wp=0;
 float buf[N];float freq=0,cand=0,clar=1;int candN=0,lost=0;bool voiced=false;
 void init(float fs){dec=std::max(1,(int)lroundf(fs/12000));fsd=fs/dec;l1.lp(1900,.54f,fs);l2.lp(1900,1.3f,fs);memset(ring,0,sizeof ring);cnt=hop=0;freq=0;voiced=false;}
 float dsOut=0;bool dsNew=false;
 bool push(float x,float env,float thr){ // true quando c'e' una nuova stima
  x=l2.p(l1.p(x));dsNew=false;if(++cnt<dec)return false;cnt=0;ring[wp]=x;wp=(wp+1)%N;dsOut=x;dsNew=true;
  if(++hop<56)return false;hop=0;
  if(env<thr){voiced=false;candN=0;clar=1;return true;}
  int T=std::min(W-2,(int)(fsd/72));int L=W-30+T;for(int i=0;i<L;i++)buf[i]=ring[(wp-1-i+2*N)%N];int w=L-T-1;
  float d[W+2];d[0]=1;float run=0;int mn=std::max(4,(int)(fsd/1450));
  for(int t=1;t<=T;t++){float s=0;for(int i=0;i<w;i++){float e=buf[i]-buf[i+t];s+=e*e;}run+=s;d[t]=run>1e-12f?s*t/run:1;}
  int best=-1;for(int t=mn;t<T;t++)if(d[t]<.14f){while(t+1<T&&d[t+1]<d[t])t++;best=t;break;}
  if(best<0){float m=1e9;for(int t=mn;t<T;t++)if(d[t]<m){m=d[t];best=t;}}
  clar=d[best];if(clar>.3f){voiced=false;candN=0;return true;}
  float a=d[best-1],b=d[best],c=d[best+1],den=a-2*b+c;float off=fabsf(den)>1e-9f?clampf(.5f*(a-c)/den,-.5f,.5f):0;
  float f=fsd/(best+off);
  if(cand>0&&fabsf(12*log2f(f/cand))<.45f)candN++;else candN=1;cand=f;
  float j=freq>0?12*log2f(f/freq):0;int need=!voiced?3:fabsf(j)<.9f?1:j<-9?6:clar>.12f?4:2;
  if(candN>=need){freq=f;voiced=true;lost=0;}else if(voiced&&++lost>9){voiced=false;lost=0;}
  return true;}
};

struct Octave{Line b;float p=0,fs=48000,hz=0,lz=0;void init(float f){fs=f;b.init(f*.12f);} // ottava su a due testine
 float tick(float x){b.put(x);const float W=.085f*fs;p+=1/W;if(p>=1)p-=1;float o=0;for(int i=0;i<2;i++){float q=p+i*.5f;if(q>=1)q-=1;o+=b.at((1-q)*W+2)*sinf(PIf*q)*sinf(PIf*q);}lz+=.38f*(o-lz);hz+=.02f*(lz-hz);return lz-hz;}};
// calore: nastro + trasformatore. Bassi pieni, armoniche pari, acuti smussati
struct Warm{Biq lo,mu,hi,dc;float last=-1,z=0;float fs=48000;void init(float f){fs=f;last=-1;dc.hp(22,.7f,f);}
 void set(float w){if(w==last)return;last=w;lo.ls(170,3.6f*w,fs);mu.pk(320,.8f,1.4f*w,fs);hi.hs(4800,-5.5f*w,fs);}
 float p(float x,float w){if(w<=.001f)return x;x=mu.p(lo.p(x));float d=.25f+3.2f*w*w;float y=x*d;y=y+.22f*w*y*y;y=dc.p(tanhf(y))/d*(1+.10f*w);float hf=1-expf(-2*PIf*(17000-8500*w)/fs);z+=hf*(y-z);return hi.p(z);}};
struct Reverb{Line ap[2][4],ln[8],pre[2];float lp[8]={0},hp[8]={0},fs=48000,ph=0;float mod[8]={0};int k=0;
 void init(float f){fs=f;for(int c=0;c<2;c++){pre[c].init(f*.1f);for(auto&a:ap[c])a.init(f*.03f);}for(auto&l:ln)l.init(f*.25f);}
 void tick(float il,float ir,float size,float&ol,float&or_){static const float A[4]={.00477f,.00359f,.01273f,.00931f},LL[8]={.0431f,.0487f,.0571f,.0613f,.0697f,.0761f,.0823f,.0919f};
  if((k++&31)==0){ph+=32/fs;for(int i=0;i<8;i++)mod[i]=sinf(2*PIf*ph*(.31f+.07f*i)+i)*.00042f*fs;}
  float in[2]={il,ir};for(int c=0;c<2;c++){pre[c].put(in[c]);float x=pre[c].at((.012f+.026f*size)*fs);for(int j=0;j<4;j++){Line&a=ap[c][j];float d=a.at((A[j]+c*.00031f)*fs);float v=x-(j<2?.75f:.625f)*d;a.put(v);x=d+(j<2?.75f:.625f)*v;}in[c]=x;}
  float sz=.45f+1.15f*size,v[8],s=0;float dc=1-expf(-2*PIf*(3200+3800*(1-size))/fs),hc=1-expf(-2*PIf*140/fs),t60=.7f+4.6f*size*size;for(int i=0;i<8;i++){float L=LL[i]*sz;float y=ln[i].at(L*fs+mod[i]+2);lp[i]+=dc*(y-lp[i]);hp[i]+=hc*(lp[i]-hp[i]);v[i]=(lp[i]-hp[i])*powTab(i,L,t60);s+=v[i];}
  s*=.25f;for(int i=0;i<8;i++)ln[i].put(v[i]-s+in[i&1]*(i&2?-.42f:.42f));ol=v[0]+v[2]-v[4]+v[6]*.8f;or_=v[1]-v[3]+v[5]+v[7]*.8f;}
 float gk[8]={0},lastT=-1;float powTab(int i,float L,float t){if(i==0&&fabsf(t-lastT)>1e-3f){lastT=t;static const float LL[8]={.0431f,.0487f,.0571f,.0613f,.0697f,.0761f,.0823f,.0919f};float sc=L/LL[0];for(int j=0;j<8;j++)gk[j]=powf(.001f,LL[j]*sc/t);}return gk[i];}};

// riverbero a molla: catena dispersiva in anello, col tipico "gocciolio"
struct Spring{static const int NA=72;std::vector<float>b;int K=5,w=0;Line dl;Biq hp,lp,lp2;float fs=48000,z=0,ph=0,T=.037f;void init(float f,float t){fs=f;T=t;K=std::max(2,(int)(f/9400));b.assign(NA*K,0);dl.init(f*.08f);hp.hp(160,.7f,f);lp.lp(4300,.7f,f);lp2.lp(4600,.9f,f);w=0;z=0;}
 float tick(float x,float size){ph+=.7f/fs;if(ph>1)ph-=1;float fb=.52f+.30f*size;float d=dl.at((T+.00012f*sinf(2*PIf*ph))*fs);float y=lp.p(hp.p(x))+lp2.p(d)*-fb;float*q=&b[0];for(int i=0;i<NA;i++){float&m=q[i*K+w];float v=y+.62f*m;float o=m-.62f*v;m=v;y=o;}if(++w>=K)w=0;dl.put(y);return y;}};
}
