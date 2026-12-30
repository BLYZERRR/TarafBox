// TarafBox - motore audio (indipendente dal framework)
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
 float buf[N];float freq=0,cand=0,clar=1;int candN=0;bool voiced=false;
 void init(float fs){dec=std::max(1,(int)lroundf(fs/12000));fsd=fs/dec;l1.lp(1900,.54f,fs);l2.lp(1900,1.3f,fs);memset(ring,0,sizeof ring);cnt=hop=0;freq=0;voiced=false;}
 float dsOut=0;bool dsNew=false;
 bool push(float x,float env,float thr){ // true quando c'e' una nuova stima
  x=l2.p(l1.p(x));dsNew=false;if(++cnt<dec)return false;cnt=0;ring[wp]=x;wp=(wp+1)%N;dsOut=x;dsNew=true;
  if(++hop<56)return false;hop=0;
  if(env<thr){voiced=false;candN=0;clar=1;return true;}
  int T=std::min(W-2,(int)(fsd/72));int L=W-30+T;for(int i=0;i<L;i++)buf[i]=ring[(wp-L+i+2*N)%N];int w=L-T-1;
  float d[W+2];d[0]=1;float run=0;int mn=std::max(4,(int)(fsd/1450));
  for(int t=1;t<=T;t++){float s=0;for(int i=0;i<w;i++){float e=buf[i]-buf[i+t];s+=e*e;}run+=s;d[t]=run>1e-12f?s*t/run:1;}
  int best=-1;for(int t=mn;t<T;t++)if(d[t]<.14f){while(t+1<T&&d[t+1]<d[t])t++;best=t;break;}
  if(best<0){float m=1e9;for(int t=mn;t<T;t++)if(d[t]<m){m=d[t];best=t;}}
  clar=d[best];if(clar>.3f){voiced=false;candN=0;return true;}
  float a=d[best-1],b=d[best],c=d[best+1],den=a-2*b+c;float off=fabsf(den)>1e-9f?clampf(.5f*(a-c)/den,-.5f,.5f):0;
  float f=fsd/(best+off);
  if(cand>0&&fabsf(12*log2f(f/cand))<.8f)candN++;else candN=1;cand=f;
  bool near=freq>0&&voiced&&fabsf(12*log2f(f/freq))<1.5f;
  if(near||candN>=2){freq=f;voiced=true;}
  return true;}
};

