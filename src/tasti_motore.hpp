// GENERATO da tasti.hpp per Jam
#pragma once
#include "dsp.hpp"
#include "tasti_nucleo.hpp"
// Tastiere e basso digitale - motore (indipendente dal framework)
namespace tk{
using namespace tb;
inline float soft7(float x){float z=fabsf(x);if(z<.7f)return x;float y=.7f+.28f*tanhf((z-.7f)/.28f);return x<0?-y:y;}
inline float blep(float t,float dt){if(t<dt){t/=dt;return t+t-t*t-1;}if(t>1-dt){t=(t-1)/dt;return t*t+t+t+1;}return 0;}
struct SinT{float t[2049];SinT(){for(int i=0;i<2049;i++)t[i]=sinf(2*PIf*i/2048);}float operator()(float p)const{p-=floorf(p);float x=p*2048;int i=(int)x;return t[i]+(t[i+1]-t[i])*(x-i);}};
static const SinT SIN;
struct Svf{float a=0,b=0;float lp(float x,float g,float k){float h=1/(1+g*(g+k)),v3=x-b,v1=h*(a+g*v3),v2=b+g*v1;a=2*v1-a;b=2*v2-b;return v2;}};
struct Voice{int note=-1;bool on=false,sus=false;float vel=0,f=60,ft=60,env=0,fe=0,age=0,ph[7],pm[4],sp=0,out=0,pe=0;int st=0;Svf l[2],r[2];Biq fo[2][3];int fk=-1;float clk=0;Rng rg;};
struct Tasti{static const int NV=14;float fs=48000,P_[kNumAll],Q_[kNumAll];bool first=true,ped=false;Voice v[NV];Rng rng;Line ch,dl[2];Reverb rv;Warm wa[2];Sm s[12],dt;Biq dh[2],hpo[2];float lp=0,cp=0,dlp[2]={0,0},limG=1,bend=0,modw=0,hold[2]={0,0},bp=0,lastF=-1;int ctl=0;long clock=0;
 void init(float f){fs=f;for(int i=0;i<kNumAll;i++)P_[i]=Q_[i]=PI[i].def;first=true;for(auto&x:v){x=Voice();for(auto&p:x.ph)p=rng.u();}ch.init((int)(f*.06f));for(auto&x:dl)x.init((int)(f*1.2f));rv.init(f);for(auto&x:wa)x.init(f);for(auto&x:s)x.t(18,f);dt.t(120,f);dt.y=.375f*f;for(auto&x:dh)x.hp(180,.7f,f);for(auto&x:hpo)x.hp(18,.7f,f);limG=1;ctl=0;lastF=-1;ped=false;bend=modw=0;dlp[0]=dlp[1]=0;}
 void noteOn(int n,int ve){if(ve==0){noteOff(n);return;}const int w=(int)(P_[pWave]+.5f);const bool mono=P_[pGlide]>.01f;Voice*b=0;if(mono){b=&v[0];for(int i=1;i<NV;i++)if(v[i].on){v[i].on=false;}
   bool leg=b->env>.02f&&b->on;if(lastF<0||!b->on)b->f=lastF>0&&b->env>.02f?lastF:n;b->ft=n;b->note=n;b->vel=ve/127.f;if(!leg){b->st=0;b->pe=1;if(w==7){for(auto&p:b->ph)p=0;}}b->on=true;b->sus=false;b->age=(float)clock++;lastF=n;stackOn(n);return;}
  for(auto&x:v)if(x.note==n&&x.env>0){b=&x;break;}if(!b)for(auto&x:v)if(x.env<=0){b=&x;break;}if(!b){b=&v[0];for(auto&x:v)if((!x.on&&b->on)||(x.on==b->on&&x.age<b->age))b=&x;}
  b->note=n;b->f=b->ft=n;b->vel=ve/127.f;b->on=true;b->sus=false;b->st=0;b->pe=1;b->age=(float)clock++;if(w==2||w==3||w==7||w==4)for(auto&p:b->ph)p=0;b->pm[0]=b->pm[1]=0;lastF=n;}
 int stk[16],ns=0;void stackOn(int n){stackOff(n);if(ns<16)stk[ns++]=n;}void stackOff(int n){int j=0;for(int i=0;i<ns;i++)if(stk[i]!=n)stk[j++]=stk[i];ns=j;}
 void noteOff(int n){if(ns){stackOff(n);if(v[0].note==n&&v[0].on&&ns>0){v[0].ft=stk[ns-1];v[0].note=stk[ns-1];lastF=v[0].ft;return;}}for(auto&x:v)if(x.note==n&&x.on){if(ped)x.sus=true;else x.on=false;}}
 void cc(int c,int q){if(c==64){ped=q>=64;if(!ped)for(auto&x:v)if(x.sus){x.sus=false;x.on=false;}}else if(c==1)modw=q/127.f;else if(c==120||c==123){ns=0;for(auto&x:v){x.on=x.sus=false;if(c==120)x.env=0;}}}
 void midi(const uint8_t*d,int n){if(n<1)return;int t=d[0]&0xF0;if(t==0x90&&n>2)noteOn(d[1]&127,d[2]&127);else if(t==0x80&&n>1)noteOff(d[1]&127);else if(t==0xB0&&n>2)cc(d[1]&127,d[2]&127);else if(t==0xE0&&n>2)bend=(((d[2]&127)<<7|(d[1]&127))-8192)/8192.f*2;}
 void sync(){if(first){memcpy(Q_,P_,sizeof Q_);first=false;dt.y=Q_[pTime]*.001f*fs;return;}for(int k=0;k<kNumIn;k++){if(PI[k].opt||k==pTime)Q_[k]=P_[k];else{float d=P_[k]-Q_[k],m=k==pSize?.0025f:1e9f;Q_[k]+=fabsf(d)<1e-4f*(PI[k].mx-PI[k].mn)?d:clampf(d*std::min(1.f,.16f*48000/fs),-m,m);}}}
 static float tm(float x){return .0015f*powf(4200.f,x);} // 1,5 ms - 6,3 s
 void osc(Voice&q,int w,float dtb,float&L_,float&R_){const float c=Q_[pColor],de=Q_[pDet];float a=0,b=0;auto adv=[&](int i,float m){q.ph[i]+=dtb*m;if(q.ph[i]>=1)q.ph[i]-=floorf(q.ph[i]);return q.ph[i];};auto saw=[&](int i,float m){float p=adv(i,m),d=std::min(.49f,dtb*m);return 2*p-1-blep(p,d);};
  switch(w){
  case 0:{static const float D[7]={0,-1,1,-.62f,.62f,-.33f,.33f},G[7]={1,-.8f,.8f,.6f,-.6f,-.3f,.3f};float k=.0009f+.0135f*de*de;for(int i=0;i<7;i++){float x=saw(i,1+D[i]*k)*(i?.55f+.4f*de:.8f);float pn=i?G[i]*.5f:0;a+=x*(.5f-pn*.5f);b+=x*(.5f+pn*.5f);}a*=.62f;b*=.62f;float br=(c-.5f)*.9f;q.out+=.25f*(.5f*(a+b)-q.out);a+=br*(a-q.out);b+=br*(b-q.out);break;}
  case 1:{float pw=.5f-.42f*c*(.85f+.15f*SIN(lp*.5f));for(int i=0;i<2;i++){float m=1+(i?1:-1)*.004f*de,p=adv(i,m),d=std::min(.49f,dtb*m);float x=(p<pw?1.f:-1.f)+blep(p,d);float p2=p-pw;if(p2<0)p2+=1;x-=blep(p2,d);x-=2*pw-1;if(i){b+=x;a+=x*.35f;}else{a+=x;b+=x*.35f;}}a*=.42f;b*=.42f;break;}
  case 2:{float e=q.fe,ks=clampf(1.5f-(q.f-40)*.018f,.25f,1.6f),I=(.06f+.62f*c)*ks*(.25f+.95f*q.vel);for(int i=0;i<2;i++){float m=1+(i?1:-1)*.0024f*de;float p=adv(i,m),t=adv(i+2,m*14),u=adv(i+4,m);float tine=SIN(t)*I*.34f*e*e*e*(q.f<84?1:.3f);float x=SIN(p+I*.42f*SIN(u)*(.35f+.65f*e))+.55f*SIN(p+tine);(i?b:a)+=x*.62f;}float mx=.3f*(a+b);a=a*.7f+mx;b=b*.7f+mx;break;}
  case 3:{float e=q.fe;for(int i=0;i<2;i++){float m=1+(i?1:-1)*.003f*de;float p=adv(i,m),t=adv(i+2,m*3.5f),u=adv(i+4,m*6.27f);float x=SIN(p+(.12f+.55f*c)*e*SIN(t))+.32f*e*SIN(u)*(q.f<80?1:.4f);(i?b:a)+=x*.62f;}break;}
  case 4:{static const float H[7]={.5f,1,1.4983f,2,3,4,6};float g[7]={.5f,1,.5f*c+.1f,.75f,.5f*c,.45f*c,.3f*c};for(int i=0;i<7;i++){if(dtb*H[i]>.45f)continue;a+=SIN(adv(i,H[i]))*g[i];}a*=.3f;b=a;a+=(1-std::min(1.f,(1-q.fe)*9))*q.rg.b()*.05f;break;}
  case 5:{for(int i=0;i<4;i++){float x=saw(i,1+(i-1.5f)*(.0016f+.006f*de));(i&1?b:a)+=x;}int k=(int)(q.f*4);if(k!=q.fk){q.fk=k;float o=c;float F1=420+380*o,F2=780+420*o,F3=2500+350*o;for(int ch_=0;ch_<2;ch_++){float w_=ch_?1.02f:.985f;q.fo[ch_][0].bp(F1*w_,4.5f,fs);q.fo[ch_][1].bp(F2*w_,7,fs);q.fo[ch_][2].bp(F3*w_,8,fs);}}float n=q.rg.b()*.05f;a=(q.fo[0][0].p(a)+.62f*q.fo[0][1].p(a)+.34f*q.fo[0][2].p(a+n)+a*.02f)*1.5f;b=(q.fo[1][0].p(b)+.62f*q.fo[1][1].p(b)+.34f*q.fo[1][2].p(b+n)+b*.02f)*1.5f;break;}
  case 6:{float k=.0022f+.010f*de;float x=saw(0,1-k),y=saw(1,1+k),z=saw(2,.5f);a=(x*.7f+y*.4f+z*c*.5f)*.55f;b=(x*.4f+y*.7f+z*c*.5f)*.55f;break;}
  default:{float p=adv(0,1);float x=SIN(p);x+=c*.35f*q.fe*SIN(2*p);a=b=x*1.05f;break;}}
  float su=Q_[pSub];if(su>.001f){q.sp+=dtb*(w==7?1:.5f);if(q.sp>=1)q.sp-=1;float x=SIN(q.sp)*su*.75f;a+=x;b+=x;}L_=a;R_=b;}
 void process(float*oL,float*oR,int n){while(n>0){int m=std::min(n,32);sync();run32(oL,oR,m);oL+=m;oR+=m;n-=m;}}
 void run32(float*oL,float*oR,int n){const int w=(int)(Q_[pWave]+.5f);const float gain=expf(Q_[pInput]*.11512925f)*.34f,out=Q_[pTuner]>.5f?0:expf(Q_[pOut]*.11512925f);memset(oL,0,n*4);memset(oR,0,n*4);
  const float ra=1/(tm(Q_[pAtt]*.85f)*fs),rd=1-expf(-3.2f/(tm(Q_[pDec]+.20f)*fs)),rr=1-expf(-4.5f/(tm(Q_[pRel])*fs)),su=Q_[pSus],lr=.08f*powf(110,Q_[pLfo])/fs,gl=Q_[pGlide]>.01f?1-expf(-1/((.004f+.16f*Q_[pGlide]*Q_[pGlide])*fs)*32):1;
  const float lf=SIN(lp);lp+=lr*n;if(lp>=2)lp-=2;float top=0;
  for(auto&q:v){if(q.env<=0&&!q.on)continue;q.f+=gl*(q.ft-q.f);const float vib=lf*(Q_[pVib]+modw*.4f)*.55f*std::min(1.f,q.clk);q.clk=q.on?std::min(1.f,q.clk+n/(fs*.45f)):q.clk;float pd=w==7?q.pe*q.pe*9*Q_[pColor]+q.pe*2:0;q.pe*=expf(-n/(fs*.018f));const float note=q.f+bend+vib+pd,hz=mtof(note),dtb=std::min(.45f,hz/fs);
   float co=Q_[pCut]*9.4f+(q.f-60)*.035f+Q_[pEnv]*5.2f*q.fe+(q.vel-.6f)*Q_[pTrk]*2.2f+lf*Q_[pWob]*2.4f;float fc=clampf(32*exp2f(co),30,fs*.42f);const float g=tanf(PIf*fc/fs),k=1.42f-1.28f*Q_[pRes];const float va=1-Q_[pTrk]*.75f*(1-q.vel);
   for(int i=0;i<n;i++){if(q.on){if(q.st==0){q.env+=ra;if(q.env>=1){q.env=1;q.st=1;}}else q.env+=rd*(su-q.env);}else q.env-=rr*(q.env+.0004f);if(q.env<=0&&!q.on){q.env=0;q.clk=0;break;}
    q.fe+=(q.st==0&&q.on&&q.fe<1?ra*1.2f:rd*(0-q.fe));if(q.fe>1)q.fe=1;float a,b;osc(q,w,dtb,a,b);if(Q_[pCut]<.985f){a=q.l[1].lp(q.l[0].lp(a,g,1.55f),g,k);b=q.r[1].lp(q.r[0].lp(b,g,1.55f),g,k);}float e=q.env*q.env*(3-2*q.env)*va;oL[i]+=a*e;oR[i]+=b*e;}
   if(q.env>0&&q.on)top=std::max(top,(float)q.note);if(q.env<=1e-5f&&!q.on)q.env=0;}
  P_[oNote]=top;float mx=0;const float fx=Q_[pFxOn];
  for(int i=0;i<n;i++){float l=hpo[0].p(oL[i])*gain,r=hpo[1].p(oR[i])*gain;
   float dr=s[0].p(fx*Q_[pDrv]);if(dr>.002f){float d=1+9*dr*dr+2*dr;auto f=[&](float x){x*=d;return (tanhf(x+.15f*dr)-tanhf(.15f*dr))/(1+.42f*(d-1));};l=f(l);r=f(r);}
   float bi=s[1].p(fx*Q_[pBit]);if(bi>.002f){bp+=clampf(1-bi*.93f,.03f,1)*48000/fs;if(bp>=1){bp-=floorf(bp);float qn=exp2f(13-8.5f*bi);hold[0]=roundf(l*qn)/qn;hold[1]=roundf(r*qn)/qn;}l+=(hold[0]-l)*std::min(1.f,bi*3);r+=(hold[1]-r)*std::min(1.f,bi*3);}
   float c=s[2].p(fx*Q_[pCho]);if(c>.001f){ch.put(.5f*(l+r));cp+=.42f/fs;if(cp>1)cp-=1;float a1=ch.at((.0085f+.0034f*SIN(cp))*fs),a2=ch.at((.0112f+.0038f*SIN(cp+.33f))*fs),a3=ch.at((.0146f+.0030f*SIN(cp*1+.66f))*fs);l=l*(1-.25f*c)+(a1+.6f*a3)*c*.55f;r=r*(1-.25f*c)+(a2+.6f*a3)*c*.55f;}
   float wd=s[3].p(Q_[pWid])*2;if(fx>.5f){float m=.5f*(l+r),sd=.5f*(l-r)*std::min(wd,1.6f);l=m+sd;r=m-sd;}
   {float wm=s[4].p(Q_[pWarm]);if((ctl&63)==0){wa[0].set(Q_[pWarm]);wa[1].set(Q_[pWarm]);}l=wa[0].p(l,wm);r=wa[1].p(r,wm);}
   float sn=Q_[pSpcOn],dm=s[5].p(sn*Q_[pDly]),rx=s[6].p(sn*Q_[pRev]);float d=dt.p(Q_[pTime]*.001f*fs);float e1=dl[0].at(d),e2=dl[1].at(d),lc=1-expf(-2*PIf*3600/fs);dlp[0]+=lc*(e1-dlp[0]);dlp[1]+=lc*(e2-dlp[1]);dl[0].put(soft7(dh[0].p(.5f*(l+r)*sn+dlp[1]*(.25f+.4f*dm))));dl[1].put(soft7(dh[1].p(dlp[0])));
   float wl=0,wr=0;rv.tick((l+dlp[0]*dm)*rx,(r+dlp[1]*dm)*rx,.12f+.85f*Q_[pSize],wl,wr);l+=(dlp[0]*.8f+dlp[1]*.2f)*dm+wl*.8f;r+=(dlp[1]*.8f+dlp[0]*.2f)*dm+wr*.8f;
   float og=s[7].p(out);l*=og;r*=og;{float z=std::max(fabsf(l),fabsf(r)),t=z>.89f?.89f/z:1.f;if(t<limG)limG=t;else limG+=(1-limG)*.00012f*48000/fs;l*=limG;r*=limG;}mx=std::max(mx,std::max(fabsf(l),fabsf(r)));oL[i]=l;oR[i]=r;ctl++;}
  P_[oLevel]=std::max(mx,P_[oLevel]*powf(.5f,n/(fs*.12f)));}
};
}
