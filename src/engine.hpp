// Herta - motore audio per chitarra (indipendente dal framework)
#pragma once
#include "dsp.hpp"
#include "params.hpp"
#include "wavenet.hpp"
#include <atomic>
namespace tb {
#include "amps.hpp"
extern "C" const unsigned char tb_amps[];
typedef float vf __attribute__((vector_size(16)));typedef float vfu __attribute__((vector_size(16),aligned(4)));
inline vf vt(vf x){const vf hi={4.97f,4.97f,4.97f,4.97f};x=x>hi?hi:x;x=x<-hi?-hi:x;vf q=x*x;return x*(135135.f+q*(17325.f+q*(378.f+q)))/(135135.f+q*(62370.f+q*(3150.f+q*28.f)));}
struct Lstm{const float*Wi=0,*Wh=0,*b=0,*lw=0;float lb=0;int I=1,skip=1;alignas(16) float h[40],c[40];
 void load(int i){const float*p=(const float*)tb_amps+LSM[i].off;I=LSM[i].I;skip=LSM[i].skip;Wi=p;Wh=Wi+I*160;b=Wh+40*160;lw=b+160;lb=lw[40];memset(h,0,sizeof h);memset(c,0,sizeof c);}
 float run(float x,float g){alignas(16) vf z[40];const vfu*B=(const vfu*)b,*w=(const vfu*)Wi;for(int i=0;i<40;i++)z[i]=B[i]+w[i]*x;if(I>1){w=(const vfu*)(Wi+160);for(int i=0;i<40;i++)z[i]+=w[i]*g;}
  for(int j=0;j<40;j+=4){const vfu*a=(const vfu*)(Wh+j*160),*d=a+40,*e=d+40,*f=e+40;float h0=h[j],h1=h[j+1],h2=h[j+2],h3=h[j+3];for(int i=0;i<40;i++)z[i]+=a[i]*h0+d[i]*h1+e[i]*h2+f[i]*h3;}
  vf*C=(vf*)c,*H=(vf*)h;const vfu*W=(const vfu*)lw;vf s={0,0,0,0};for(int i=0;i<10;i++){vf ii=.5f+.5f*vt(z[i]*.5f),ff=.5f+.5f*vt(z[10+i]*.5f),gg=vt(z[20+i]),oo=.5f+.5f*vt(z[30+i]*.5f);C[i]=ff*C[i]+ii*gg;H[i]=oo*vt(C[i]);s+=W[i]*H[i];}
  return s[0]+s[1]+s[2]+s[3]+lb+(skip?x:0);}};

// cassa: risposta (2048 punti a 48k) piu' la voce della testata (256 punti), convolute al cambio
struct Cab{static const int N=CABN;alignas(16) float ir[N],E[2][N];float buf[2*N];int w=0,ca=-1,cc=-1,cv=-1;float cm=-1,sr=48000;
 struct User{float h[N];};std::atomic<User*>user{nullptr};std::atomic<int>uver{0};
 void init(float s){sr=s;memset(buf,0,sizeof buf);w=0;ca=cc=-1;cm=-1;}
 // due microfoni: posizione (centro..bordo), distanza, tipo, volume. Tutto finisce nella risposta all'impulso: nessun costo mentre suoni
 struct Mk{float pos,dist,vol;int type;bool operator!=(const Mk&o)const{return pos!=o.pos||dist!=o.dist||vol!=o.vol||type!=o.type;}};Mk ma{-1,0,0,0},mb{-1,0,0,0};float M[2][N];
 static float peso(const float*x){float l=0,h=0,e=0;for(int i=0;i<N;i++){l+=.2303f*(x[i]-l);h+=.0156f*(l-h);e+=(l-h)*(l-h);}return e;}
 void mike(float*o,const Mk&m){const float far=clampf((m.dist-.1f)/.9f,-.2f,1),ps=m.pos+(.45f-m.pos)*.55f*std::max(0.f,far);for(int i=0;i<N;i++)o[i]=E[0][i]*(1-ps)+E[1][i]*ps;const float e0=peso(o);
  static const float T[4][9]={{0,420,.8f,0,4500,.8f,0,8000,0},{2.6f,420,.8f,-1.5f,4200,.9f,1.2f,8500,1.5f},{3.8f,420,.7f,1.f,4300,.6f,-5.f,7000,-4.f},{1.8f,900,.6f,1.f,4800,.7f,-3.2f,9000,4.5f}};static const float PX[4]={6,4,9,5};
  const float*t=T[m.type];Biq b[6];int n=0;if(m.type){b[n++].ls(140,t[0],48000);b[n++].pk(t[1],t[2],t[3],48000);b[n++].pk(t[4],t[5],t[6],48000);b[n++].hs(t[7],t[8],48000);}
  if(far!=0){b[n++].ls(190,-PX[m.type]*far,48000);b[n++].hs(5500,-3.2f*far,48000);}
  for(int i=0;i<N;i++){float x=o[i];for(int k=0;k<n;k++)x=b[k].p(x);o[i]=x;}
  if(far>0)for(int i=N-1;i>=0;i--){const int r=70+(int)(60*far);if(i>=r)o[i]+=.30f*far*o[i-r];}
  const float e1=peso(o);if(n&&e1>1e-20f){const float g=sqrtf(e0/e1);for(int i=0;i<N;i++)o[i]*=g;}}
 void set(int a,int c,const Mk&A,const Mk&B_){int ver=uver.load();if(a!=ca||c!=cc||ver!=cv){const float*B=(const float*)tb_amps+CABOFF;User*u=c==NCAB?user.load():0;const bool ac=c>NCAB;const float*k=(const float*)tb_amps+AMPN[a].cor;
   for(int e=0;e<2;e++){const float*p=u?u->h:ac?(const float*)tb_amps+ACOFF+e*N:B+((c==NCAB?0:c)*2+e)*N;if(u&&e){memcpy(E[1],E[0],sizeof E[0]);break;}memset(E[e],0,sizeof E[e]);for(int j=0;j<CORN;j++){float g=k[j];float*o=E[e]+j;for(int i=0;i<N-CORN;i++)o[i]+=g*p[i];}}ca=a;cc=c;cv=ver;cm=-1;}
  const bool na=cm<0||A!=ma,nb=B_.vol>0&&(cm<0||B_!=mb);if(!na&&!nb&&B_.vol==mb.vol)return;
  if(na)mike(M[0],A);if(nb)mike(M[1],B_);ma=A;mb=B_;if(B_.vol<=0)mb.pos=-1;cm=1;
  // il microfono piu' vicino arriva a tempo zero, l'altro porta il suo ritardo vero (fino a 30 cm)
  const float dn=B_.vol>0?std::min(A.dist,B_.dist):A.dist,dA=(A.dist-dn)*42.f,dB=(B_.dist-dn)*42.f,nr=1/std::max(1.f,A.vol+B_.vol),gA=A.vol*nr,gB=B_.vol*nr,r=48000/sr;
  auto at=[&](const float*m,float x){if(x<0){return x>-1?m[0]*(1+x):0.f;}int k=(int)x;float f=x-k;return (k<N?m[k]*(1-f):0.f)+(k+1<N?m[k+1]*f:0.f);};
  for(int i=0;i<N;i++){float x=i*r,y=gA*at(M[0],x-dA);if(gB>0)y+=gB*at(M[1],x-dB);ir[N-1-i]=y*r;}}
 inline void push(float x){buf[w]=buf[w+N]=x;w=(w+1)%N;}
 float p(float x){push(x);const vfu*q=(const vfu*)(buf+w);const vf*h=(const vf*)ir;vf s={0,0,0,0},t=s,u=s,v=s;for(int i=0;i<N/4;i+=4){s+=q[i]*h[i];t+=q[i+1]*h[i+1];u+=q[i+2]*h[i+2];v+=q[i+3]*h[i+3];}s+=t+u+v;return s[0]+s[1]+s[2]+s[3];}};
struct Engine{
 float fs=48000,P_[kNumAll],Q_[kNumAll];Rng rng;Tracker tr;Biq hpIn;float eL=0,eR=0,env=0,envF=0,gateG=0;bool open=false;
 float cF=0,cS=0;Biq bHp,bMid,ton,dHp,ampHp,tLo,tMid,tHi,tPr,brt,dcB,dU,dD,dU2,dD2,lcL,lcR,hcL,hcR,dhL,dhR,vb[2][4];float lastT[12]={-9};Lstm net,ts;Wavenet wn;bool isL=false;Cab cab;int curAmp=-1,curDrv=-1;float pk=0,ampFade=0,afs=48000;bool half=false;int hc=0;Line dbl,modL,dlL,dlR;float dbp=0,mph=0,ap[2][6]={{0}},pfb[2]={0,0},dlp[2]={0,0},wow=0,shz=0;Reverb rvb,room;Spring sp[2];Octave oct;Warm waL,waR;Sm dt,sm[20];int ctl=0,cabT=0;
 void init(float f){fs=f;for(int i=0;i<kNumAll;i++)P_[i]=Q_[i]=PI[i].def;first=true;tr.init(f);hpIn.hp(38,.7f,f);half=f>70000;afs=half?f/2:f;for(Biq*b:{&dU,&dD})b->lp(f*.21f,.54f,f);for(Biq*b:{&dU2,&dD2})b->lp(f*.21f,1.31f,f);curAmp=curDrv=-1;cab.init(afs);dcB.hp(16,.7f,afs);dHp.hp(28,.7f,afs);bHp.hp(70,.7f,afs);bMid.pk(900,.6f,2.5f,afs);
  dbl.init(f*.05f);modL.init(f*.05f);dlL.init(f*1.2f);dlR.init(f*1.2f);dhL.hp(120,.7f,f);dhR=dhL;rvb.init(f);room.init(f);sp[0].init(f,.0371f);sp[1].init(f,.0433f);oct.init(f);waL.init(f);waR.init(f);dt.t(120,f);dt.y=380*f/1000;for(auto&s:sm)s.t(18,f);for(auto&x:lastT)x=-9;for(auto&a:ap)for(auto&x:a)x=0;env=envF=gateG=cF=cS=0;ampFade=0;ctl=0;}
 void tone(){int a=(int)(Q_[pAmp]+.5f),d=(int)(Q_[pDrvType]+.5f);if(a!=curAmp){curAmp=a;const AmpN&q=AMPN[a+AMP0];isL=q.lstm;if(isL)net.load(3);else wn.load((const float*)tb_amps+q.off);ampFade=0;}if(d!=curDrv){curDrv=d;ts.load(d);ampFade=std::min(ampFade,.2f);}if(!((++cabT)&1)||cab.cm<0||cab.ca!=a+AMP0||cab.cc!=(int)(Q_[pCab]+.5f))cab.set(a+AMP0,(int)(Q_[pCab]+.5f),{Q_[pMic],Q_[pDist],Q_[pMicV],(int)(Q_[pMicT]+.5f)},{Q_[pBMic],Q_[pBDist],Q_[pBOn]>.5f?Q_[pBV]:0.f,(int)(Q_[pBT]+.5f)});
  float c[12]={(float)a,Q_[pBass],Q_[pMid],Q_[pTreble],Q_[pPres],Q_[pBright],Q_[pTone],Q_[pLoCut],Q_[pHiCut],0,0,0};if(!memcmp(c,lastT,sizeof c))return;memcpy(lastT,c,sizeof c);
  ampHp.hp(AMPN[a+AMP0].lo<=-20?70:42,.7f,afs);tLo.ls(130,(c[1]-.5f)*20,afs);tMid.pk(620,.7f,(c[2]-.5f)*18,afs);tHi.hs(2100,(c[3]-.5f)*18,afs);tPr.pk(3900,.8f,(c[4]-.5f)*14,afs);brt.hs(1700,c[5]>.5f?5:0,afs);ton.hs(1300,(c[6]-.5f)*20,afs);lcL.hp(c[7],.7f,fs);lcR=lcL;hcL.lp(c[8],.7f,fs);hcR=hcL;}
float limG=1;static float soft(float x){float z=fabsf(x);if(z<.7f)return x;float y=.7f+.28f*tanhf((z-.7f)/.28f);return x<0?-y:y;}
 float lastDb=1e9,lastLin=1;float dgain(float d){if(d!=lastDb){lastDb=d;lastLin=db(d);}return lastLin;}
 float clip(float x){float z=fabsf(x);if(z<1.2f)return x;float y=1.2f+1.1f*tanhf((z-1.2f)/1.1f);return x<0?-y:y;}
 float mk(float g){const float*l=AMPN[curAmp+AMP0].lv;float x=clampf(g,0,1)*5;int i=std::min(4,(int)x);return l[i]+(l[i+1]-l[i])*(x-i);}
 float ampCore(float x){int a=curAmp;float g=Q_[pGain];x=dHp.p(x);
  if(Q_[pBoostOn]>.5f){float b=Q_[pBoost];x=bMid.p(bHp.p(x))*db(b*19);x=clip(x*.9f)*1.1f;}
  if(Q_[pDrvOn]>.5f){static const float mk[]={.42f,.44f,.36f};x=ton.p(ts.run(clampf(x,-1.3f,1.3f),clampf(Q_[pDrive],.03f,.97f)))*mk[curDrv]*db((Q_[pLevel]-.5f)*22);}
  x=brt.p(ampHp.p(x));const AmpN&q=AMPN[curAmp+AMP0];float pg=q.lo+g*q.rng;float y=clip(x*dgain(pg));float o=dcB.p(isL?net.run(y,clampf(g,.03f,.97f)):wn.run(y));if(g!=lg||curAmp!=la){lg=g;la=curAmp;mkg=db(mk(g)+(g-.5f)*3);}o*=mkg;
  o=tPr.p(tHi.p(tMid.p(tLo.p(o))));if(Q_[pCabOn]>.5f)o=cab.p(o);else{cab.push(o);o*=.7f;}ampFade+=.004f*(1-ampFade);return o*ampFade;}
 float lg=-1,mkg=1;int la=-1;
 float l2=1e9,v2=1;float dgain2(float d){if(d!=l2){l2=d;v2=db(d);}return v2;}
 float amp(float x){if(!half)return ampCore(x);x=dD2.p(dD.p(x));float o=0;if(++hc&1)o=2*ampCore(x);return dU2.p(dU.p(o));}
 // P_ = valori chiesti, Q_ = valori in uso. I comandi continui scorrono; i cambi di struttura passano per un breve silenzio del suono diretto
 bool first=true,fading=false,cutWet=false;float sw=1,wetSw=1;int vIR=0,hold=0;
 static bool strut(int k){switch(k){case pAmp:case pCab:case pCabOn:case pMicT:case pBT:case pBOn:case pDrvType:case pDrvOn:case pBoostOn:case pCompOn:case pMod:case pModOn:case pRevType:case pSrc:case pBright:return true;}return false;}
 void sync(){if(first){memcpy(Q_,P_,sizeof Q_);first=false;vIR=cab.uver.load();tone();return;}
  bool ch=cab.uver.load()!=vIR;bool cw=P_[pRevType]!=Q_[pRevType]||fabsf(P_[pSize]-Q_[pSize])>.06f;for(int k=0;k<kNumIn;k++)if(strut(k)&&P_[k]!=Q_[k])ch=true;if(ch&&!fading)cutWet=false;if(ch&&cw)cutWet=true;fading=ch;
  if(!ch||sw<=0){const float a=sw<=0?1.f:.16f*48000/fs;for(int k=0;k<kNumIn;k++){if(strut(k))Q_[k]=P_[k];else if(k==pSize&&sw>0){float d=P_[k]-Q_[k];Q_[k]+=clampf(d,-.002f,.002f);}else if(PI[k].opt||k==pTime)Q_[k]=P_[k];else{float d=P_[k]-Q_[k];Q_[k]=fabsf(d)<1e-4f*(PI[k].mx-PI[k].mn)?P_[k]:Q_[k]+a*d;}}vIR=cab.uver.load();if(ch)hold=(int)(.010f*fs);fading=false;tone();}}
 void process(const float*iL,const float*iR,float*oL,float*oR,int n){while(n>0){int m=std::min(n,32);sync();run32(iL,iR,oL,oR,m);iL+=m;iR+=m;oL+=m;oR+=m;n-=m;}}
 void run32(const float*iL,const float*iR,float*oL,float*oR,int n){
  const float swd=1/(.004f*fs),swu=1/(.012f*fs);float in=db(Q_[pInput]),out=db(Q_[pOut]);float thr=db(-74+Q_[pGate]*44);int mod=Q_[pModOn]>.5f?(int)(Q_[pMod]+.5f)+1:0,rt=(int)(Q_[pRevType]+.5f);bool revOn=Q_[pRevOn]>.5f,ped=Q_[pSrc]>.5f;float maxI=0,k48=48000/fs;
  for(int i=0;i<n;i++){
   float a=iL[i],b=iR[i];if(!(fabsf(a)<50))a=0;if(!(fabsf(b)<50))b=0;eL+=.0005f*(a*a-eL);eR+=.0005f*(b*b-eR);float wR=eR>eL*.02f?1:0,wL=eL>eR*.02f?1:0;float x=(wL+wR>1?.5f*(a+b):wL*a+wR*b);x=hpIn.p(x*in);float ax=fabsf(x);maxI=std::max(maxI,ax);
   env+=(ax>env?.02f:.00030f*k48)*(ax-env);envF+=(ax>envF?.06f:.0009f*k48)*(ax-envF);if(tr.push(x,env,.0025f))P_[oNote]=tr.voiced?ftom(tr.freq):env<.0025f?0:P_[oNote];
   // gate con isteresi e coda morbida
   if(envF>thr*1.6f)open=true;else if(env<thr)open=false;gateG+=(open?.03f:.00022f*k48)*((open||Q_[pGate]<.01f?1.f:0.f)-gateG);float g=x*gateG;
   // compressore ottico: attacco medio, rilascio in due tempi, un po' di segnale secco
   float g0=g;float cm=Q_[pCompOn]*Q_[pComp];if(cm>0){float t=fabsf(g);cF+=(t>cF?.0045f:.00030f)*k48*(t-cF);cS+=(t>cS?.0008f:.00006f)*k48*(t-cS);float e=std::max(cF,cS*1.1f),th=db(-20-16*cm);float ov=e>th?20*log10f(e/th):0;float gr=-ov*(.45f+.35f*cm)*std::min(1.f,ov/6);float wet=g*db(gr+5+9*cm);g=wet*(.80f)+g*.20f;}(void)g0;const float g1=g;
   float pm=sm[10].p(ped?1.f:0.f),l,r;if(pm<.999f)g=amp(g)*(1-pm);else g=0;l=r=g;if(pm>.001f){float k=fabsf(x)>1e-9f?clampf(g1/x,0,4):0;pk+=.02f*(k-pk);float s1=(wL>0?a:b)*in,s2=(wR>0?b:a)*in;l+=s1*pk*pm*.5f;r+=s2*pk*pm*.5f;g=.5f*(l+r);}dbl.put(g);float d2=sm[6].p(Q_[pDouble]>.5f&&!ped?1.f:0.f);if(d2>.001f){dbp+=.23f/fs;if(dbp>1)dbp-=1;float q=dbl.at((.0135f+.0012f*sinf(2*PIf*dbp))*fs);r=g*(1-.82f*d2)+q*.97f*d2;}
   float dep=sm[1].p(Q_[pDepth]);float rr=Q_[pRate];mph+=(.08f+rr*rr*(mod==4?11:mod==2?7:5))/fs;if(mph>=1)mph-=1;modL.put(g);
   if(mod==1){float d1=(.008f+.0040f*dep*sinf(2*PIf*mph))*fs,d3=(.0103f+.0040f*dep*sinf(2*PIf*mph+2.1f))*fs;l=l*.78f+modL.at(d1)*.58f;r=r*.78f+modL.at(d3)*.58f;}
   else if(mod==2){for(int c=0;c<2;c++){float s=.5f+.5f*sinf(2*PIf*mph+c*.55f);s=s*s*(1.35f-.35f*s);static const float cf[]={95,320,700,1900};float y=c?r:l,dr=y;for(int j=0;j<4;j++){float fc=cf[j]*powf(5.5f,s*dep);float k=(1-PIf*fc/fs)/(1+PIf*fc/fs);float o=-k*y+ap[c][j];ap[c][j]=y+k*o;y=o;}y=(dr*.62f+y*.72f)*(1-.16f*dep*(1-s));(c?r:l)=y;}}
   else if(mod==3){for(int c=0;c<2;c++){float q=.5f+.5f*sinf(2*PIf*mph+c*.7f);float fc=250*powf(9,q*dep+(1-dep)*.4f),k=(1-PIf*fc/fs)/(1+PIf*fc/fs);float dr=c?r:l,y=dr+pfb[c]*.4f*dep;for(int j=0;j<6;j++){float o=-k*y+ap[c][j];ap[c][j]=y+k*o;y=o;}pfb[c]=y;(c?r:l)=(dr+y)*.7f;}}
   else if(mod==4){float q=.5f+.5f*sinf(2*PIf*mph);q=q*q*(3-2*q);l*=1-dep*q;r*=1-dep*q;}
   else if(mod==5){float d1=(.0008f+.0042f*dep*(.5f+.5f*sinf(2*PIf*mph)))*fs,d3=(.0008f+.0042f*dep*(.5f+.5f*sinf(2*PIf*mph+1)))*fs;l=(l+.7f*modL.at(d1))*.72f;r=(r+.7f*modL.at(d3))*.72f;}
   {float w=sm[8].p(Q_[pWarm]);if((ctl&63)==0){waL.set(Q_[pWarm]);waR.set(Q_[pWarm]);}l=waL.p(l,w);r=waR.p(r,w);}
   l=hcL.p(lcL.p(l));r=hcR.p(lcR.p(r));
   float rm=sm[9].p(Q_[pRoom]);{float a1=0,a2=0;room.tick(l*rm,r*rm,.10f,a1,a2);l=l*(1-.25f*rm)+a1*1.5f;r=r*(1-.25f*rm)+a2*1.5f;}
   sw=fading?std::max(0.f,sw-swd):hold>0?(--hold,0.f):std::min(1.f,sw+swu);wetSw=(fading||hold>0)&&cutWet?sw:std::min(1.f,wetSw+swu);{float q=sw*sw*(3-2*sw);l*=q;r*=q;}
   float dm=sm[2].p(Q_[pDlyOn]*Q_[pDelay]);wow+=.55f/fs;if(wow>1)wow-=1;float d=dt.p(Q_[pTime]*.001f*fs)*(1+.0009f*sinf(2*PIf*wow));float e1=dlL.at(d),e2=dlR.at(d);float lc=1-expf(-2*PIf*3300/fs);dlp[0]+=lc*(e1-dlp[0]);dlp[1]+=lc*(e2-dlp[1]);float fb=Q_[pFeedback];dlL.put(soft(dhL.p(.5f*(l+r)*Q_[pDlyOn]+dlp[1]*fb)));dlR.put(soft(dhR.p(dlp[0])));l+=(dlp[0]*.85f+dlp[1]*.25f)*dm;r+=(dlp[1]*.85f+dlp[0]*.25f)*dm;
   float rx=sm[3].p(Q_[pRevOn]*Q_[pReverb]),sh=sm[7].p(Q_[pShim]*Q_[pRevOn]),wl=0,wr=0,fs2=shz*sh*.85f;
   if(rt==0){float m=.5f*(l+r)*rx+fs2;wl=sp[0].tick(m,Q_[pSize])*.85f;wr=sp[1].tick(m,Q_[pSize])*.85f;}else rvb.tick(l*rx+fs2,r*rx+fs2,rt==1?.08f+.5f*Q_[pSize]:.35f+.65f*Q_[pSize],wl,wr);
   if(!revOn)wl=wr=0;wl*=wetSw;wr*=wetSw;if(sh>.001f)shz=soft(oct.tick(.5f*(wl+wr)));else shz=0;l+=wl*.85f;r+=wr*.85f;
   float og=sm[5].p(Q_[pTuner]>.5f?0.f:out);l*=og;r*=og;{float z=std::max(fabsf(l),fabsf(r)),t=z>.89f?.89f/z:1.f;if(t<limG)limG=t;else limG+=(1-limG)*.00012f*k48;l*=limG;r*=limG;}oL[i]=l;oR[i]=r;ctl++;
  }P_[oLevel]=std::max(maxI,P_[oLevel]*powf(.5f,n/(fs*.12f)));}
};
}
