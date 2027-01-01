// Voce - motore audio (indipendente dal framework)
#pragma once
#include "dsp.hpp"
#include "voce_params.hpp"
namespace tb{
inline float soft7(float x){float z=fabsf(x);if(z<.7f)return x;float y=.7f+.28f*tanhf((z-.7f)/.28f);return x<0?-y:y;}
// Cambio di altezza per voce sola: testina che scorre e salta di periodi interi, in dissolvenza. Ritardo fisso e breve
struct Shift{Line*b;float d=0,fs=48000,lat=480,x=1,d2=0,xs=0;void init(Line*l,float f,float latS){b=l;fs=f;lat=latS;d=d2=latS;x=1;}
 float tick(float ratio,float per){ // per = periodo in campioni, 0 se non c'e' nota
  if(per<=0){ratio=1;per=.006f*fs;}d+=1-ratio;if(x<1)d2+=1-ratio;
  if(x>=1){float lo=lat-.55f*per,hi=lat+.55f*per;if(d<std::max(2.f,lo)||d>hi){float n=d<lo||d<2?1:-1;d2=d;d+=n*per;if(d<2)d=2+per;x=0;xs=1/std::max(.0015f*fs,std::min(per*.9f,.008f*fs));}}
  float y=b->at(cub(d));if(x<1){float w=x*x*(3-2*x);y=rd(d)*w+rd(d2)*(1-w);x+=xs;}else y=rd(d);return y;}
 static float cub(float q){return q;}
 float rd(float q)const{int i=(int)q;float f=q-i;auto B=[&](int k){return b->b[(b->w-1-i-k)&b->m];};float a=i>0?B(-1):B(0),c=B(0),e=B(1),g=B(2);return c+.5f*f*(e-a+f*(2*a-5*c+4*e-g+f*(3*(c-e)+g-a)));}
};
struct Voce{float fs=48000,P_[kNumAll],Q_[kNumAll];bool first=true;Tracker tr;Line ln,dl[2],db;Shift sh,hm;Biq hp1,hp2,body,pres,air,ds1,ds2,dsHp,hm1,dh[2],rvHp[2];Reverb rv;Warm wa[2];Sm s[16],dt;float env=0,gg=0,corr=0,det=0,ce=0,cs=0,gr=0,de=0,limG=1,dlp[2]={0,0},ph1=0,ph2=.3f,last[8];int ctl=0;float per=0,held=0;bool open=false,half=false;float satz=0;
 int latency()const{return (int)lroundf(.0100f*fs);}
 void init(float f){fs=f;for(int i=0;i<kNumAll;i++)P_[i]=Q_[i]=PI[i].def;first=true;tr.init(f);ln.init((int)(f*.12f));db.init((int)(f*.06f));for(auto&x:dl)x.init((int)(f*1.2f));sh.init(&ln,f,.0100f*f);hm.init(&ln,f,.0100f*f);rv.init(f);for(auto&x:wa)x.init(f);for(auto&x:s)x.t(18,f);dt.t(120,f);dt.y=.375f*f;for(auto&x:last)x=-99;dsHp.hp(5200,.7f,f);for(auto&x:dh)x.hp(160,.7f,f);for(auto&x:rvHp)x.hp(180,.7f,f);env=gg=corr=ce=cs=gr=de=0;limG=1;ctl=0;per=held=0;hm1.hs(5000,-4,f);}
 void sync(){if(first){memcpy(Q_,P_,sizeof Q_);first=false;dt.y=Q_[pTime]*.001f*fs;}else for(int k=0;k<kNumIn;k++){if(PI[k].opt||k==pTime)Q_[k]=P_[k];else{float d=P_[k]-Q_[k],m=k==pSize?.0025f:1e9f;Q_[k]+=fabsf(d)<1e-4f*(PI[k].mx-PI[k].mn)?d:clampf(d*std::min(1.f,.16f*48000/fs),-m,m);}}
  float eq=Q_[pEqOn];float c[5]={Q_[pLoCut]*Q_[pClnOn],Q_[pBody]+eq,Q_[pPres]+eq,Q_[pAir]+eq,Q_[pDeess]};if(memcmp(c,last,sizeof c)){memcpy(last,c,sizeof c);float lc=std::max(20.f,c[0]);hp1.hp(lc,.54f,fs);hp2.hp(lc,1.31f,fs);body.pk(210,.7f,eq*(Q_[pBody]-.5f)*14,fs);pres.pk(3400,.7f,eq*(Q_[pPres]-.5f)*14,fs);air.hs(9000,eq*(Q_[pAir]-.5f)*16,fs);}}
 float target(float m){int k=(int)(Q_[pKey]+.5f),sc=(int)(Q_[pScale]+.5f);static const int M[3][12]={{1,1,1,1,1,1,1,1,1,1,1,1},{1,0,1,0,1,1,0,1,0,1,0,1},{1,0,1,1,0,1,0,1,1,0,1,0}};float b=m,bd=99;int c=(int)lroundf(m);for(int n=c-3;n<=c+3;n++)if(M[sc][((n-k)%12+12)%12]){float d=fabsf(n-m)-(n==(int)held?.18f:0);if(d<bd){bd=d;b=n;}}held=b;return b;}
 float harm(float note){int h=(int)(Q_[pHarm]+.5f);if(h==0)return 0;if(h==2)return 7;if(h==3)return 12;if(h==4)return -12;int k=(int)(Q_[pKey]+.5f),sc=(int)(Q_[pScale]+.5f),n=(int)lroundf(note);if(sc==0)return 4;static const int M[2][12]={{1,0,1,0,1,1,0,1,0,1,0,1},{1,0,1,1,0,1,0,1,1,0,1,0}};return M[sc-1][((n+4-k)%12+12)%12]?4:3;}
 void process(const float*iL,const float*iR,float*oL,float*oR,int n){while(n>0){int m=std::min(n,32);sync();run32(iL,iR,oL,oR,m);iL+=m;iR+=m;oL+=m;oR+=m;n-=m;}}
 void run32(const float*iL,const float*iR,float*oL,float*oR,int n){const float k48=48000/fs,in=db20(Q_[pInput]),out=Q_[pTuner]>.5f?0:db20(Q_[pOut]);float mx=0;const bool tun=Q_[pTunOn]>.5f;
  for(int i=0;i<n;i++){float a=iL[i],b=iR[i];if(!(fabsf(a)<50))a=0;if(!(fabsf(b)<50))b=0;eA+=.0005f*(a*a-eA);eB+=.0005f*(b*b-eB);float x=eB<eA*.02f?a:eA<eB*.02f?b:.5f*(a+b);x=hp2.p(hp1.p(x*in));float ax=fabsf(x);mx=std::max(mx,ax);
   env+=(ax>env?.02f:.00030f)*k48*(ax-env);if(tr.push(x,env,.0025f)){P_[oNote]=tr.voiced?ftom(tr.freq):env<.0025f?0:P_[oNote];if(tr.voiced){per=fs/tr.freq;float m=ftom(tr.freq);want=target(m)-m;hs=harm(want+m);}else per=0;}
   // espansore dolce prima di tutto: non trascina il rumore nel compressore
   float gt=Q_[pClnOn]*Q_[pGate];if(gt>.01f){float th=db20(-72+gt*44);if(env>th*1.5f)open=true;else if(env<th)open=false;gg+=(open?.02f:.00015f)*k48*((open?1.f:.06f)-gg);}else gg+=.02f*(1-gg);x*=gg;
   ln.put(x);{float sp=Q_[pSpd],tc=sp>.98f?.0006f:.004f+.16f*(1-sp)*(1-sp);float goal=per>0&&tun?want*Q_[pAmt]:0;corr+=(1-expf(-1/(tc*fs)))*(goal-corr);}
   if((ctl&7)==0){rA=exp2f(corr/12);rB=exp2f((corr+hs)/12);}float y=sh.tick(rA,per);float hl=s[0].p(Q_[pDblOn]*(Q_[pHarm]>.5f&&per>0?.5f:0.f));float h=hm.tick(rB,per);h=hl>1e-4f?hm1.p(h)*hl:0;
   // de-esser: abbassa solo la banda delle "s"
   {float q=dsHp.p(y);float z=fabsf(q);de+=(z>de?.05f:.0011f)*k48*(z-de);float am=Q_[pDeess]*Q_[pClnOn];float th=.065f*(1.5f-am);float g=de>th&&am>.01f?powf(th/de,am*.85f):1;y+=q*(g-1);}
   y=air.p(pres.p(body.p(y)));
   // compressore: rilevatore rapido + lento, ginocchio morbido, recupero automatico
   {float c=Q_[pComp],e=fabsf(y);float at=1-expf(-1/((.0008f+.024f*Q_[pPunch])*fs));ce+=(e>ce?at:.00026f*k48)*(e-ce);cs+=.00010f*k48*(e*1.5f-cs);float lv=20*log10f(std::max(ce,cs)+1e-6f),th=-14-20*c,o=lv-th,w=8;float r=o<-w/2?0:o>w/2?o:(o+w/2)*(o+w/2)/(2*w);float g=-r*(1-1/(1.5f+5*c));g=std::max(g,-24.f);gr+=(g<gr?.1f:.01f)*(g-gr);float mixr=Q_[pCmix]*Q_[pCmpOn];float mk=(2.5f+11*c);y=y*(1-mixr)+y*db20(gr+mk)*mixr;float gm=-gr/24;grO=std::max(grO*.99995f,gm*mixr);}
   {float st=s[1].p(Q_[pDblOn]*Q_[pSat]);if(st>.002f){float d=1+7*st*st+2*st;float u=.5f*(y+satz);satz=y;auto f=[&](float q){q*=d;return tanhf(q+.12f*st)-tanhf(.12f*st);};float z=.5f*(f(u)+f(y))/(1+.55f*(d-1));y=y*(1-std::min(1.f,st*2.5f))+z*std::min(1.f,st*2.5f);}else satz=y;}
   float l=y+h*.75f,r=y+h*.75f;db.put(y+h*.3f);float w=s[2].p(Q_[pDblOn]*Q_[pDbl]);if(w>.001f){ph1+=.31f/fs;if(ph1>1)ph1-=1;ph2+=.43f/fs;if(ph2>1)ph2-=1;float a1=db.at((.0165f+.0022f*sinf(2*PIf*ph1))*fs),a2=db.at((.0247f+.0026f*sinf(2*PIf*ph2))*fs);l+=a1*w*.72f-a2*w*.10f;r+=a2*w*.72f-a1*w*.10f;float c=1-.22f*w;l*=c;r*=c;}
   {float wm=s[3].p(Q_[pWarm]);if((ctl&63)==0){wa[0].set(Q_[pWarm]);wa[1].set(Q_[pWarm]);}l=wa[0].p(l,wm);r=wa[1].p(r,wm);}
   float sn=Q_[pSpcOn],dm=s[4].p(sn*Q_[pDly]),rx=s[5].p(sn*Q_[pRev]);float d=dt.p(Q_[pTime]*.001f*fs);float e1=dl[0].at(d),e2=dl[1].at(d),lc=1-expf(-2*PIf*3800/fs);dlp[0]+=lc*(e1-dlp[0]);dlp[1]+=lc*(e2-dlp[1]);dl[0].put(soft7(dh[0].p(.5f*(l+r)*sn+dlp[1]*(.25f+.4f*dm))));dl[1].put(soft7(dh[1].p(dlp[0])));
   float wl=0,wr=0;rv.tick(rvHp[0].p(l*rx+dlp[0]*dm*rx),rvHp[1].p(r*rx+dlp[1]*dm*rx),.15f+.8f*Q_[pSize],wl,wr);l+=(dlp[0]*.8f+dlp[1]*.2f)*dm+wl*.8f;r+=(dlp[1]*.8f+dlp[0]*.2f)*dm+wr*.8f;
   float og=s[6].p(out);l*=og;r*=og;{float z=std::max(fabsf(l),fabsf(r)),t=z>.89f?.89f/z:1.f;if(t<limG)limG=t;else limG+=(1-limG)*.00012f*k48;l*=limG;r*=limG;}oL[i]=l;oR[i]=r;ctl++;}
  P_[oLevel]=std::max(mx,P_[oLevel]*powf(.5f,n/(fs*.12f)));P_[oGr]=grO;}
 static float db20(float d){return expf(d*.11512925f);}float eA=0,eB=0,want=0,hs=0,rA=1,rB=1,grO=0;
};
}