// ---------------------------------------------------------------- strumenti
enum{SAX=1,CLAR,TAMB,VIOL,TROM,NAI,FISA,ORGA,SYN};
static const int TS=2048,NB=3,NO=8;
struct Tables{
 std::vector<float> t;
 static float h(int in,int n,float b){switch(in){
  case SAX:{float s=n==1?.75f:powf(n,-(1.55f-.75f*b));return s*(n==2?1.15f:1);}
  case CLAR:{float s=powf(n,-(1.5f-.6f*b));if(n%2==0)s*=n<6?.05f:(n<10?.25f:.55f);return s;}
  case VIOL:return powf(n,-(1.25f-.35f*b))*(n%5==0?.6f:1);
  case TROM:{float c=2.5f+9*b;return n<c?1/(1+.12f*n):expf(-(n-c)/(1.5f+3*b))/(1+.12f*n);}
  case NAI:{static const float a[]={1,.10f,.16f,.03f,.04f,.01f};return n<=6?a[n-1]*(n==1?1:.6f+b):0;}
  case FISA:return powf(n,-(1.0f-.25f*b))*(n%2?1:.8f)*(n>24?expf(-(n-24)/10.f):1);
  case ORGA:{switch(n){case 1:return .8f;case 2:return .9f;case 3:return .7f;case 4:return .45f;case 6:return .15f+.3f*b;case 8:return .12f+.35f*b;}return 0;}
  case SYN:return powf(n,-(1.5f-.6f*b));}return 0;}
 void init(float fs){t.assign(10*NB*NO*TS,0);std::vector<float>sn(TS);for(int i=0;i<TS;i++)sn[i]=sinf(2*PIf*i/TS);
  for(int in=1;in<10;in++){if(in==TAMB)continue;for(int b=0;b<NB;b++)for(int o=0;o<NO;o++){float top=65.4f*powf(2,o);int H=std::min(90,std::max(1,(int)(std::min(fs*.45f,17000.f)/top)));
   float*q=&t[((in*NB+b)*NO+o)*TS];float e=0;for(int n=1;n<=H;n++){float a=h(in,n,b*.5f);if(a<1e-4f)continue;e+=a*a;int ph=(n*n*397)%TS;if(in==CLAR||in==SYN)ph=0;for(int i=0;i<TS;i++)q[i]+=a*sn[(i*n+ph)&(TS-1)];}
   float g=.5f/sqrtf(e*.5f+1e-9f);for(int i=0;i<TS;i++)q[i]*=g;}}}
 float rd(int in,float b,int o,float ph)const{float bb=clampf(b,0,1)*1.999f;int bi=(int)bb;float bf=bb-bi;const float*q=&t[((in*NB+bi)*NO+o)*TS],*r=q+NO*TS;
  float x=ph*TS;int i=(int)x;float f=x-i;i&=TS-1;int j=(i+1)&(TS-1);float A=q[i]+f*(q[j]-q[i]);if(bi>=NB-1)return A;float B=r[i]+f*(r[j]-r[i]);return A+bf*(B-A);}
};
struct Voice{ // strumento a suono continuo
 const Tables*T=0;float fs=48000;int in=SAX;Biq fm[4],nz;float ph[3]={0,.33f,.66f};float f=220,ft=220,amp=0,at=0,vp=0,ve=0,age=0,scoop=0,br=0;int o=2;Rng r;float gl=0,gA=.002f;int k=0;float inc[3]={0,0,0};float lesl=0;
 void init(const Tables*t,float s,int seed){T=t;fs=s;r.s=seed*7919+13;set(SAX,true);amp=at=0;}
 void set(int i,bool force=false){if(i==in&&!force)return;in=i;for(auto&b:fm)b=Biq();float s=fs;
  switch(i){
   case SAX:fm[0].pk(560,1.4f,6,s);fm[1].pk(1350,2,5,s);fm[2].pk(2900,2,4,s);fm[3].lp(6500,.6f,s);nz.bp(2600,.7f,s);break;
   case CLAR:fm[0].pk(1500,1.5f,3,s);fm[1].pk(3200,2,3,s);fm[3].lp(6000,.6f,s);nz.bp(3000,.8f,s);break;
   case VIOL:fm[0].pk(290,3,5,s);fm[1].pk(480,3,4,s);fm[2].pk(2700,1.2f,6,s);fm[3].lp(9000,.6f,s);nz.bp(4200,.8f,s);break;
   case TROM:fm[0].pk(1250,1.3f,5,s);fm[1].pk(2500,1.5f,2,s);fm[3].lp(9000,.6f,s);nz.bp(1800,.7f,s);break;
   case NAI:nz.bp(1500,.6f,s);break;
   case FISA:fm[0].pk(700,1,3,s);fm[1].pk(1900,1.2f,3,s);fm[3].lp(8000,.6f,s);nz.bp(3000,.7f,s);break;
   case ORGA:fm[3].lp(6000,.6f,s);nz.bp(4000,.7f,s);break;
   default:fm[3].lp(5000,.7f,s);nz.bp(4000,.7f,s);}}
 void onset(){age=0;ve=0;scoop=in==SAX?-.55f:in==CLAR?-.25f:in==TROM?-.35f:in==VIOL?-.2f:in==NAI?-.5f:0;}
 void target(float freq,float a){ft=clampf(freq,30,4000);at=a;if(amp<.003f)f=ft;}
 float tick(float expr,float vib){
  if(amp<1e-5f&&at<=0)return 0;
  if((k++&15)==0){float dt=16/fs;age+=dt;ve=clampf((age-.18f)*3.5f,0,1);scoop*=expf(-dt/.028f);
   float gt=in==ORGA||in==FISA?.004f:.011f;f+=(1-expf(-dt/gt))*(ft-f);
   float rate=in==VIOL?5.9f:in==NAI?5.3f:in==ORGA?6.4f:5.1f;vp+=rate*dt*(1+.06f*r.b());if(vp>1)vp-=1;float v=sinf(2*PIf*vp);
   float dep=vib*(in==VIOL?.55f:in==CLAR?.22f:in==ORGA||in==FISA?.12f:.42f)*(in==ORGA?1:ve);
   gl=v*vib*(in==ORGA?1:ve);float semi=scoop+v*dep+.02f*r.b();float ff=f*powf(2,semi/12);
   float dt3=in==FISA?.0045f:in==SYN?.005f:in==ORGA?.0f:0;inc[0]=ff/fs;inc[1]=ff*(1+dt3)/fs;inc[2]=ff*(1-dt3*.9f)/fs;
   o=0;float top=65.4f;while(top<ff*.98f&&o<NO-1){top*=2;o++;}
   float atk=in==SYN||in==ORGA?.006f:in==VIOL?.045f:in==FISA?.02f:.018f;gA=1-expf(-1/(fs*(at>amp?atk:.05f)));}
  amp+=gA*(at-amp);float b=clampf(amp*(.55f+.7f*expr),0,1);float x=0;int nv=in==FISA||in==SYN?3:1;
  for(int i=0;i<nv;i++){ph[i]+=inc[i];if(ph[i]>=1)ph[i]-=1;x+=T->rd(in,b,o,ph[i]);}if(nv==3)x*=.6f;
  float n=nz.p(r.b());float chiff=expf(-age*35);
  switch(in){
   case SAX:br+=.02f*(r.b()-br);x*=1+br*expr*2.2f;x+=n*(.10f+.35f*expr)*(.35f+chiff);x=tanhf(x*(1+.8f*expr))*.85f;break;
   case CLAR:x+=n*expr*(.06f+.3f*chiff);break;
   case VIOL:br+=.05f*(r.b()-br);x*=1+br*(.5f+expr);x+=n*(.04f+.14f*expr+.5f*chiff*expr);break;
   case TROM:x+=n*chiff*.25f;x*=1+.12f*gl;break;
   case NAI:x*=1+.35f*gl;x+=n*(.10f+.55f*expr)*(.45f+1.6f*chiff);break;
   case FISA:x*=1+.1f*gl;break;
   case ORGA:x*=1+.25f*gl;x+=n*chiff*.4f*expr;x=tanhf(x*(1+2*expr))/(1+.7f*expr);break;}
  for(auto&q:fm)x=q.p(x);
  return x*amp;}
};
struct Cimbalom{ // țambal: corde doppie martellate
 struct S{std::vector<float>a,b;int la=1,lb=1,ia=0,ib=0;float fa=0,fb=0,za=0,zb=0,aa=0,ab=0,g=.99f,d=.5f,lev=0,pan=0,knock=0;int left=0;};
 static const int NV=12;S s[NV];int nx=0;float fs=48000;Rng r;Biq body,body2;Biq wood;float dampA=1;
 void init(float f){fs=f;for(auto&v:s){v.a.assign((int)(f/40)+8,0);v.b=v.a;v.left=0;}body.pk(240,1.2f,4,f);body2.pk(2400,.8f,3,f);wood.bp(700,1.5f,f);}
 void strike(float f,float vel){S&v=s[nx];nx=(nx+1)%NV;f=clampf(f,50,2500);
  float T60=clampf(4.2f*powf(220/f,.45f),.5f,6);v.g=powf(.001f,1/(f*T60));v.d=.12f+.16f*(1-vel);
  auto fill=[&](std::vector<float>&b,int&l,int&i,float&ap,float&z,float&za,float ff){float p=fs/ff-v.d;l=(int)(p-.3f);float fr=p-l;ap=(1-fr)/(1+fr);i=0;z=za=0;int hw=std::max(2,(int)(fs*(.00055f-.0003f*vel)));int pos=std::max(1,(int)(l*.13f));
   std::fill(b.begin(),b.end(),0.f);for(int k=0;k<hw&&k<l;k++){float e=sinf(PIf*(k+.5f)/hw)*vel*(1+.3f*r.b());b[k]+=e;b[(k+pos)%l]-=e*.8f;}
   float m=0;for(int k=0;k<l;k++)m+=b[k];m/=l;for(int k=0;k<l;k++)b[k]-=m;};
  fill(v.a,v.la,v.ia,v.fa,v.za,v.aa,f*1.0012f);fill(v.b,v.lb,v.ib,v.fb,v.zb,v.ab,f*.9986f);v.knock=vel*.5f;v.left=(int)(fs*T60);}
 float st(std::vector<float>&b,int l,int&i,float ap,float&z,float&ax,float&ay,float g,float d){float x=b[i];float y=(1-d)*x+d*z;z=x;float o=ap*(y-ay)+ax;ax=y;ay=o;b[i]=o*g;if(++i>=l)i=0;return x;}
 float ay1[NV]={0},ay2[NV]={0};
 float tick(){float o=0,kn=0;for(int i=0;i<NV;i++){S&v=s[i];if(v.left<=0)continue;if(--v.left<2000&&0){}
   o+=st(v.a,v.la,v.ia,v.fa,v.za,v.aa,ay1[i],v.g*dampA,v.d)+.8f*st(v.b,v.lb,v.ib,v.fb,v.zb,v.ab,ay2[i],v.g*dampA,v.d);
   if(v.knock>1e-4f){kn+=v.knock*r.b();v.knock*=.9965f;}}
  return body2.p(body.p(o*1.6f+wood.p(kn)*.5f));}
};


}
#include "sampler.hpp"
namespace tb{
struct Player{ // campioni reali + organo/synth + țambal
 Voice v;SampV s;Shots t;Cimbalom c;int in=0;float cf=0,cv=0;bool held=false;float tr=0;Rng r;int kind()const{return in<=0?0:in==TAMB?1:in>=ORGA?2:3;}
 void init(const Tables*T,float fs,int seed){v.init(T,fs,seed);s.init(fs,seed);t.init(fs);c.init(fs);r.s=seed*31+7;held=false;}
 void set(int i){if(i==in)return;off();in=i;if(kind()==2)v.set(i);else if(kind()==3)s.set(i);}
 void strike(float f,float a){t.note(3,ftom(f)+.03f*r.b(),a,-.1f+.2f*r.u(),0,1);c.strike(f,a*.8f);}
 void on(float f,float a){cf=f;cv=a;held=true;switch(kind()){case 1:strike(f,clampf(a,.1f,1));tr=0;break;case 2:v.target(f,a);v.onset();break;case 3:s.on(f,a);}}
 void move(float f,float a){if(!held){on(f,a);return;}cv=a;switch(kind()){case 1:if(fabsf(12*log2f(f/cf))>.7f)on(f,a);break;case 2:cf=f;v.target(f,a);break;case 3:cf=f;s.move(f,a);}}
 void off(){if(held&&kind()==1)t.choke(1,900);held=false;v.at=0;s.at=0;}
 float tick(float ex,float vib){switch(kind()){case 0:return 0;case 2:return v.tick(ex,vib)*.8f;case 3:return s.tick(ex,vib)*.8f;}
  c.dampA=held?1.f:.9985f;if(held&&ex>.25f){tr+=(9+5*ex)/c.fs;if(tr>=1){tr-=1;strike(cf,clampf(cv*(.28f+.35f*ex)*(.82f+.36f*r.u()),.06f,1));}}float a=0,b=0;t.tick(a,b);return (a+b)*.62f+c.tick()*.16f;}
};
// ---------------------------------------------------------------- band
struct Style{int spb,steps;float swing;const char*kick,*snare,*hat,*open,*bass,*chord;int chInst;int bars;int pr[2][12][2];int scale;int kit,bassI;};
// accordi: {semitoni dalla tonica, tipo} 0 magg 1 min 2 dom7 3 min7 4 maj7
static const Style ST[8]={
 {4,16,0,"X.....x.X.x.....","....X.......X...","x.x.x.x.x.x.x.x.","..............x.","1.1.1.1.1.1.1.5.","X.....x...x.....",13,4,{{{0,0},{7,0},{9,1},{5,0}},{{0,1},{8,0},{3,0},{10,0}}},0,1,10},
 {3,12,0,"X.....X..x..","...X.....X..","d..d.dd..d.d","............","1..3..5..6..","...x.x...x.x",12,12,{{{0,2},{5,2},{0,2},{0,2},{5,2},{5,2},{0,2},{0,2},{7,2},{5,2},{0,2},{7,2}},{{0,3},{5,3},{0,3},{0,3},{5,3},{5,3},{0,3},{0,3},{8,0},{7,2},{0,3},{7,2}}},1,0,11},
 {4,16,.12f,"X..x..X...x..x..","....X..o.o..X..o","xxxxxxxxxxxxxxxx","......x.........","1..1..8...1.7.5.","..x..x....x..x..",12,4,{{{0,2},{0,2},{5,2},{0,2}},{{0,3},{0,3},{5,2},{0,3}}},1,0,10},
 {4,16,0,"X...X...X...X...","..x...x...x...x.","x.o.x.oox.o.x.oo","................","1...5...1...5...","..X...X...X...X.",TAMB,8,{{{0,0},{0,0},{7,2},{0,0},{5,0},{0,0},{7,2},{0,0}},{{0,1},{0,1},{7,2},{0,1},{5,1},{0,1},{7,2},{0,1}}},2,0,11},
 {4,14,0,"X...X...X.....","..x...x....x.x","x.x.x.x.x.x.x.","..............","1...5...1...5.","..X...X...X.x.",TAMB,8,{{{0,0},{0,0},{5,0},{0,0},{7,2},{7,2},{0,0},{0,0}},{{0,1},{0,1},{5,1},{0,1},{7,2},{7,2},{0,1},{0,1}}},2,0,11},
 {4,16,.1f,"........X.......","........X.....o.","x.x.x.x.x.x.x.x.","..............x.","1.....1.5..3....","....X.......X...",ORGA,4,{{{0,0},{0,0},{5,0},{7,0}},{{0,1},{0,1},{5,1},{7,1}}},0,1,10},
 {4,16,0,"X..xX..xX..xX..x","r..r..r...r..r..","x.x.x.x.x.x.x.x.","................","1.....5.5.....1.","x..x..x...x..x..",12,8,{{{0,4},{0,4},{2,2},{2,2},{2,3},{7,2},{0,4},{7,2}},{{0,3},{0,3},{5,3},{5,3},{2,3},{7,2},{0,3},{7,2}}},0,0,11},
 {4,16,0,"X.xxX.xxX.xxX.xx","....X.......X...","x...x...x...x...","x...............","1.111.111.111.11","X..x..X..x..X.x.",14,4,{{{0,0},{0,0},{8,0},{10,0}},{{0,1},{0,1},{8,0},{1,0}}},0,1,10}};
static const int CHT[5][4]={{0,4,7,12},{0,3,7,12},{0,4,7,10},{0,3,7,10},{0,4,7,11}};
struct Note{int deg;float t,d;};
struct Engine{
 float fs=48000;float P_[kNumAll];Tables T;Rng rng;
 // ingresso
 float eL=0,eR=0,envF=0,envS=0,env=0,gateG=0;Tracker tr;Biq hpIn;int refr=0;float compE=0;
 // ampli
 Biq ampHp,tLo,tMid,tHi,brt,clA,clB,dcB,dU,dD,dU2,dD2,ton,dHp;float lastTone[8]={-9};Lstm net,ts;Cab cab;int curAmp=-1;float ampFade=0,afs=48000;bool half=false;int hc=0;float hy=0;Line dbl;float dbp=0;Biq wahF;float wahE=0;int ctl=0;
 // effetti
 Line modL,dlL,dlR;Reverb rvb;Octave oct;Warm waL,waR;Biq vLo,vHi;float shz=0;Biq dhL,dhR;float wow=0;float mph=0,ap[2][6]={{0}},apz[2][6]={{0}},pfb[2]={0,0};Sm dt,sm[16];float dlp[2]={0,0};
 // trasformazione
 Player main_,harm_,solo;Voice cho[4];Shots dr,ba,cs;int rrc=0;float vsm=1;int unv=0;float peak=.1f;
 // band
 double pos=0;int lastStep=-1;float bpm=110;bool hostPlay=false;double hostBeat=0;float hostBpm=120;int key=9;bool minor=true;float zr[48],zi[48],cr[48],ci[48],chroma[12];float jamG=0;int curChord=0,curType=1;float offT[40];
 float chLv[16]={1,1,1,1.15f,1,1,1,1,.9f,1,1,1,1.2f,2.f,1.35f,1};
 // solista
 Note ph[64];int nph=0;float sil=0;bool userOn=false;int lastU=-99;double uStart=0;Note rp[64];int nrp=0;double rpT0=0;bool replying=false;int rpI=0;double noteEnd=0;int mel=7,dir=1,gapS=0;float soloAct=0;double absB=0;float chOff=0;
 void init(float f){fs=f;T.init(f);for(int i=0;i<kNumAll;i++)P_[i]=PI[i].def;tr.init(f);hpIn.hp(60,.7f,f);
  half=f>70000;afs=half?f/2:f;for(Biq*b:{&dU,&dD})b->lp(f*.21f,.54f,f);for(Biq*b:{&dU2,&dD2})b->lp(f*.21f,1.31f,f);curAmp=-1;cab.init(afs);ts.load(4);dcB.hp(18,.7f,afs);dbl.init(f*.05f);clA.pk(3500,.8f,-9,afs);clB.hs(7500,9,afs);dHp.hp(28,.7f,afs);
  modL.init(f*.05f);dlL.init(f*1.1f);dlR.init(f*1.1f);dhL.hp(130,.7f,f);dhR=dhL;rvb.init(f);oct.init(f);waL.init(f);waR.init(f);
  dt.t(120,f);dt.y=380*f/1000;for(auto&s:sm)s.t(15,f);main_.init(&T,f,1);harm_.init(&T,f,2);solo.init(&T,f,3);for(int i=0;i<4;i++)cho[i].init(&T,f,10+i);dr.init(f);ba.init(f);cs.init(f);
  for(int i=0;i<48;i++){float w=2*PIf*mtof(40+i)/tr.fsd,r=expf(-2*PIf*mtof(40+i)*.018f/tr.fsd);cr[i]=r*cosf(w);ci[i]=r*sinf(w);zr[i]=zi[i]=0;}for(auto&c:chroma)c=0;for(auto&x:lastTone)x=-9;lastStep=-1;pos=absB=0;}
 // ---- scale
 int scaleOf(int*o){static const int M[]={0,2,4,5,7,9,11},m[]={0,2,3,5,7,8,10},h[]={0,2,3,5,7,8,11},bl[]={0,3,5,6,7,10},bM[]={0,2,3,4,7,9};int k=ST[(int)P_[pStyle]].scale;const int*s;int n=7;
  if(k==1){s=minor?bl:bM;n=6;}else if(minor)s=k==2?h:m;else s=M;for(int i=0;i<n;i++)o[i]=s[i];return n;}
 int degToMidi(int d){int s[7];int n=scaleOf(s);int o=d>=0?d/n:-((n-1-d)/n);return 48+key+12*o+s[d-o*n]-(key>6?12:0);}
 int midiToDeg(int m){int best=0,bd=99;for(int d=-7;d<35;d++){int e=abs(degToMidi(d)-m);if(e<bd){bd=e;best=d;}}return best;}
 bool chordTone(int m){for(int i=0;i<4;i++)if(((m-key-curChord-CHT[curType][i])%12+24)%12==0)return true;return false;}
 void detectKey(){if(P_[pKey]>.5f){key=(int)(P_[pKey]+.5f)-1;minor=P_[pMinor]>.5f;return;}
  float s=0;for(float c:chroma)s+=c;if(s<1e-3f){minor=P_[pMinor]>.5f;return;}
  static const float KM[]={6.35f,2.23f,3.48f,2.33f,4.38f,4.09f,2.52f,5.19f,2.39f,3.66f,2.29f,2.88f},Km[]={6.33f,2.68f,3.52f,5.38f,2.6f,3.53f,2.54f,4.75f,3.98f,2.69f,3.34f,3.17f};
  float best=-9;int bk=key;const float*K=P_[pMinor]>.5f?Km:KM;float km=0;for(int i=0;i<12;i++)km+=K[i]/12;for(int k=0;k<12;k++){float c=0;for(int i=0;i<12;i++)c+=(chroma[(i+k)%12]/s-1/12.f)*(K[i]-km);if(k==key)c*=1.08f;if(c>best){best=c;bk=k;}}key=bk;minor=P_[pMinor]>.5f;}
 // ---- passo della band
 void chordOff(){for(auto&c:cho)c.at=0;cs.choke(5,130);}
 void drum(int kit,int piece,float v,float late=0){const auto&D=dr.B->drum;if(D[kit][piece][0]<0)kit=0;int n=0;while(n<8&&D[kit][piece][n]>=0)n++;int l=0;if(n>1){bool rr=piece==0||piece==3;int q=rr?n/2:n;l=std::min(q-1,(int)(v*q));if(rr)l=l*2+(rrc++&1);}
  if(piece==3||piece==4)dr.choke(3,25);static const float lv[]={1.f,.95f,.7f,.5f,.55f,.45f,.6f,.8f,.85f},pn[]={0,0,0,.12f,.12f,-.2f,-.1f,.15f,-.25f};dr.hit(D[kit][piece][l],lv[piece]*(.45f+.55f*v),1+.004f*rng.b(),pn[piece],(int)((late+.003f*rng.u())*fs),piece==3||piece==4?3:10+piece);}
 void step(int s,const Style&S,int bar,float sd){
  if(s==0){detectKey();int b=bar%S.bars;curChord=S.pr[minor][b][0];curType=S.pr[minor][b][1];if(bar%8==0&&bar>0)drum(S.kit,6,.9f);}
  float hum=.88f+.2f*rng.u();bool fill=bar%4==3&&s>=S.steps-S.spb;
  char c=S.kick[s];if(c!='.')drum(S.kit,0,(c=='X'?.92f:.6f)*hum);
  c=S.snare[s];if(fill){int q=s-(S.steps-S.spb);drum(0,q<S.spb/2?7:8,.6f+.12f*q);if(c=='X')drum(S.kit,1,.8f);}else if(c=='r')drum(0,2,.8f*hum);else if(c!='.')drum(S.kit,1,(c=='X'?.86f:c=='x'?.5f:.12f)*hum,.002f);
  c=S.hat[s];if(S.open[s]!='.')drum(S.kit,4,.7f);else if(c=='d')drum(0,5,.7f*hum);else if(c!='.')drum(S.kit,3,(c=='x'?.62f:.3f)*hum*(s%S.spb?.8f:1.1f));
  int root=28+((key+curChord+8)%12);c=S.bass[s];
  if(c!='.'){int iv=c=='3'?CHT[curType][1]:c=='5'?7:c=='6'?9:c=='7'?10:c=='8'?12:0;int len=1;while(len<S.steps&&S.bass[(s+len)%S.steps]=='.')len++;ba.choke(4,45);ba.note(S.bassI,(float)(root+iv),.82f*hum,0,(int)(.002f*fs),4,sd*len*.93f);}
  c=S.chord[s];if(c!='.'){float v=(c=='X'?.8f:.55f)*hum;int in=S.chInst;cs.choke(5,60);
   if(in>=13)cs.note(in,(float)(40+((key+curChord-4)%12+12)%12),v,0,0,5);
   else for(int i=0;i<4;i++){int n=key+curChord+CHT[curType][i];n=52+((n-52)%12+12)%12;if(i==3&&CHT[curType][3]==12)n+=12;if(in==TAMB)cs.note(3,(float)n,v*.6f,-.25f,(int)(i*.004f*fs),5);else if(in==12)cs.note(12,(float)n,v*(.5f+.1f*rng.u()),-.15f,(int)(i*.003f*fs),5);else{cho[i].set(in);cho[i].target(mtof(n),v*.42f);cho[i].onset();}}
   int st=(int)P_[pStyle];chOff=in==13?sd*4.5f:in==14?(c=='X'?sd*2.4f:sd*1.1f):st==1?sd*1.8f:st==6?sd*2.2f:in==TAMB?sd*1.7f:sd*1.3f;}
 }
 // ---- frase dell'utente
 void userNote(float midi,double t){int d=midiToDeg((int)lroundf(midi));if(nph>0&&ph[nph-1].d<=0)ph[nph-1].d=float(t-uStart-ph[nph-1].t);if(nph==0)uStart=t;if(nph<48)ph[nph++]={d,float(t-uStart),0};}
 void makeReply(double t){if(nph<2){nph=0;return;}nrp=0;double grid=.5;rpT0=std::ceil(t/grid)*grid;int sh=(int[]){0,2,-1,4,1}[rng.i(5)];float len=ph[nph-1].t+ph[nph-1].d;int from=0;if(len>8)while(from<nph-2&&ph[from].t<len-8)from++;float t0=ph[from].t;
  for(int i=from;i<nph&&nrp<60;i++){int d=ph[i].deg+sh;if(rng.u()<.28f)d+=rng.u()<.5f?1:-1;float q=roundf((ph[i].t-t0)*4)/4;float du=std::max(.2f,ph[i].d*.92f);if(nrp&&q<=rp[nrp-1].t)continue;
   if(du>.9f&&rng.u()<.45f&&nrp<57){rp[nrp++]={d,q,du*.5f};rp[nrp++]={d+(rng.u()<.5f?1:2),q+roundf(du*2)/4,du*.45f};}else rp[nrp++]={d,q,du};}
  while(degToMidi(rp[0].deg)<57)for(int i=0;i<nrp;i++)rp[i].deg+=7;while(degToMidi(rp[0].deg)>82)for(int i=0;i<nrp;i++)rp[i].deg-=7;
  Note&e=rp[nrp-1];for(int k=0;k<4;k++){if(chordTone(degToMidi(e.deg)))break;e.deg+=k%2?-(k+1):(k+1);}e.d=std::max(e.d,1.2f);
  rpI=0;replying=true;nph=0;}
 void soloNote(int deg,float vel,double end){int m=degToMidi(deg);while(m<55)m+=12;while(m>86)m-=12;float f=mtof(m);float a=.55f+.4f*vel;if(solo.held&&solo.in!=TAMB&&rng.u()<.5f)solo.move(f,a);else solo.on(f,a);noteEnd=end;}
 void soloist(double t,bool newStep,int s,const Style&S){int mode=(int)P_[pSoloMode];
  if(mode==0){if(solo.held)solo.off();replying=false;return;}
  if(solo.held&&t>=noteEnd)solo.off();
  if(mode==1){if(replying){if(userOn&&rpI>1&&sil<.01f&&t>rpT0+.5){replying=false;solo.off();return;}
    if(rpI<nrp&&t>=rpT0+rp[rpI].t){soloNote(rp[rpI].deg,.5f+.5f*rng.u(),rpT0+rp[rpI].t+rp[rpI].d);rpI++;}else if(rpI>=nrp&&!solo.held)replying=false;}
   else if(sil>.7f&&nph>0)makeReply(t);}
  else if(newStep){if(gapS>0){gapS--;return;}int g=S.spb==3?1:2;bool strong=s%S.spb==0;if(s%g!=0&&rng.u()>.22f)return;if(rng.u()<(strong?.12f:.3f))return;
   if(rng.u()<.18f)dir=-dir;if(mel>17)dir=-1;if(mel<5)dir=1;mel+=dir*(rng.u()<.75f?1:2);if(strong)for(int k=0;k<3&&!chordTone(degToMidi(mel));k++)mel+=dir;
   float L=(strong&&rng.u()<.35f?6:rng.u()<.3f?3:g)/(float)S.spb;soloNote(mel,rng.u(),t+L*.95f);if(rng.u()<.07f)gapS=S.steps/2+rng.i(S.steps/2);}
 }
 void tone(){int a=(int)(P_[pAmp]+.5f);if(a!=curAmp){curAmp=a;net.load(a);ampFade=0;}cab.set((int)(P_[pCab]+.5f),P_[pMic]);float c[8]={(float)a,P_[pBass],P_[pMid],P_[pTreble],P_[pBright],P_[pTone],0,0};if(!memcmp(c,lastTone,sizeof c))return;memcpy(lastTone,c,sizeof c);
  static const float hpF[]={45,60,95,110};ampHp.hp(hpF[a],.7f,afs);static const float vl[]={8.5f,5,5,2.5f},vh[]={.5f,-1.5f,-5.5f,-5};vLo.ls(170,vl[a],afs);vHi.hs(2100,vh[a],afs);tLo.ls(140,(c[1]-.5f)*22,afs);tMid.pk(a==3?800:600,.75f,(c[2]-.5f)*20,afs);tHi.hs(2400,(c[3]-.5f)*20,afs);brt.hs(1800,c[4]>.5f?6:0,afs);ton.hs(1400,(c[5]-.5f)*20,afs);}
 float drvS=0;
 float ampCore(float x){int a=curAmp;float g=P_[pGain];x=dHp.p(x);if(P_[pDrvOn]>.5f){float y=ts.run(x,P_[pDrive]);x=ton.p(y)*.62f;}x=brt.p(ampHp.p(x));static const float p0[]={-3,-13,-2,-10},p1[]={5,24,4,16},mk[]={2.6f,1.25f,.62f,.62f};
  x*=dgain(p0[a]+g*p1[a]);if(x>1.4f)x=1.4f;if(x<-1.4f)x=-1.4f;float o=dcB.p(net.run(x,clampf(g,.03f,.97f)));if(a==0){o=clB.p(clA.p(o))*(1.5f-.75f*g);}else if(a==1)o*=1.35f-.6f*g;else if(a==2)o*=1.25f-.4f*g;
  o=tHi.p(tMid.p(tLo.p(o*mk[a])));o=vHi.p(vLo.p(cab.p(o)))*.5f;ampFade+=.0008f*(1-ampFade);return o*ampFade;}
 float amp(float x){if(!half)return ampCore(x);x=dD2.p(dD.p(x));float o=0;if(++hc&1)o=2*ampCore(x);return dU2.p(dU.p(o));}
 float lastDb=1e9,lastLin=1;float dgain(float d){if(d!=lastDb){lastDb=d;lastLin=db(d);}return lastLin;}
 float onsetPend=0;
 void process(const float*iL,const float*iR,float*oL,float*oR,int n){
  tone();float in=db(P_[pInput]),out=db(P_[pOut]);int inst=(int)(P_[pInst]+.5f),hm=(int)(P_[pHarm]+.5f);main_.set(inst);harm_.set(hm?inst:0);solo.set((int)(P_[pSoloInst]+.5f));
  bool jam=P_[pJam]>.5f;int si=(int)(P_[pStyle]+.5f);const Style&S=ST[si];bool sync=P_[pSync]>.5f&&hostPlay;bpm=sync?hostBpm:P_[pBpm];if(!(bpm>20))bpm=110;
  double bps=bpm/60./fs;if(sync&&fabs(hostBeat-pos)>.05){pos=hostBeat;replying=false;solo.off();}
  float thr=db(-62+P_[pGate]*34);float ex=P_[pExpr],vb=P_[pVib],sus=P_[pSustain];int mod=P_[pModOn]>.5f?(int)(P_[pMod]+.5f)+1:0;
  float maxI=0;bool dbOn=P_[pDouble]>.5f;
  for(int i=0;i<n;i++){
   float a=iL[i],b=iR[i];if(!(fabsf(a)<50))a=0;if(!(fabsf(b)<50))b=0;eL+=.0005f*(a*a-eL);eR+=.0005f*(b*b-eR);float wR=eR>eL*.02f?1:0,wL=eL>eR*.02f?1:0;float x=(wL+wR>1?.5f*(a+b):wL*a+wR*b);x=hpIn.p(x*in);
   float ax=fabsf(x);maxI=std::max(maxI,ax);envF+=(ax>envF?.06f:.0009f*48000/fs)*(ax-envF);envS+=.0011f*(ax-envS);env+=(ax>env?.02f:.00035f*48000/fs)*(ax-env);
   if(refr>0)refr--;if(envF>thr*1.4f&&envF>envS*2.6f&&refr==0){refr=(int)(fs*.075f);onsetPend=1;}
   // inseguimento
   if(tr.push(x,env,thr)){peak=std::max(peak*.9992f,std::max(env,.02f));float rel=clampf(env/peak,0,1);
    if(tr.voiced){unv=0;float lev=powf(rel,1-.85f*sus)*(.35f+.65f*powf(clampf(peak*4,0,1),.3f));float A=clampf(lev,0,1)*.9f;float f=tr.freq;float hf=0;
      if(hm){float m=ftom(f);if(hm==1)hf=f*.5f;else if(hm==2)hf=f*2;else if(hm==4)hf=f*1.498f;else{int mi=(int)lroundf(m);int d=midiToDeg(mi);int s7[7];int nn=scaleOf(s7);int tn=degToMidi(d+(nn==7?2:1));hf=mtof(m+(tn-degToMidi(d)));}}
      if(onsetPend>0){main_.on(f,A);if(hm)harm_.on(hf,A*.75f);}else{main_.move(f,A);if(hm)harm_.move(hf,A*.75f);}
      float mm=ftom(f);int mi=(int)lroundf(mm);if((onsetPend>0||(mi!=lastU&&fabsf(mm-mi)<.3f))){userNote(mm,absB);lastU=mi;}
      onsetPend=0;userOn=true;sil=0;P_[oNote]=mm;}
    else{if(env<thr){if(main_.held)main_.off();if(harm_.held)harm_.off();if(userOn&&nph>0&&ph[nph-1].d<=0)ph[nph-1].d=float(absB-uStart-ph[nph-1].t);userOn=false;P_[oNote]=0;lastU=-99;}
     else if(++unv>18){if(main_.held)main_.off();if(harm_.held)harm_.off();sil=0;}}
    if(env<thr*1.3f||(nph>0&&env<peak*.05f)){sil+=float(tr.dec*56*bps);if(nph>0&&ph[nph-1].d<=0)ph[nph-1].d=float(absB-uStart-ph[nph-1].t);}
   }
   if(tr.dsNew&&jam&&P_[pKey]<.5f){float e=tr.dsOut;for(int k=0;k<48;k++){float r=zr[k]*cr[k]-zi[k]*ci[k]+e;zi[k]=zr[k]*ci[k]+zi[k]*cr[k];zr[k]=r;}
     if((ctl&255)<tr.dec&&env>thr)for(int k=0;k<48;k++){float en=sqrtf(zr[k]*zr[k]+zi[k]*zi[k]);float&c=chroma[(40+k)%12];c+=.004f*en;}if((ctl&255)<tr.dec)for(auto&c:chroma)c*=.9993f;}
   // chitarra
   float gt=envF>thr||env>thr*.8f?1:0;gateG+=(gt>gateG?.02f:.0006f)*(gt-gateG);float g=x*gateG;
   float cm=P_[pCompOn]*P_[pComp];if(cm>0){float t=fabsf(g);compE+=(t>compE?.01f:.0004f)*(t-compE);float th=.12f;float gr=compE>th?powf(compE/th,-.7f*cm):1;g*=gr*(1+1.6f*cm);}
   float wa=P_[pWahOn]*P_[pWah];if(wa>0){wahE+=(envF>wahE?.004f:.0003f)*(envF-wahE);if((ctl&15)==0)wahF.bp(380+2000*clampf(wahE*5,0,1),2.8f,fs);g=g*(1-wa)+wahF.p(g)*wa*3.f;}
   g=amp(g);
   // trasformazione
   float vt=unv>18?0:1;vsm+=.0008f*(vt-vsm);float mx=inst?P_[pMorph]:0;mx=sm[0].p(mx);float w=0;if(inst){w=main_.tick(ex,vb);if(hm)w+=harm_.tick(ex,vb*.9f);}
   float dry=g*(1-mx*vsm)+w*std::min(1.f,mx*1.3f)*.7f;
   // modulazione
   float l=dry,r=dry;dbl.put(g*(1-mx*vsm));float db2=sm[6].p(dbOn?1.f:0.f);if(db2>.001f){dbp+=.21f/fs;if(dbp>1)dbp-=1;float q=dbl.at((.0155f+.0011f*sinf(2*PIf*dbp))*fs);l=dry*(1+.05f*db2);r=dry*(1-.78f*db2)+q*.95f*db2;}float dl0=l,dr0=r;float dep=sm[1].p(P_[pDepth]);float rt=P_[pRate];mph+=(.08f+rt*rt*(mod==3?11:5))/fs;if(mph>=1)mph-=1;modL.put(dry);
   if(mod==1){float d1=(.009f+.0045f*dep*sinf(2*PIf*mph))*fs,d2=(.011f+.0045f*dep*sinf(2*PIf*mph+2.1f))*fs;l=dl0*.75f+modL.at(d1)*.65f;r=dr0*.75f+modL.at(d2)*.65f;}
   else if(mod==2){for(int c=0;c<2;c++){float q=.5f+.5f*sinf(2*PIf*mph+c*.7f);float fc=250*powf(9,q*dep+(1-dep)*.4f);float k=(1-PIf*fc/fs)/(1+PIf*fc/fs);float y=dry+pfb[c]*.45f*dep;for(int j=0;j<6;j++){float o=-k*y+ap[c][j];ap[c][j]=y+k*o;y=o;}pfb[c]=y;(c?r:l)=(dry+y)*.7f;}}
   else if(mod==3){float q=.5f+.5f*tanhf(2.2f*sinf(2*PIf*mph));l=dl0*(1-dep*q);r=dr0*(1-dep*q);}
   else if(mod==4){float d1=(.0008f+.0042f*dep*(.5f+.5f*sinf(2*PIf*mph)))*fs,d2=(.0008f+.0042f*dep*(.5f+.5f*sinf(2*PIf*mph+1)))*fs;l=(dry+.75f*modL.at(d1))*.72f;r=(dry+.75f*modL.at(d2))*.72f;}
   // calore
   {float wa2=sm[8].p(P_[pWarm]);if((ctl&63)==0){waL.set(P_[pWarm]);waR.set(P_[pWarm]);}l=waL.p(l,wa2);r=waR.p(r,wa2);}
   // delay
   float dm=sm[2].p(P_[pDlyOn]*P_[pDelay]);wow+=.55f/fs;if(wow>1)wow-=1;float d=dt.p(P_[pTime]*.001f*fs)*(1+.0011f*sinf(2*PIf*wow));float e1=dlL.at(d),e2=dlR.at(d);float lc=1-expf(-2*PIf*3400/fs*1.f);dlp[0]+=lc*(e1-dlp[0]);dlp[1]+=lc*(e2-dlp[1]);float fb=P_[pFeedback];dlL.put(tanhf(dhL.p(.5f*(l+r)*(P_[pDlyOn])+dlp[1]*fb)*1.1f)*.91f);dlR.put(tanhf(dhR.p(dlp[0])*1.1f)*.91f);l+=(dlp[0]*.85f+dlp[1]*.25f)*dm;r+=(dlp[1]*.85f+dlp[0]*.25f)*dm;
   float rm=sm[3].p(P_[pRevOn]*P_[pReverb]);float rl=l*rm,rr=r*rm;
   // band
   jamG+=.0006f*((jam?1.f:0.f)-jamG);
   absB+=bps;
   if(jam||jamG>.001f){
    pos+=bps;double sp=pos*S.spb;long long is=(long long)floor(sp);if(S.swing>0&&(is&1)&&sp-is<S.swing*2)is--;int st=(int)(((is%S.steps)+S.steps)%S.steps);bool ns=false;
    if((int)(is&0x3fffffff)!=lastStep&&jam){lastStep=(int)(is&0x3fffffff);ns=true;float sd=60/bpm/S.spb;step(st,S,(int)(is/S.steps),sd);P_[oStep]=(float)st;}
    if(chOff>0){chOff-=1/fs;if(chOff<=0)chordOff();}
    if(jam)soloist(pos,ns,st,S);else if(solo.held)solo.off();
    float bl=0,br=0;dr.tick(bl,br);float dv=P_[pDrums]*.66f;bl*=dv;br*=dv;float bs=0,b2=0;ba.tick(bs,b2);bs=(bs+b2)*.5f*P_[pBassVol]*1.45f;float cl=0,cr=0;cs.tick(cl,cr);if(S.chInst==ORGA){float o=0;for(auto&c:cho)o+=c.tick(.25f,.4f);cl+=o;cr+=o*.7f;}float cv=P_[pChords]*chLv[S.chInst&15];cl*=cv;cr*=cv;
    float so=solo.tick(.5f,.5f)*P_[pSoloVol]*1.0f;soloAct+=.0005f*((solo.held?1.f:0.f)-soloAct);
    l+=(bl+bs+cl+so*.6f)*jamG;r+=(br+bs+cr+so*1.f)*jamG;rl+=(bl*.07f+cl*.12f+so*.22f)*jamG;rr+=(br*.07f+cr*.12f+so*.28f)*jamG;
   }else{lastStep=-1;pos=sync?hostBeat:0;P_[oStep]=-1;soloAct=0;replying=false;}
   float wl=0,wr=0;float sh=sm[7].p(P_[pShim]*(P_[pRevOn]));float fb2=shz*sh*.85f;rvb.tick(rl+fb2,rr+fb2,P_[pSize],wl,wr);if(sh>.001f)shz=tanhf(oct.tick(.5f*(wl+wr)));else shz=0;l+=wl*.8f;r+=wr*.8f;
   float og=sm[5].p(out);l*=og;r*=og;auto lim=[](float q){float z=fabsf(q);if(z<.7f)return q;float y=.7f+.28f*tanhf((z-.7f)/.28f);return q<0?-y:y;};
   oL[i]=lim(l);oR[i]=lim(r);ctl++;
  }
  if(sync)hostBeat=pos;P_[oLevel]=std::max(maxI,P_[oLevel]*powf(.5f,n/(fs*.12f)));P_[oSolo]=soloAct;P_[oKey]=(float)(key+(minor?12:0));
 }
};
}
