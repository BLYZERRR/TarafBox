// GENERATO da tobe.hpp per Jam
#pragma once
#include "dsp.hpp"
#include "tobe_nucleo.hpp"
// Mix batteria - motore (indipendente dal framework). Tutto a latenza zero
namespace bt{
using namespace tb;
struct Tobe{float fs=48000,P_[kNumAll],Q_[kNumAll];bool first=true;Biq hp[2],low[2],mud[2],snp[2],air[2],sc,us[2][2],ds[2][2],rvh[2];Reverb rv;Warm wa[2];Sm s[10];float ef=0,es=0,tg=1,bf=0,bs=0,ce=0,gr=0,grO=0,limG=1,last[6],tail=0,tt=1,hold[2]={0,0},bp=0,gate=0,gt=0;int ctl=0;
 void init(float f){fs=f;for(int i=0;i<kNumAll;i++)P_[i]=Q_[i]=PI[i].def;first=true;for(auto&x:last)x=-99;rv.init(f);for(auto&x:wa)x.init(f);for(auto&x:s)x.t(18,f);sc.hp(95,.6f,f);for(int c=0;c<2;c++){us[c][0].lp(f*.42f,.54f,f*2);us[c][1].lp(f*.42f,1.31f,f*2);ds[c][0]=us[c][0];ds[c][1]=us[c][1];rvh[c].hp(190,.7f,f);}ef=es=bf=bs=ce=gr=0;tg=limG=tt=1;tail=gate=gt=0;ctl=0;}
 static float d2(float d){return expf(d*.11512925f);}
 void sync(){if(first){memcpy(Q_,P_,sizeof Q_);first=false;}else for(int k=0;k<kNumIn;k++){if(PI[k].opt)Q_[k]=P_[k];else{float d=P_[k]-Q_[k],m=k==pSize?.0025f:1e9f;Q_[k]+=fabsf(d)<1e-4f*(PI[k].mx-PI[k].mn)?d:clampf(d*std::min(1.f,.16f*48000/fs),-m,m);}}
  float e=Q_[pEqOn];float c[6]={Q_[pClnOn]>.5f?Q_[pLoCut]:20.f,Q_[pLow]+e,Q_[pMud]+e,Q_[pSnap]+e,Q_[pAir]+e,0};if(memcmp(c,last,sizeof c)){memcpy(last,c,sizeof c);for(int i=0;i<2;i++){hp[i].hp(c[0],.7f,fs);low[i].pk(66,.75f,e*(Q_[pLow]-.5f)*18,fs);mud[i].pk(330,.8f,e*(Q_[pMud]-.5f)*18,fs);snp[i].pk(3100,.6f,e*(Q_[pSnap]-.5f)*15,fs);air[i].hs(8500,e*(Q_[pAir]-.5f)*18,fs);}}}
 float shape(float x,float st,float cl){float d=1+5*st*st+1.2f*st;float y=x*d;y=(tanhf(y+.1f*st)-tanhf(.1f*st))/(1+.5f*(d-1));y=x+(y-x)*std::min(1.f,st*3);if(cl>.001f){float t=.95f-.25f*cl,g=1+2.2f*cl;y*=g;float z=fabsf(y);if(z>t){float h=t+(1-t)*tanhf((z-t)/(1-t));y=y<0?-h:h;}y*=1-.10f*cl;}return y;}
 void process(const float*iL,const float*iR,float*oL,float*oR,int n){while(n>0){int m=std::min(n,32);sync();run32(iL,iR,oL,oR,m);iL+=m;iR+=m;oL+=m;oR+=m;n-=m;}}
 void run32(const float*iL,const float*iR,float*oL,float*oR,int n){const float k=48000/fs,in=d2(Q_[pInput]),out=Q_[pTuner]>.5f?0:d2(Q_[pOut]);float mx=0;const int rt=(int)(Q_[pRType]+.5f);
  for(int i=0;i<n;i++){float l=iL[i],r=iR[i];if(!(fabsf(l)<50))l=0;if(!(fabsf(r)<50))r=0;l=hp[0].p(l*in);r=hp[1].p(r*in);float e=std::max(fabsf(l),fabsf(r));mx=std::max(mx,e);
   // asciuga: dopo il colpo accorcia la coda
   {float a=Q_[pClnOn]*Q_[pTail];tail+=(e>tail?.2f:.00035f*k)*(e-tail);float lg=20*log10f(tail+1e-5f),sl=20*log10f(es+1e-5f);float g=a>.01f?d2(-a*26*clampf((-26-std::min(lg,sl))/22+a*.3f,0,1)):1;tt+=.01f*k*(g-tt);l*=tt;r*=tt;}
   // transienti: differenza fra inseguitore rapido e lento
   ef+=(e>ef?.12f*k:.0016f*k)*(e-ef);es+=(e>es?.0035f*k:.0016f*k)*(e-es);bf+=(e>bf?.03f*k:.0010f*k)*(e-bf);bs+=(e>bs?.03f*k:.00016f*k)*(e-bs);{float on=Q_[pTrOn];float da=clampf(20*log10f((ef+1e-4f)/(es+1e-4f)),0,14)/14,db_=clampf(20*log10f((bs+1e-4f)/(bf+1e-4f)),0,18)/18;float g=on*(da*(Q_[pAtk]-.5f)*26+db_*(Q_[pBodyT]-.5f)*24);tg+=.06f*k*(d2(clampf(g,-18,12))-tg);l*=tg;r*=tg;}
   l=air[0].p(snp[0].p(mud[0].p(low[0].p(l))));r=air[1].p(snp[1].p(mud[1].p(low[1].p(r))));
   // compressore in parallelo, la cassa non lo fa pompare
   {float c=Q_[pComp],z=fabsf(sc.p(.5f*(l+r)));float at=1-expf(-1/((.0005f+.030f*Q_[pPunch])*fs));ce+=(z>ce?at:.0004f*k)*(z-ce);float o=20*log10f(ce+1e-6f)-(-14-20*c);float q=o<-4?0:o>4?o:(o+4)*(o+4)/16;float g=std::max(-26.f,-q*(.5f+.4f*c));gr+=(g<gr?.15f:.012f)*(g-gr);float mixr=Q_[pCmix]*Q_[pCmpOn],mk=d2(gr+8.5f*c);float t=1-mixr+mk*mixr;t/=1+.35f*mixr*c;l*=t;r*=t;grO=std::max(grO*.99995f,-gr/24*mixr);}
   // carattere, a doppia frequenza
   {float on=Q_[pChOn],st=s[0].p(on*Q_[pSat]),cl=s[1].p(on*Q_[pClip]),lo=s[2].p(on*Q_[pLofi]);if(st>.001f||cl>.001f){float*ch[2]={&l,&r};for(int c=0;c<2;c++){float y=0;for(int h=0;h<2;h++){float u=us[c][1].p(us[c][0].p(h?0:*ch[c]*2));y=ds[c][1].p(ds[c][0].p(shape(u,st,cl)));}*ch[c]=y;}}
    if(lo>.002f){bp+=clampf(1-lo*.9f,.06f,1)*48000/fs;if(bp>=1){bp-=floorf(bp);float q=exp2f(13-7*lo);hold[0]=roundf(l*q)/q;hold[1]=roundf(r*q)/q;}float m=std::min(1.f,lo*3);l+=(hold[0]-l)*m;r+=(hold[1]-r)*m;}}
   {float w=s[3].p(Q_[pWarm]);if((ctl&63)==0){wa[0].set(Q_[pWarm]);wa[1].set(Q_[pWarm]);}l=wa[0].p(l,w);r=wa[1].p(r,w);}
   float rx=s[4].p(Q_[pSpcOn]*Q_[pRev]);if(rx>.0005f){float wl=0,wr=0;float sz=rt==0?.03f+.25f*Q_[pSize]:rt==1?.2f+.6f*Q_[pSize]:.55f;rv.tick(rvh[0].p(l)*rx,rvh[1].p(r)*rx,sz,wl,wr);if(rt==2){if(ef>es*1.35f&&ef>.05f)gate=(.09f+.32f*Q_[pSize])*fs;else if(gate>0)gate-=1;float tgt=gate>0?1.f:0.f;gt+=(tgt>gt?.01f:.004f)*k*(tgt-gt);wl*=gt*1.5f;wr*=gt*1.5f;}l+=wl*.8f;r+=wr*.8f;}
   float og=s[5].p(out);l*=og;r*=og;{float z=std::max(fabsf(l),fabsf(r)),t=z>.97f?.97f/z:1.f;if(t<limG)limG=t;else limG+=(1-limG)*.0006f*k;l*=limG;r*=limG;}oL[i]=l;oR[i]=r;ctl++;}
  P_[oLevel]=std::max(mx,P_[oLevel]*powf(.5f,n/(fs*.12f)));P_[oGr]=grO;P_[oNote]=0;}
};
}
