#pragma once
#include <mutex>
#include <cstdlib>
#include "bank.hpp"
#include "amps.hpp"
extern "C" const unsigned char tb_bank[];extern "C" const unsigned char tb_amps[];
extern "C" int stb_vorbis_decode_memory(const unsigned char*mem,int len,int*ch,int*sr,short**out);
namespace tb{
static const int NBK=sizeof(BANK)/sizeof(BANK[0]);
struct Bank{short*d[NBK];int n[NBK];int drum[2][9][8];
 Bank(){for(int i=0;i<NBK;i++){int c,s;short*o=nullptr;n[i]=stb_vorbis_decode_memory(tb_bank+BANK[i].off,BANK[i].size,&c,&s,&o);d[i]=o;if(n[i]>BANK[i].n)n[i]=BANK[i].n;}
  for(auto&a:drum)for(auto&b:a)for(int&c:b)c=-1;for(int i=0;i<NBK;i++)if(BANK[i].inst==20||BANK[i].inst==21)drum[BANK[i].inst-20][(int)(BANK[i].root+.5f)][BANK[i].layer]=i;}
 int near(int inst,int layer,float m)const{int b=-1;float bd=1e9;for(int i=0;i<NBK;i++)if(BANK[i].inst==inst&&BANK[i].layer==layer){float e=fabsf(BANK[i].root-m);if(BANK[i].root>m)e*=1.05f;if(e<bd){bd=e;b=i;}}return b;}
 static const Bank&get(){static Bank b;return b;}};
inline float herm(const short*d,int c,int n,double p,int ch){int i=(int)p;float f=(float)(p-i);auto g=[&](int k)->float{return k<0||k>=n?0.f:(float)d[k*c+ch];};float a=g(i-1),b=g(i),e=g(i+1),h=g(i+2);float c1=.5f*(e-a),c2=a-2.5f*b+2*e-.5f*h,c3=.5f*(h-a)+1.5f*(b-e);return(((c3*f+c2)*f+c1)*f+b)*(1/32768.f);}
// colpi singoli polifonici: batteria, basso, piano, țambal, chitarre ritmiche
struct Shots{struct V{int s=-1;double p=0;float r=1,gl=0,gr=0,e=1,k=1;int del=0,grp=0;float hold=0;};static const int NV=28;V v[NV];int nx=0;float fs=48000;const Bank*B=nullptr;
 void init(float f){fs=f;B=&Bank::get();for(auto&x:v)x.s=-1;}
 void choke(int g,float ms){float k=expf(-6.9f/(ms*.001f*fs));for(auto&x:v)if(x.s>=0&&x.grp==g&&x.del<=0)x.k=k;}
 V*hit(int s,float gain,float rate,float pan,int del,int grp){if(s<0)return nullptr;int b=nx;for(int i=0;i<NV;i++){int j=(nx+i)%NV;if(v[j].s<0){b=j;break;}}nx=(b+1)%NV;V&x=v[b];x.s=s;x.p=0;x.r=rate*48000.f/fs;x.gl=gain*sqrtf(1-pan);x.gr=gain*sqrtf(1+pan);x.e=1;x.k=1;x.del=del;x.grp=grp;x.hold=0;return &x;}
 void note(int inst,float midi,float vel,float pan,int del,int grp,float hold=0){int l1=B->near(inst,1,midi),l0=B->near(inst,0,midi);int s=(l0>=0&&vel<.5f)?l0:l1;V*x=hit(s,vel*(s==l0?1.5f:1.f),powf(2,(midi-BANK[s].root)/12),pan,del,grp);if(x)x->hold=hold*fs;}
 void tick(float&l,float&r){for(auto&x:v){if(x.s<0)continue;if(x.del>0){x.del--;continue;}const BankE&b=BANK[x.s];float a=herm(B->d[x.s],b.ch,B->n[x.s],x.p,0),c=b.ch==2?herm(B->d[x.s],2,B->n[x.s],x.p,1):a;l+=a*x.gl*x.e;r+=c*x.gr*x.e;x.p+=x.r;if(x.hold>0&&--x.hold<=0)x.k=expf(-6.9f/(.07f*fs));x.e*=x.k;if(x.p>=B->n[x.s]-3||x.e<1e-4f)x.s=-1;}}
};
// fiati e archi campionati che seguono la chitarra
struct SampV{struct L{int s=-1;double p=0;float g=0,gt=0,k=.01f;double inc=0;};L la[8];float fs=48000;const Bank*B=nullptr;int in=0;float f=220,ft=220,gl=0,amp=0,at=0,gA=.01f,vp=0,ve=0,age=0,scoop=0,note=0,lp1=0,lp2=0,lc=.5f,trem=0;int k=0;Rng r;Biq nz,body;
 void init(float s,int seed){fs=s;B=&Bank::get();r.s=seed*977+3;nz.bp(1700,.6f,s);reset();}
 void reset(){for(auto&x:la)x.s=-1;amp=at=lp1=lp2=0;}
 void set(int i){if(i==in)return;in=i;reset();if(i==SAX)body.pk(1100,.8f,2.5f,fs);else if(i==CLAR)body.pk(1800,.8f,2.f,fs);else if(i==VIOL)body.pk(2600,.8f,1.f,fs);else if(i==TROM)body.hs(5000,2,fs);else body.pk(2500,.8f,1.5f,fs);}
 void start(float fr,float vel,bool leg){float m=ftom(fr);note=m;float kr=1/((leg?.045f:.014f)*fs);for(auto&x:la)if(x.s>=0){x.gt=0;x.k=kr;}
  int s0=B->near(in,0,m),s1=B->near(in,1,m);float w=clampf((vel-.32f)*2.2f,0,1);if(in==FISA)s0=-1;if(s0<0)w=1;else if(s1<0)w=0;else if(fabsf(BANK[s1].root-BANK[s0].root)>3)w=fabsf(BANK[s1].root-m)<fabsf(BANK[s0].root-m)?1:0;
  // le due dinamiche insieme creerebbero battimenti: si sceglie, con timbro continuo dal filtro
  int s=w>.5f?s1:s0;L*q=nullptr;for(auto&x:la)if(x.s<0){q=&x;break;}if(!q){q=&la[0];for(auto&x:la)if(x.g<q->g)q=&x;}q->s=s;q->p=leg?48000*(in==VIOL?.24:in==NAI?.20:.14):0;q->g=leg?0:1;q->gt=1;q->k=1/(.038f*fs);}
 void on(float fr,float a){age=0;ve=0;scoop=in==SAX?-.35f:in==TROM?-.2f:in==NAI?-.3f:in==VIOL?-.12f:0;if(amp<.02f){f=fr;amp=0;}ft=fr;at=a;start(fr,a,false);}
 void move(float fr,float a){at=a;float m=ftom(fr);ft=fr;if(fabsf(m-note)>1.35f){start(fr,a,true);ve*=.3f;age=std::min(age,.12f);}}
 float tick(float ex,float vib){if(amp<1e-5f&&at<=0)return 0;
  if((k++&15)==0){float dt=16/fs;age+=dt;ve=clampf((age-.22f)*2.6f,0,1);scoop*=expf(-dt/.03f);f*=powf(ft/f,1-expf(-dt/.016f));vp+=(in==VIOL?5.8f:in==FISA?5.f:5.15f)*dt*(1+.08f*r.b());if(vp>1)vp-=1;float v=sinf(2*PIf*vp);float d=vib*ve*(in==VIOL?.34f:in==CLAR?.16f:in==FISA?.0f:in==NAI?.05f:.36f);trem=1+v*vib*ve*(in==FISA?.12f:in==NAI?.05f:in==VIOL?.13f:.07f);
   float ff=f*powf(2,(scoop+v*d+.012f*r.b())/12);for(auto&x:la)if(x.s>=0)x.inc=ff/mtof(BANK[x.s].root)*48000/fs;float atk=.004f,rl=in==VIOL?.10f:in==FISA?.05f:.055f;gA=1-expf(-1/(fs*(at>amp?atk+.012f*(age>.05f):at<=0?rl:.06f)));float br=clampf(amp*.75f+(ex-.5f)*.7f+.12f,.05f,1);lc=1-expf(-2*PIf*(900+15000*br*br)/fs);}
  amp+=gA*(at-amp);float o=0;for(auto&x:la){if(x.s<0)continue;const BankE&b=BANK[x.s];x.g+=clampf(x.gt-x.g,-x.k,x.k);o+=herm(B->d[x.s],1,b.le+64,x.p,0)*sinf(x.g*1.5708f);x.p+=x.inc;if(x.p>=b.le)x.p-=b.le-b.ls;if(x.gt<=0&&x.g<=0)x.s=-1;}
  if(in==NAI)o+=nz.p(r.b())*.035f*ex*(.3f+expf(-age*22)*1.6f);
  if(in==SAX&&ex>.55f){float g=(ex-.55f)*9;o=tanhf(o*(1+g))/(1+g*.45f);}
  lp1+=lc*(o-lp1);lp2+=lc*(lp1-lp2);return body.p(.35f*lp1+.65f*lp2)*amp*trem*2.5f;}
};
// rete ricorrente (cattura di un ampli reale)
typedef float vf __attribute__((vector_size(16)));typedef float vfu __attribute__((vector_size(16),aligned(4)));
inline vf vt(vf x){const vf hi={4.97f,4.97f,4.97f,4.97f};x=x>hi?hi:x;x=x<-hi?-hi:x;vf q=x*x;return x*(135135.f+q*(17325.f+q*(378.f+q)))/(135135.f+q*(62370.f+q*(3150.f+q*28.f)));}
struct Lstm{const float*Wi=0,*Wh=0,*b=0,*lw=0;float lb=0;int I=1,skip=1;alignas(16) float h[40],c[40];
 void load(int i){const float*p=(const float*)tb_amps+AMPM[i].off;I=AMPM[i].I;skip=AMPM[i].skip;Wi=p;Wh=Wi+I*160;b=Wh+40*160;lw=b+160;lb=lw[40];memset(h,0,sizeof h);memset(c,0,sizeof c);}
 float run(float x,float g){alignas(16) vf z[40];const vfu*B=(const vfu*)b,*w=(const vfu*)Wi;for(int i=0;i<40;i++)z[i]=B[i]+w[i]*x;if(I>1){w=(const vfu*)(Wi+160);for(int i=0;i<40;i++)z[i]+=w[i]*g;}
  for(int j=0;j<40;j+=4){const vfu*a=(const vfu*)(Wh+j*160),*d=a+40,*e=d+40,*f=e+40;float h0=h[j],h1=h[j+1],h2=h[j+2],h3=h[j+3];for(int i=0;i<40;i++)z[i]+=a[i]*h0+d[i]*h1+e[i]*h2+f[i]*h3;}
  vf*C=(vf*)c,*H=(vf*)h;const vfu*W=(const vfu*)lw;vf s={0,0,0,0};for(int i=0;i<10;i++){vf ii=.5f+.5f*vt(z[i]*.5f),ff=.5f+.5f*vt(z[10+i]*.5f),gg=vt(z[20+i]),oo=.5f+.5f*vt(z[30+i]*.5f);C[i]=ff*C[i]+ii*gg;H[i]=oo*vt(C[i]);s+=W[i]*H[i];}
  return s[0]+s[1]+s[2]+s[3]+lb+(skip?x:0);}};
struct Cab{static const int N=1024;alignas(16) float ir[N];float buf[2*N];int w=0;float cur=-1;float sr=48000;void init(float s){sr=s;memset(buf,0,sizeof buf);w=0;cur=-1;}
 void set(int c,float mic){float id=c*10+mic;if(id==cur)return;cur=id;const float*a=(const float*)tb_amps+CABOFF+c*2*N,*b=a+N;float r=48000/sr;for(int i=0;i<N;i++){float p=i*r;int k=(int)p;float f=p-k;auto g=[&](int q){return q<N?a[q]*(1-mic)+b[q]*mic:0.f;};ir[N-1-i]=(g(k)*(1-f)+g(k+1)*f)*r;}}
 float p(float x){buf[w]=buf[w+N]=x;w=(w+1)%N;const vfu*q=(const vfu*)(buf+w);const vf*h=(const vf*)ir;vf s={0,0,0,0},t=s;for(int i=0;i<N/4;i+=2){s+=q[i]*h[i];t+=q[i+1]*h[i+1];}s+=t;return s[0]+s[1]+s[2]+s[3];}};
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
}
