// Jam - batteria, basso e tastiere a tempo con la DAW, nella tua tonalita' (indipendente dal framework)
#pragma once
#include "dsp.hpp"
 #define L(it,ro) it
#include "tasti_motore.hpp"
#include "tobe_motore.hpp"
#undef L
#include "jam_params.hpp"
#include "bank.hpp"
#include <memory>
#include <cstdlib>
extern "C" const unsigned char tb_bank[];
extern "C" int stb_vorbis_decode_memory(const unsigned char*mem,int len,int*ch,int*sr,short**out);
namespace tb{
static const int NBK=sizeof(BANK)/sizeof(BANK[0]);
struct Bank{short*d[NBK];int n[NBK];Bank(){for(int i=0;i<NBK;i++){int c=0,s=0;short*o=nullptr;n[i]=stb_vorbis_decode_memory(tb_bank+BANK[i].off,BANK[i].size,&c,&s,&o);if(n[i]<0||c!=BANK[i].ch){n[i]=0;}if(n[i]>BANK[i].n)n[i]=BANK[i].n;d[i]=o;}}~Bank(){for(auto p:d)free(p);}};
inline std::shared_ptr<Bank> bank(){static std::weak_ptr<Bank> w;auto p=w.lock();if(!p){p=std::make_shared<Bank>();w=p;}return p;}
struct SV{int s=-1;double pos=0,inc=1;float gl=0,gr=0,env=1,dk=0;int bus=0,key=0,grp=0;};
// passi da sedicesimo: . niente, 1-9 forza. Ogni stile: strofa e ritornello
struct Pat{const char*k,*s,*h,*o;};
static const Pat PT[8][2]={
 {{"9.....7.9.....4.","....8.......8...","6.4.6.4.6.4.6.4.","................"},{"9.....8.9.7...5.","....9.......9..3","8.5.8.5.8.5.8.5.","..............6."}}, // pop-rock
 {{"9.........7.....","....8.......8...","5...5...5...5...","................"},{"9.....6.9.......","....9.......9...","6.4.6.4.6.4.6.4.","..............5."}}, // ballata
 {{"9...9...9...9...","....9.......9...","6.6.6.6.6.6.6.6.","................"},{"9...9...9...9.5.","....9.......9...","................","8...8...8...8..."}}, // arena
 {{"9......7..8.....","........9.......","6.5.6.565.6.6555","................"},{"9......7..9..6..","........9......3","6565656565666555","..........5....."}}, // trap
 {{"9.........7.....","........9.......","6...5...6...5.5.","................"},{"9......6..8.....","........9.......","6.5.6.5.6.5.6565","..............4."}}, // trap lenta
 {{"8.......5.......","....4.......5...","4.3.4.3.4.3.4.3.","................"},{"9.....6.8.......","....7.......7...","6.4.6.4.6.4.6.4.","................"}}, // indie
 {{"9..6..7...8.....","....9..3.2..9..2","7464746474647464","................"},{"9..7..8..68..5..","....9..3.3..9.33","8585858585858585","......6........."}}, // funk
 {{"9...........6...","........8.......","6..4..6..4..6..4","................"},{"9.....5.9...6...","........9.......","7..5..7..5..7..5","................"}}}; // terzinato (12 in 16: vedi sotto)
struct Jam{float fs=48000,P_[kNumAll],Q_[kNumAll];bool first=true;std::shared_ptr<Bank>bk;SV v[40];tk::Tasti pad,sb;bt::Tobe db;Reverb rv;Warm wa[2];Sm s[12];Tracker tr;Rng r;Biq dhp,bhp[2],khp[2];float env=0,loud=0,limG=1,en=.5f;int ctl=0;
 // orologio
 double ppq=0;bool run=false,wasRun=false;float bpm=120;long lastStep=-1;int beatsBar=4;
 // tonalita'
 float chroma[12]={0},dec=0;Biq a1,a2;std::vector<float>ring;int rw=0,rc=0,rd=8;float keyS[24]={0};int kGot=-1;float kConf=0;int eKey=9,eSc=1;
 // stato musicale
 int chord[4]={0},nch=0,root=45,lastBs=0,bar=0,voic[4]={60,64,67,72};bool crashNext=true;int off[16];double offT[16];int offK[16];int nOff=0;
 void init(float f){fs=f;if(!bk)bk=bank();for(int i=0;i<kNumAll;i++)P_[i]=Q_[i]=PI[i].def;first=true;for(auto&x:v)x.s=-1;pad.init(f);sb.init(f);db.init(f);rv.init(f);for(auto&x:wa)x.init(f);for(auto&x:s)x.t(25,f);tr.init(f);env=loud=0;limG=1;ctl=0;ppq=0;run=wasRun=false;lastStep=-1;rd=std::max(1,(int)lroundf(f/6000));a1.lp(2200,.54f,f);a2.lp(2200,1.31f,f);ring.assign(4096,0.f);rw=rc=0;for(auto&x:chroma)x=0;kGot=-1;kConf=0;nOff=0;bar=0;crashNext=true;for(auto&x:bhp)x.hp(32,.7f,f);for(auto&x:khp)x.hp(150,.7f,f);}
 // ---- riproduzione campioni
 int find(int inst,float note,int layer){int b=-1;float bd=1e9;for(int i=0;i<NBK;i++)if(BANK[i].inst==inst){float d=fabsf(BANK[i].root-note)*4+abs(BANK[i].layer-layer);if(d<bd){bd=d;b=i;}}return b;}
 void hit(int smp,float gain,float pan,float pitch,int bus,int key,int grp){if(smp<0||!bk->n[smp])return;SV*q=0;for(auto&x:v)if(x.s<0){q=&x;break;}if(!q){q=&v[0];for(auto&x:v)if(x.env*(1-x.pos/bk->n[x.s])<q->env*(1-q->pos/bk->n[q->s]))q=&x;}if(grp)for(auto&x:v)if(x.s>=0&&x.grp==grp)x.dk=1/(.02f*fs);
  q->s=smp;q->pos=0;q->inc=48000/fs*exp2f(pitch/12);q->gl=gain*std::min(1.f,1-pan);q->gr=gain*std::min(1.f,1+pan);q->env=1;q->dk=0;q->bus=bus;q->key=key;q->grp=grp;}
 void drum(int piece,float vel){int kit=20+(int)(Q_[pKit]+.5f);int n=piece==0?4:piece==1?4:piece==3?6:1;int ly=piece==3?std::min(5,(int)(vel*3)*2+r.i(2)):piece==0?std::min(3,(vel>.65f?2:0)+r.i(2)):std::min(n-1,(int)(vel*n));
  int b=-1;for(int i=0;i<NBK;i++)if(BANK[i].inst==kit&&(int)BANK[i].root==piece&&(b<0||abs(BANK[i].layer-ly)<abs(BANK[b].layer-ly)))b=i;if(b<0&&piece>=5){for(int i=0;i<NBK;i++)if(BANK[i].inst==20&&(int)BANK[i].root==piece){b=i;break;}}if(b<0)return;
  static const float PAN[]={0,0,.1f,.28f,.28f,-.35f,-.3f,.25f,-.25f},G[]={1,.92f,.7f,.42f,.42f,.4f,.55f,.85f,.9f};hit(b,G[piece]*(.35f+.65f*vel)*(.95f+.1f*r.u()),PAN[piece],(r.u()-.5f)*.12f,0,0,piece==3||piece==4?1:0);}
 void bassOn(int n,float vel,double dur){int k=(int)(Q_[pBsSnd]+.5f);if(k==0){for(auto&x:v)if(x.s>=0&&x.bus==1)x.dk=1/(.045f*fs);while(n<28)n+=12;int smp=find(10,n,vel>.72f?1:0);if(smp>=0)hit(smp,1.3f*(.5f+.5f*vel),0,n-BANK[smp].root,1,n,0);}else{if(k==2)while(n>40)n-=12;sb.noteOn(n,(int)(60+60*vel));}sched(1,n,dur);}
 void keyOn(int n,float vel,double dur){int k=(int)(Q_[pKySnd]+.5f);if(k<2){int ins=k==0?13:12,smp=find(ins,n,vel>.6f?1:0);if(smp>=0)hit(smp,.62f*(.35f+.65f*vel),(n-64)*.012f,n-BANK[smp].root,2,n,0);}else pad.noteOn(n,(int)(40+70*vel));sched(2,n,dur);}
 void sched(int w,int n,double dur){if(nOff>=16){offNow(0);}off[nOff]=n;offK[nOff]=w;offT[nOff]=ppq+dur;nOff++;}
 void offNow(int i){int n=off[i];if(offK[i]==1){if((int)(Q_[pBsSnd]+.5f)!=0)sb.noteOff(n);for(auto&x:v)if(x.s>=0&&x.bus==1&&x.key==n&&x.dk==0)x.dk=1/(.09f*fs);}else{pad.noteOff(n);for(auto&x:v)if(x.s>=0&&x.bus==2&&x.key==n&&x.dk==0)x.dk=1/(.30f*fs);}nOff--;off[i]=off[nOff];offK[i]=offK[nOff];offT[i]=offT[nOff];}
 void silence(){while(nOff)offNow(0);for(auto&x:v)if(x.s>=0&&x.dk==0)x.dk=1/(.25f*fs);}
 // ---- armonia
 static int deg(int sc,int d){static const int M[2][7]={{0,2,4,5,7,9,11},{0,2,3,5,7,8,10}};return M[sc][d%7]+12*(d/7);}
 void setChord(int idx){static const int PG[8][4]={{1,5,6,4},{6,4,1,5},{1,6,4,5},{1,4,5,4},{1,7,6,7},{1,6,3,7},{1,4,6,5},{1,1,4,5}};const int pg=(int)(Q_[pProg]+.5f),d=PG[pg][idx&3]-1;if(Q_[pListen]>.5f&&kGot>=0){eKey=kGot%12;eSc=kGot/12;}else{eKey=(int)(Q_[pKey]+.5f);eSc=(int)(Q_[pScale]+.5f);}
  int t[3]={eKey+deg(eSc,d),eKey+deg(eSc,d+2),eKey+deg(eSc,d+4)};
  if(eSc==1&&d==4&&(idx&3)==3&&PG[pg][0]==1)t[1]=eKey+11+12; // quinto grado che riporta a casa: terza maggiore
  if(eSc==0&&d==6){t[0]-=1;t[1]=t[0]+4;t[2]=t[0]+7;} // in maggiore il settimo grado diventa bVII
  root=t[0]%12;int q=((t[1]-t[0])%12+12)%12;P_[oChord]=root*4+(q==3?1:0)+(((t[2]-t[0])%12+12)%12==6?2:0);
  // condotta delle voci: ogni nota va alla piu' vicina rispetto al centro
  for(int i=0;i<3;i++){int c=voic[i],best=60;float bd=99;for(int o=3;o<7;o++){int n=t[i]%12+12*o;float e=fabsf(n-c)+.35f*fabsf(n-62);if(n<53||n>76)e+=9;for(int j=0;j<i;j++)if(chord[j]==n)e+=20;if(e<bd){bd=e;best=n;}}chord[i]=best;}
  for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(chord[j]<chord[i])std::swap(chord[i],chord[j]);for(int i=0;i<3;i++)voic[i]=chord[i];chord[3]=chord[0]+12;nch=4;}
 // ---- un sedicesimo
 void step(long st){const int S=(int)(Q_[pStyle]+.5f);const int spb=16;int i=(int)(st%spb);if(i<0)i+=spb;long br=(st-i)/spb;bar=(int)br;const int len=(int)(Q_[pLen]+.5f);const int per=len==0?8:len==1?16:32;const double sx=.25;
  bool nc=((st%per)+per)%per==0;if(nc||nch==0)setChord((int)((st/per)%4+4)%4);
  const float E=en;const int sec=E>.56f?1:0;const float dyn=.55f+.5f*E;const Pat&p=PT[S][sec];const bool tern=S==7;auto V=[&](char c){return c=='.'?0.f:(c-'0')/9.f;};
  const bool fillBar=Q_[pFill]>.02f&&((br%(Q_[pFill]>.6f?4:8))==(Q_[pFill]>.6f?3:7));const int fs_=Q_[pFill]>.75f?8:12;const bool inFill=fillBar&&i>=fs_;
  if(Q_[pDrOn]>.5f){auto hum=[&](float x){return clampf(x*dyn*(.92f+.16f*r.u()),0,1);};
   if(tern){static const char*TK[2]={"9.....6.....","9.....6..5.."},*TS[2]={"...8.....8..","...9.....9.."},*TH[2]={"6.46.46.46.4","756756756756"};int j=i*12/16;bool on=i*12%16<12&&(j*16+11)/12==i;if(on&&!inFill){if(V(TK[sec][j])>0)drum(0,hum(V(TK[sec][j])));if(V(TS[sec][j])>0)drum(1,hum(V(TS[sec][j])));if(V(TH[sec][j])>0)drum(E>.75f?5:3,hum(V(TH[sec][j])));}}
   else if(!inFill){if(V(p.k[i])>0)drum(0,hum(V(p.k[i])));float sn=V(p.s[i]);if(sn>0)drum(S==5&&!sec?2:1,hum(sn));float h=V(p.h[i]);if(h>0){drum(3,hum(h));}float o=V(p.o[i]);if(o>0)drum(E>.8f&&(S==2)?5:4,hum(o));
    if((S==3||S==4)&&i>=12&&r.u()<.25f*E)hroll=2;}
   if(inFill){int j=i-fs_,m=16-fs_;float g=.55f+.4f*j/m;if(Q_[pKit]>1.5f){if(j%2==0||r.u()<.5f)drum(1,hum(g));}else{int pc=j<m/3?1:j<2*m/3?7:8;if(j%2==0||r.u()<.55f)drum(pc,hum(g));}if(i%4==0)drum(0,hum(.7f));}
   if(i==0&&(crashNext||(sec==1&&br%8==0))){drum(6,clampf(.6f+.4f*E,0,1));crashNext=false;}if(fillBar&&i==15)crashNext=true;}
  // basso: fondamentale, spinta verso l'accordo seguente
  if(Q_[pBsOn]>.5f){int b=root+36;if(b>43)b-=12;const float m=Q_[pBsMov];int j=(int)(((st%per)+per)%per);auto nx=[&](){return b;};(void)nx;float ve=.62f+.3f*E;const int n5=b+7>48?b-5:b+7;
   if((int)(Q_[pBsSnd]+.5f)==2){bool k=V(p.k[i])>0&&(j==0||m>.15f);if(k){int n=b;if(m>.5f&&i>=10&&r.u()<m*.6f)n=b+12;double du=j==0?std::min(8.,per*.25*.9):1.4;bassOn(n,ve,du);}}
   else if(S==6){static const char*F="9..7..9.6.8..7.5";if(V(F[i])>0&&(i==0||r.u()<.55f+.45f*m)){int n=i==0?b:i==6||i==13?b+12:i==10?n5:b;bassOn(n,ve*V(F[i]),.22);}}
   else if(S==7){int q=i*12/16;bool on=(q*16+11)/12==i;if(on&&(q%3==0||(q%3==2&&m>.5f))){static const int W[4]={0,4,7,9};int z=(j/4)%4;int th=eSc==1?3:4;int n=b+(m>.35f?(W[z]==4?th:W[z]):0);if(n>50)n-=12;bassOn(n,q%3?ve*.7f:ve,q%3?.25:.8);}}
   else{int grid=E>.56f||S==2?2:4;if(m<.25f)grid=per;if(j%grid==0&&(grid!=4||V(p.k[i])>0||j==0||m>.45f)){int n=b;int left=per-j;if(m>.45f&&left<=grid){static const int PG2=0;(void)PG2;n=n5;}else if(m>.7f&&(j/grid)%4==3)n=b+12>50?b:b+12;bassOn(n,(j%4==0?1.f:.82f)*ve,grid>=per?per*sx*.95:grid*sx*(E>.56f?.82:.9));}}}
  // tastiere
  if(Q_[pKyOn]>.5f){const int k=(int)(Q_[pKySnd]+.5f);const float m=Q_[pKyMov];int j=(int)(((st%per)+per)%per);float ve=.38f+.42f*E;const bool sost=k==2||k==3;
   if(k==5){static const int AP[8]={0,2,1,3,2,1,3,2};if(i%2==0&&(j%8==0||r.u()<.35f+.6f*m)){int n=chord[AP[(j/2)%8]]+12;keyOn(n,ve*(j%8?.75f:1),.9);}}
   else if(sost){if(j==0){for(int z=0;z<3;z++)keyOn(chord[z],ve,per*sx*.985);keyOn(root+48>54?root+36:root+48,ve*.8f,per*sx*.985);}}
   else{bool pl=j==0;if(m>.25f&&(S==0||S==2||S==5)&&(i==6||i==12))pl=true;if(S==6&&m>.2f&&(i==3||i==6||i==10))pl=true;if(S==1&&m>.3f&&i%4==0)pl=true;if(S==7&&m>.3f&&(i==6||i==14))pl=true;if((S==3||S==4)&&m>.3f&&i==10)pl=true;
    if(pl){double du=S==6?.3:j==0?std::min(per*sx*.95,3.8):1.2;for(int z=0;z<3;z++)keyOn(chord[z],ve*(j==0?1:.72f)*(.94f+.1f*r.u()),du);if(j==0)keyOn(root+36<40?root+48:root+36,ve*.85f,du);}
    else if(m>.6f&&i%2==0&&S!=6&&S!=7){keyOn(chord[(i/2)%3]+12,ve*.5f,.5);}}}}
 int hroll=0;
 // ---- ascolto della tonalita'
 void hear(float x){x=a2.p(a1.p(x));if(++rc<rd)return;rc=0;ring[rw]=x;rw=(rw+1)&4095;if(rw%1500)return;
  float e=0;for(float q:ring)e+=q*q;if(e<4096*1e-6f)return;const float f6=fs/rd;float c[12]={0};
  for(int n=40;n<88;n++){float w=2*PIf*mtof(n)/f6;if(w>2.6f)break;int N=n<52?4096:2048;float k=2*cosf(w),s1=0,s2=0;for(int i=0;i<N;i++){float h=.5f-.5f*cosf(2*PIf*i/N);float q=ring[(rw-N+i)&4095]*h+k*s1-s2;s2=s1;s1=q;}float m=(s1*s1+s2*s2-k*s1*s2)/(float(N)*N);c[n%12]+=sqrtf(std::max(0.f,m));}
  float mx=1e-9f;for(float q:c)mx=std::max(mx,q);for(int i=0;i<12;i++){float q=c[i]/mx;chroma[i]=chroma[i]*.955f+q*q*.045f;}
  static const float MJ[12]={6.35f,2.23f,3.48f,2.33f,4.38f,4.09f,2.52f,5.19f,2.39f,3.66f,2.29f,2.88f},MN[12]={6.33f,2.68f,3.52f,5.38f,2.60f,3.53f,2.54f,4.75f,3.98f,2.69f,3.34f,3.17f};float mc=0;for(float q:chroma)mc+=q/12;float b1=-9,b2=-9;int bi=0;for(int k=0;k<24;k++){const float*T=k<12?MJ:MN;float mt=0;for(int i=0;i<12;i++)mt+=T[i]/12;float a=0,p=0,q=0;for(int i=0;i<12;i++){float u=chroma[(i+k)%12]-mc,z=T[i]-mt;a+=u*z;p+=u*u;q+=z*z;}float co=a/sqrtf(p*q+1e-9f);if(co>b1){b2=b1;b1=co;bi=k;}else if(co>b2)b2=co;}
  heard++;if(heard>14&&b1>.55f){if(bi==cand)candN++;else{cand=bi;candN=0;}if(candN>=(kGot<0?3:14)&&b1-b2>.02f)kGot=bi;}}
 int heard=0,cand=-1,candN=0;bool lis=false;
 void setTransport(bool playing,double beatPos,double tempo){hostRun=playing;hostPpq=beatPos;hostBpm=(float)tempo;}
 bool hostRun=false;double hostPpq=0;float hostBpm=0;
 void sync(){if(first){memcpy(Q_,P_,sizeof Q_);first=false;}else for(int k=0;k<kNumIn;k++){if(PI[k].opt||k==pBpm)Q_[k]=P_[k];else{float d=P_[k]-Q_[k];Q_[k]+=fabsf(d)<1e-4f*(PI[k].mx-PI[k].mn)?d:d*std::min(1.f,.16f*48000/fs);}}
  const int kb=(int)(Q_[pBsSnd]+.5f),kk=(int)(Q_[pKySnd]+.5f);if(kb!=cb){cb=kb;using namespace tk;float*q=sb.P_;for(int k=0;k<tk::kNumIn;k++)q[k]=tk::PI[k].def;q[tk::pSpcOn]=0;q[tk::pVib]=0;q[tk::pCho]=0;
   if(kb==1){q[tk::pWave]=2;q[tk::pColor]=.6f;q[tk::pSub]=.35f;q[tk::pDec]=.5f;q[tk::pSus]=.3f;q[tk::pRel]=.08f;q[tk::pAtt]=0;q[tk::pDrv]=.15f;}
   else if(kb==2){q[tk::pWave]=7;q[tk::pColor]=.45f;q[tk::pCut]=1;q[tk::pDec]=.85f;q[tk::pSus]=.1f;q[tk::pAtt]=0;q[tk::pRel]=.14f;q[tk::pDrv]=.35f;q[tk::pGlide]=.18f;}
   else{q[tk::pWave]=0;q[tk::pDet]=.12f;q[tk::pSub]=.5f;q[tk::pCut]=.34f;q[tk::pRes]=.2f;q[tk::pEnv]=.4f;q[tk::pDec]=.45f;q[tk::pSus]=.45f;q[tk::pRel]=.08f;q[tk::pAtt]=0;q[tk::pDrv]=.2f;}sb.first=true;sb.cc(120,0);}
  if(kk!=ck){ck=kk;float*q=pad.P_;for(int k=0;k<tk::kNumIn;k++)q[k]=tk::PI[k].def;q[tk::pSpcOn]=0;if(kk==2){q[tk::pWave]=0;q[tk::pDet]=.5f;q[tk::pCut]=.56f;q[tk::pAtt]=.3f;q[tk::pSus]=.9f;q[tk::pRel]=.5f;q[tk::pCho]=.8f;q[tk::pWid]=.9f;}else if(kk==3){q[tk::pWave]=5;q[tk::pDet]=.4f;q[tk::pAtt]=.34f;q[tk::pSus]=.9f;q[tk::pRel]=.5f;q[tk::pCho]=.6f;q[tk::pWid]=.9f;q[tk::pVib]=.1f;}else if(kk==4){q[tk::pWave]=2;q[tk::pColor]=.4f;q[tk::pAtt]=0;q[tk::pDec]=.72f;q[tk::pSus]=.1f;q[tk::pRel]=.35f;q[tk::pCho]=.45f;q[tk::pTrk]=.8f;}else{q[tk::pWave]=3;q[tk::pColor]=.5f;q[tk::pAtt]=0;q[tk::pDec]=.55f;q[tk::pSus]=0;q[tk::pRel]=.45f;q[tk::pCho]=.2f;}pad.first=true;pad.cc(120,0);}
  db.P_[bt::pAtk]=.45f+.4f*Q_[pPunch];db.P_[bt::pComp]=.2f+.5f*Q_[pPunch];db.P_[bt::pRev]=Q_[pRoomD]*.7f;db.P_[bt::pRType]=Q_[pKit]>.5f&&((int)(Q_[pStyle]+.5f)==1||(int)(Q_[pStyle]+.5f)==2)?2:0;db.P_[bt::pSize]=.55f;db.P_[bt::pClip]=.15f+.3f*Q_[pPunch];
  bool l=Q_[pListen]>.5f;if(l&&!lis){for(auto&x:chroma)x=0;heard=0;kGot=-1;cand=-1;candN=0;}lis=l;P_[oKeyD]=l?(float)kGot:-1;}
 int cb=-1,ck=-1;
 void process(const float*iL,const float*iR,float*oL,float*oR,int n){bool go=hostRun||Q_[pPlay]>.5f||P_[pPlay]>.5f;bpm=hostRun&&hostBpm>20?hostBpm:P_[pBpm];if(hostRun){if(fabs(hostPpq-ppq)>.02||!wasRun){ppq=hostPpq;lastStep=(long)ceil(ppq*4-1e-6)-1;if(!wasRun)crashNext=true;while(nOff)offNow(0);}}if(go&&!wasRun&&!hostRun){ppq=0;lastStep=-1;crashNext=true;nch=0;}if(!go&&wasRun)silence();wasRun=go;run=go;
  while(n>0){int m=std::min(n,32);sync();run32(iL,iR,oL,oR,m);iL+=m;iR+=m;oL+=m;oR+=m;n-=m;}}
 void run32(const float*iL,const float*iR,float*oL,float*oR,int n){const float in=expf(Q_[pInput]*.11512925f),out=Q_[pTuner]>.5f?0:expf(Q_[pOut]*.11512925f);float mx=0;float D[2][32],B[2][32],K[2][32],X[2][32];memset(D,0,sizeof D);memset(B,0,sizeof B);memset(K,0,sizeof K);
  for(int i=0;i<n;i++){float a=iL[i],b=iR[i];if(!(fabsf(a)<50))a=0;if(!(fabsf(b)<50))b=0;a*=in;b*=in;X[0][i]=a;X[1][i]=b;float x=.5f*(a+b),ax=fabsf(x);mx=std::max(mx,ax);env+=(ax>env?.01f:.00012f)*48000/fs*(ax-env);if(lis)hear(x);if(tr.push(x,env,.003f))P_[oNote]=tr.voiced?ftom(tr.freq):0;}
  // energia: manopola, piu' quanto forte suoni
  {float l=clampf((20*log10f(env+1e-5f)+44)/30,0,1);float f=Q_[pFollow];float t=env>.002f||loud>.01f?Q_[pEnergy]+f*(l-.55f)*.9f:Q_[pEnergy];loud+=.002f*(l-loud);en+=(1-expf(-n/(fs*1.2f)))*(clampf(t,.05f,1)-en);}
  if(run){double d=n/(double)fs*bpm/60.;double end=ppq+d;for(int g=0;g<4;g++){long k=lastStep+1;double at=k*.25;if(k&1)at+=Q_[pSwing]*.085;if(at<end){lastStep=k;if(at>=ppq-.13)step(k);}else break;}ppq=end;for(int i=0;i<nOff;)if(offT[i]<=ppq)offNow(i);else i++;P_[oBeat]=(float)fmod(ppq,16.);if(hroll>0){rollT-=d;if(rollT<=0){drum(3,.45f);rollT=.0833;hroll--;}}}
  for(auto&q:v){if(q.s<0)continue;const short*d=bk->d[q.s];const int N=bk->n[q.s],c=BANK[q.s].ch;float(*T)[32]=q.bus==0?D:q.bus==1?B:K;for(int i=0;i<n;i++){int p=(int)q.pos;if(p>=N-2){q.s=-1;break;}float f=(float)(q.pos-p);float a,b;if(c==2){a=d[p*2]+f*(d[p*2+2]-d[p*2]);b=d[p*2+1]+f*(d[p*2+3]-d[p*2+1]);}else a=b=d[p]+f*(d[p+1]-d[p]);if(q.dk>0){q.env-=q.dk;if(q.env<=0){q.s=-1;break;}}const float g=q.env/32768;T[0][i]+=a*g*q.gl;T[1][i]+=b*g*q.gr;q.pos+=q.inc;}}
  {float a[32],b[32];if(cb!=0){sb.process(a,b,n);for(int i=0;i<n;i++){float m=.5f*(a[i]+b[i])*(cb==2?1.0f:1.5f);B[0][i]+=m;B[1][i]+=m;}}if(ck>=2){pad.process(a,b,n);for(int i=0;i<n;i++){K[0][i]+=a[i]*.9f;K[1][i]+=b[i]*.9f;}}}
  db.process(D[0],D[1],D[0],D[1],n);
  for(int i=0;i<n;i++){float vd=s[0].p(Q_[pDrVol]*Q_[pDrVol]*1.5f*Q_[pDrOn]),vb=s[1].p(Q_[pBsVol]*Q_[pBsVol]*1.75f*Q_[pBsOn]),vk=s[2].p(Q_[pKyVol]*Q_[pKyVol]*3.7f*Q_[pKyOn]),vt=s[3].p(Q_[pThru]*Q_[pThru]*1.6f),rx=s[4].p(Q_[pRev]*Q_[pMxOn]);float kl=khp[0].p(K[0][i])*vk,kr=khp[1].p(K[1][i])*vk;float bl=bhp[0].p(B[0][i])*vb;float l=D[0][i]*vd+bl+kl,r_=D[1][i]*vd+bl+kr;{float w=s[5].p(Q_[pWarm]);if((ctl&63)==0){wa[0].set(Q_[pWarm]);wa[1].set(Q_[pWarm]);}l=wa[0].p(l,w);r_=wa[1].p(r_,w);}
   float wl=0,wr=0;rv.tick((kl*1.1f+X[0][i]*vt*.5f+D[0][i]*vd*.10f)*rx,(kr*1.1f+X[1][i]*vt*.5f+D[1][i]*vd*.10f)*rx,.62f,wl,wr);l+=wl*.8f+X[0][i]*vt;r_+=wr*.8f+X[1][i]*vt;float og=s[6].p(out);l*=og;r_*=og;{float z=std::max(fabsf(l),fabsf(r_)),t=z>.92f?.92f/z:1.f;if(t<limG)limG=t;else limG+=(1-limG)*.00025f*48000/fs;l*=limG;r_*=limG;}oL[i]=l;oR[i]=r_;ctl++;}
  P_[oLevel]=std::max(mx,P_[oLevel]*powf(.5f,n/(fs*.12f)));}
 double rollT=0;
};
}
