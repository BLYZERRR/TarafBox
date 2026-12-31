// TarafBox 3 - motore audio per chitarra (indipendente dal framework)
#pragma once
#include <cmath>
#include <vector>
#include <cstring>
#include <algorithm>
#include <cstdint>
#include "params.hpp"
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

#include "amps.hpp"
extern "C" const unsigned char tb_amps[];
typedef float vf __attribute__((vector_size(16)));typedef float vfu __attribute__((vector_size(16),aligned(4)));
inline vf vt(vf x){const vf hi={4.97f,4.97f,4.97f,4.97f};x=x>hi?hi:x;x=x<-hi?-hi:x;vf q=x*x;return x*(135135.f+q*(17325.f+q*(378.f+q)))/(135135.f+q*(62370.f+q*(3150.f+q*28.f)));}
struct Lstm{const float*Wi=0,*Wh=0,*b=0,*lw=0;float lb=0;int I=1,skip=1;alignas(16) float h[40],c[40];
 void load(int i){const float*p=(const float*)tb_amps+AMPM[i].off;I=AMPM[i].I;skip=AMPM[i].skip;Wi=p;Wh=Wi+I*160;b=Wh+40*160;lw=b+160;lb=lw[40];memset(h,0,sizeof h);memset(c,0,sizeof c);}
 float run(float x,float g){alignas(16) vf z[40];const vfu*B=(const vfu*)b,*w=(const vfu*)Wi;for(int i=0;i<40;i++)z[i]=B[i]+w[i]*x;if(I>1){w=(const vfu*)(Wi+160);for(int i=0;i<40;i++)z[i]+=w[i]*g;}
  for(int j=0;j<40;j+=4){const vfu*a=(const vfu*)(Wh+j*160),*d=a+40,*e=d+40,*f=e+40;float h0=h[j],h1=h[j+1],h2=h[j+2],h3=h[j+3];for(int i=0;i<40;i++)z[i]+=a[i]*h0+d[i]*h1+e[i]*h2+f[i]*h3;}
  vf*C=(vf*)c,*H=(vf*)h;const vfu*W=(const vfu*)lw;vf s={0,0,0,0};for(int i=0;i<10;i++){vf ii=.5f+.5f*vt(z[i]*.5f),ff=.5f+.5f*vt(z[10+i]*.5f),gg=vt(z[20+i]),oo=.5f+.5f*vt(z[30+i]*.5f);C[i]=ff*C[i]+ii*gg;H[i]=oo*vt(C[i]);s+=W[i]*H[i];}
  return s[0]+s[1]+s[2]+s[3]+lb+(skip?x:0);}};

// cassa: risposta misurata su un ampli reale, con la voce di ogni testata
struct Cab{static const int N=CABN;alignas(16) float ir[N];float buf[2*N];int w=0;float cur=-1;float sr=48000;void init(float s){sr=s;memset(buf,0,sizeof buf);w=0;cur=-1;}
 void set(int a,int c,float mic){float id=a*1000+c*100+mic;if(id==cur)return;cur=id;const float*p=(const float*)tb_amps+CABOFF+(a*6+c*2)*N,*q=p+N;float r=48000/sr;for(int i=0;i<N;i++){float x=i*r;int k=(int)x;float f=x-k;auto g=[&](int j){return j<N?p[j]*(1-mic)+q[j]*mic:0.f;};ir[N-1-i]=(g(k)*(1-f)+g(k+1)*f)*r;}}
 float p(float x){buf[w]=buf[w+N]=x;w=(w+1)%N;const vfu*q=(const vfu*)(buf+w);const vf*h=(const vf*)ir;vf s={0,0,0,0},t=s,u=s,v=s;for(int i=0;i<N/4;i+=4){s+=q[i]*h[i];t+=q[i+1]*h[i+1];u+=q[i+2]*h[i+2];v+=q[i+3]*h[i+3];}s+=t+u+v;return s[0]+s[1]+s[2]+s[3];}};
struct Octave{Line b;float p=0,fs=48000,hz=0,lz=0;void init(float f){fs=f;b.init(f*.12f);} // ottava su a due testine
 float tick(float x){b.put(x);const float W=.085f*fs;p+=1/W;if(p>=1)p-=1;float o=0;for(int i=0;i<2;i++){float q=p+i*.5f;if(q>=1)q-=1;o+=b.at((1-q)*W+2)*sinf(PIf*q)*sinf(PIf*q);}lz+=.38f*(o-lz);hz+=.02f*(lz-hz);return lz-hz;}};
// calore: nastro + trasformatore. Bassi pieni, armoniche pari, acuti smussati
struct Warm{Biq lo,mu,hi,dc;float last=-1,z=0;float fs=48000;void init(float f){fs=f;last=-1;dc.hp(22,.7f,f);}
 void set(float w){if(w==last)return;last=w;lo.ls(170,3.6f*w,fs);mu.pk(320,.8f,1.4f*w,fs);hi.hs(4800,-5.5f*w,fs);}
 float p(float x,float w){if(w<=.001f)return x;x=mu.p(lo.p(x));float d=1.3f+3.4f*w;float y=x*d;y=y+.22f*w*y*y;y=dc.p(tanhf(y))/d*(1+.28f*w);float hf=1-expf(-2*PIf*(17000-8500*w)/fs);z+=hf*(y-z);return hi.p(z);}};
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
struct Engine{
 float fs=48000,P_[kNumAll];Rng rng;Tracker tr;Biq hpIn;float eL=0,eR=0,env=0,envF=0,gateG=0;bool open=false;
 float cF=0,cS=0;Biq bHp,bMid,ton,dHp,ampHp,tLo,tMid,tHi,tPr,brt,dcB,dU,dD,dU2,dD2,lcL,lcR,hcL,hcR,dhL,dhR,vb[2][4];float lastT[12]={-9};Lstm net,ts;Cab cab;int curAmp=-1,curDrv=-1;float ampFade=0,afs=48000;bool half=false;int hc=0;Line dbl,modL,dlL,dlR;float dbp=0,mph=0,ap[2][6]={{0}},pfb[2]={0,0},dlp[2]={0,0},wow=0,shz=0;Reverb rvb,room;Spring sp[2];Octave oct;Warm waL,waR;Sm dt,sm[20];int ctl=0;
 void init(float f){fs=f;for(int i=0;i<kNumAll;i++)P_[i]=PI[i].def;tr.init(f);hpIn.hp(38,.7f,f);half=f>70000;afs=half?f/2:f;for(Biq*b:{&dU,&dD})b->lp(f*.21f,.54f,f);for(Biq*b:{&dU2,&dD2})b->lp(f*.21f,1.31f,f);curAmp=curDrv=-1;cab.init(afs);dcB.hp(16,.7f,afs);dHp.hp(28,.7f,afs);bHp.hp(70,.7f,afs);bMid.pk(900,.6f,2.5f,afs);
  dbl.init(f*.05f);modL.init(f*.05f);dlL.init(f*1.2f);dlR.init(f*1.2f);dhL.hp(120,.7f,f);dhR=dhL;rvb.init(f);room.init(f);sp[0].init(f,.0371f);sp[1].init(f,.0433f);oct.init(f);waL.init(f);waR.init(f);dt.t(120,f);dt.y=380*f/1000;for(auto&s:sm)s.t(18,f);for(auto&x:lastT)x=-9;for(auto&a:ap)for(auto&x:a)x=0;env=envF=gateG=cF=cS=0;ampFade=0;ctl=0;}
 void tone(){int a=(int)(P_[pAmp]+.5f),d=(int)(P_[pDrvType]+.5f);if(a!=curAmp){curAmp=a;net.load(a);ampFade=0;}if(d!=curDrv){curDrv=d;ts.load(NAMP+d);ampFade=std::min(ampFade,.2f);}cab.set(a,(int)(P_[pCab]+.5f),P_[pMic]);
  float c[12]={(float)a,P_[pBass],P_[pMid],P_[pTreble],P_[pPres],P_[pBright],P_[pTone],P_[pLoCut],P_[pHiCut],0,0,0};if(!memcmp(c,lastT,sizeof c))return;memcpy(lastT,c,sizeof c);static const float hf[]={45,55,60,75,85},mf[]={520,600,700,650,720};
  ampHp.hp(hf[a],.7f,afs);tLo.ls(130,(c[1]-.5f)*20,afs);tMid.pk(mf[a],.7f,(c[2]-.5f)*18,afs);tHi.hs(2100,(c[3]-.5f)*18,afs);tPr.pk(3900,.8f,(c[4]-.5f)*14,afs);brt.hs(1700,c[5]>.5f?5:0,afs);ton.hs(1300,(c[6]-.5f)*20,afs);lcL.hp(c[7],.7f,fs);lcR=lcL;hcL.lp(c[8],.7f,fs);hcR=hcL;}
 float lastDb=1e9,lastLin=1;float dgain(float d){if(d!=lastDb){lastDb=d;lastLin=db(d);}return lastLin;}
 float clip(float x){float z=fabsf(x);if(z<1)return x;float y=1+.55f*tanhf((z-1)/.55f);return x<0?-y:y;}
 float ampCore(float x){int a=curAmp;float g=P_[pGain];x=dHp.p(x);
  if(P_[pBoostOn]>.5f){float b=P_[pBoost];x=bMid.p(bHp.p(x))*db(b*19);x=clip(x*.9f)*1.1f;}
  if(P_[pDrvOn]>.5f){static const float mk[]={.42f,.44f,.36f};x=ton.p(ts.run(clampf(x,-1.3f,1.3f),clampf(P_[pDrive],.03f,.97f)))*mk[curDrv]*db((P_[pLevel]-.5f)*22);}
  x=brt.p(ampHp.p(x));static const float p0[]={-9,-13,-20,-17,-5},p1[]={18,26,30,28,10},cp[]={.72f,.62f,.42f,.32f,.22f};float pg=p0[a]+g*p1[a],mid=p0[a]+.5f*p1[a];float o=dcB.p(net.run(clip(x*dgain(pg)),clampf(g,.03f,.97f)));o*=dgain2(-(pg-mid)*cp[a]);
  o=cab.p(tPr.p(tHi.p(tMid.p(tLo.p(o)))));ampFade+=.0009f*(1-ampFade);return o*ampFade*1.5f;}
 float l2=1e9,v2=1;float dgain2(float d){if(d!=l2){l2=d;v2=db(d);}return v2;}
 float amp(float x){if(!half)return ampCore(x);x=dD2.p(dD.p(x));float o=0;if(++hc&1)o=2*ampCore(x);return dU2.p(dU.p(o));}
 void process(const float*iL,const float*iR,float*oL,float*oR,int n){
  tone();float in=db(P_[pInput]),out=db(P_[pOut]);float thr=db(-74+P_[pGate]*44);int mod=P_[pModOn]>.5f?(int)(P_[pMod]+.5f)+1:0,rt=(int)(P_[pRevType]+.5f);bool revOn=P_[pRevOn]>.5f;float maxI=0,k48=48000/fs;
  for(int i=0;i<n;i++){
   float a=iL[i],b=iR[i];if(!(fabsf(a)<50))a=0;if(!(fabsf(b)<50))b=0;eL+=.0005f*(a*a-eL);eR+=.0005f*(b*b-eR);float wR=eR>eL*.02f?1:0,wL=eL>eR*.02f?1:0;float x=(wL+wR>1?.5f*(a+b):wL*a+wR*b);x=hpIn.p(x*in);float ax=fabsf(x);maxI=std::max(maxI,ax);
   env+=(ax>env?.02f:.00030f*k48)*(ax-env);envF+=(ax>envF?.06f:.0009f*k48)*(ax-envF);if(tr.push(x,env,.0025f))P_[oNote]=tr.voiced?ftom(tr.freq):env<.0025f?0:P_[oNote];
   // gate con isteresi e coda morbida
   if(envF>thr*1.6f)open=true;else if(env<thr)open=false;gateG+=(open?.03f:.00022f*k48)*((open||P_[pGate]<.01f?1.f:0.f)-gateG);float g=x*gateG;
   // compressore ottico: attacco medio, rilascio in due tempi, un po' di segnale secco
   float cm=P_[pCompOn]*P_[pComp];if(cm>0){float t=fabsf(g);cF+=(t>cF?.0045f:.00030f)*k48*(t-cF);cS+=(t>cS?.0008f:.00006f)*k48*(t-cS);float e=std::max(cF,cS*1.1f),th=db(-20-16*cm);float ov=e>th?20*log10f(e/th):0;float gr=-ov*(.45f+.35f*cm)*std::min(1.f,ov/6);float wet=g*db(gr+5+9*cm);g=wet*(.80f)+g*.20f;}
   g=amp(g);
   float l=g,r=g;dbl.put(g);float d2=sm[6].p(P_[pDouble]>.5f?1.f:0.f);if(d2>.001f){dbp+=.23f/fs;if(dbp>1)dbp-=1;float q=dbl.at((.0135f+.0012f*sinf(2*PIf*dbp))*fs);r=g*(1-.82f*d2)+q*.97f*d2;}
   float dep=sm[1].p(P_[pDepth]);float rr=P_[pRate];mph+=(.08f+rr*rr*(mod==4?11:mod==2?7:5))/fs;if(mph>=1)mph-=1;modL.put(g);
   if(mod==1){float d1=(.008f+.0040f*dep*sinf(2*PIf*mph))*fs,d3=(.0103f+.0040f*dep*sinf(2*PIf*mph+2.1f))*fs;l=l*.78f+modL.at(d1)*.58f;r=r*.78f+modL.at(d3)*.58f;}
   else if(mod==2){for(int c=0;c<2;c++){float s=.5f+.5f*sinf(2*PIf*mph+c*.55f);s=s*s*(1.35f-.35f*s);static const float cf[]={95,320,700,1900};float y=c?r:l,dr=y;for(int j=0;j<4;j++){float fc=cf[j]*powf(5.5f,s*dep);float k=(1-PIf*fc/fs)/(1+PIf*fc/fs);float o=-k*y+ap[c][j];ap[c][j]=y+k*o;y=o;}y=(dr*.62f+y*.72f)*(1-.16f*dep*(1-s));(c?r:l)=y;}}
   else if(mod==3){for(int c=0;c<2;c++){float q=.5f+.5f*sinf(2*PIf*mph+c*.7f);float fc=250*powf(9,q*dep+(1-dep)*.4f),k=(1-PIf*fc/fs)/(1+PIf*fc/fs);float dr=c?r:l,y=dr+pfb[c]*.4f*dep;for(int j=0;j<6;j++){float o=-k*y+ap[c][j];ap[c][j]=y+k*o;y=o;}pfb[c]=y;(c?r:l)=(dr+y)*.7f;}}
   else if(mod==4){float q=.5f+.5f*sinf(2*PIf*mph);q=q*q*(3-2*q);l*=1-dep*q;r*=1-dep*q;}
   else if(mod==5){float d1=(.0008f+.0042f*dep*(.5f+.5f*sinf(2*PIf*mph)))*fs,d3=(.0008f+.0042f*dep*(.5f+.5f*sinf(2*PIf*mph+1)))*fs;l=(l+.7f*modL.at(d1))*.72f;r=(r+.7f*modL.at(d3))*.72f;}
   {float w=sm[8].p(P_[pWarm]);if((ctl&63)==0){waL.set(P_[pWarm]);waR.set(P_[pWarm]);}l=waL.p(l,w);r=waR.p(r,w);}
   l=hcL.p(lcL.p(l));r=hcR.p(lcR.p(r));
   float rm=sm[9].p(P_[pRoom]);{float a1=0,a2=0;room.tick(l*rm,r*rm,.10f,a1,a2);l=l*(1-.25f*rm)+a1*1.5f;r=r*(1-.25f*rm)+a2*1.5f;}
   float dm=sm[2].p(P_[pDlyOn]*P_[pDelay]);wow+=.55f/fs;if(wow>1)wow-=1;float d=dt.p(P_[pTime]*.001f*fs)*(1+.0009f*sinf(2*PIf*wow));float e1=dlL.at(d),e2=dlR.at(d);float lc=1-expf(-2*PIf*3300/fs);dlp[0]+=lc*(e1-dlp[0]);dlp[1]+=lc*(e2-dlp[1]);float fb=P_[pFeedback];dlL.put(tanhf(dhL.p(.5f*(l+r)*P_[pDlyOn]+dlp[1]*fb)*1.1f)*.91f);dlR.put(tanhf(dhR.p(dlp[0])*1.1f)*.91f);l+=(dlp[0]*.85f+dlp[1]*.25f)*dm;r+=(dlp[1]*.85f+dlp[0]*.25f)*dm;
   float rx=sm[3].p(P_[pRevOn]*P_[pReverb]),sh=sm[7].p(P_[pShim]*P_[pRevOn]),wl=0,wr=0,fs2=shz*sh*.85f;
   if(rt==0){float m=.5f*(l+r)*rx+fs2;wl=sp[0].tick(m,P_[pSize])*.85f;wr=sp[1].tick(m,P_[pSize])*.85f;}else rvb.tick(l*rx+fs2,r*rx+fs2,rt==1?.08f+.5f*P_[pSize]:.35f+.65f*P_[pSize],wl,wr);
   if(!revOn)wl=wr=0;if(sh>.001f)shz=tanhf(oct.tick(.5f*(wl+wr)));else shz=0;l+=wl*.85f;r+=wr*.85f;
   float og=sm[5].p(P_[pTuner]>.5f?0.f:out);l*=og;r*=og;auto lim=[](float q){float z=fabsf(q);if(z<.75f)return q;float y=.75f+.23f*tanhf((z-.75f)/.23f);return q<0?-y:y;};oL[i]=lim(l);oR[i]=lim(r);ctl++;
  }P_[oLevel]=std::max(maxI,P_[oLevel]*powf(.5f,n/(fs*.12f)));}
};
}
