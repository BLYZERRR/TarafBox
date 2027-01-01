#include "DistrhoUI.hpp"
#if defined(PROD_JAM)
 #include "jam_params.hpp"
#elif defined(PROD_TASTI)
 #include "tasti_params.hpp"
#elif defined(PROD_TOBE)
 #include "tobe_params.hpp"
#elif defined(PROD_VOCE)
 #include "voce_params.hpp"
#else
 #include "params.hpp"
#endif
#include "fonts.hpp"
#if   defined(PROD_RACK)
 #include "gfx_HertaRack.hpp"
#else
 #include "gfx_Herta.hpp"
#endif
#include "testi.hpp"
#include <cmath>
#include <memory>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
extern "C" const unsigned char tb_gfx[];
#ifdef PROD_TASTI
static const bool SYNTH=true;
#else
static const bool SYNTH=false;
#endif
START_NAMESPACE_DISTRHO
using lingua::tr;
typedef DGL_NAMESPACE::Color C;
static C hex(uint32_t h,float a=1){return C(int(h>>16&255),int(h>>8&255),int(h&255),a);}
static const float LW=1200,LH=760,SY=64,DY=664; // coordinate logiche: barra, scena (600), base
static const uint32_t INK=0x241003,ORANGE=0xFF9428,CREAM=0xEFE3C8,GOLD=0xD9AE6B,DARK=0x120D08;
enum{KA,KB,SEL,TOG,FOOT,TILE,PREV,NEXT,LCDZ,MICZ,IRB,CALB,SRCB,PWR,MUTB,LANGB,AMPP,AMPN_,CABP,CABN_,KEYZ};
struct Ctl{int t,p;float x,y,w,h;int tab,v;const char*lab;float s;};
static const char*NIT[]={"DO","DO#","RE","RE#","MI","FA","FA#","SOL","SOL#","LA","LA#","SI"};
static const char*NEN[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static const char*nota(int i){i=((i%12)+12)%12;return lingua::cur==lingua::EN?NEN[i]:NIT[i];}
static const bool LIGHT[]={0,1,1,1,1,0,1,1,0,0};
#ifdef PROD_RACK
static const bool MLIGHT[]={0,1,0,0,0,1};
#endif
static std::string up(const char*s){std::string o;for(const unsigned char*p=(const unsigned char*)s;*p;p++){if(*p>='a'&&*p<='z')o+=char(*p-32);else if(*p==0xC3&&p[1]>=0xA0&&p[1]!=0xB7){o+=char(0xC3);o+=char(p[1]-32);p++;}else if((*p==0xC4&&p[1]==0x83)){o+=char(0xC4);o+=char(0x82);p++;}else if(*p==0xC8&&(p[1]==0x9B||p[1]==0x99)){o+=char(0xC8);o+=char(p[1]-1);p++;}else o+=char(*p);}return o;}
#ifndef PROD_RACK
// punta dei due microfoni davanti a ogni cassa: posizione 0, corsa fino a posizione 1, grandezza
struct Cono{float ax,ay,al,bx,by,bl,q;};
static const Cono CONI[]={{700,229,118,700,229,-118,1.15f},{330,229,-118,870,229,118,1.15f},{461,128,-69,739,128,69,.92f},{461,128,-69,739,128,69,.92f},{461,128,-69,739,128,69,.92f},{461,128,-69,739,128,69,.92f},{300,205,205,862,205,-232,1.15f}};
static const float DISTY=92;
static int scenaCassa(int c){return c==5?2:c>5?5:c;}
#endif
class AmpUI:public UI{
 float v[kNumAll];std::vector<Ctl>K;std::unique_ptr<NanoImage>im[GFX_N];int tab=1,drag=-1,hover=-1,preset=0,touch=-1,hot=0,hovP=-1;double dy=0;float dv=0,glow=0,vu=0;bool list=false,downFoot=false,moved=false;FontId fb,ft,fl,fd,fs_;uint lastClick=0;int lastK=-1,lastP=-1;std::string irName;bool crudo=false;/* nomi propri: non si traducono */int cal=0;float calPk=0;int over=0,keyDn=-1;float gx=0,gy=0;
 void add(int t,int p,float x,float y,int tb,const char*l=0,float s=1,int val=0,float w=0,float h=0){K.push_back({t,p,x,y,w,h,tb,val,l,s});}
public:
 AmpUI():UI(DISTRHO_UI_DEFAULT_WIDTH,DISTRHO_UI_DEFAULT_HEIGHT){
  static bool letta=false;if(!letta){lingua::carica();letta=true;}
  fb=createFontFromMemory("b",fontBold,sizeof fontBold,false);ft=createFontFromMemory("t",fontText,sizeof fontText,false);fl=createFontFromMemory("l",fontLcd,sizeof fontLcd,false);fd=createFontFromMemory("d",fontBig,sizeof fontBig,false);fs_=createFontFromMemory("s",fontSer,sizeof fontSer,false);
  setGeometryConstraints(600,380,true);const double sf=getScaleFactor();if(sf>1.05)setSize(uint(DISTRHO_UI_DEFAULT_WIDTH*sf),uint(DISTRHO_UI_DEFAULT_HEIGHT*sf));
  for(int i=0;i<kNumAll;i++)v[i]=PI[i].def;
  // barra alta
  add(LCDZ,-1,600,32,-1,0,1,0,520,52);add(PREV,-1,318,32,-1,0,1,0,36,44);add(NEXT,-1,882,32,-1,0,1,0,36,44);
  for(int i=0;i<3;i++)add(LANGB,-1,1104+i*32,32,-1,lingua::COD[i],1,i,32,28);
  // base
  add(KA,pInput,58,DY+38,-1,SYNTH?L("VOLUME","VOLUM"):L("INGRESSO","INTRARE"),.60f);add(KA,pWarm,142,DY+38,-1,L("CALORE","CĂLDURĂ"),.60f);add(KA,pOut,1142,DY+38,-1,L("USCITA","IEȘIRE"),.60f);
#ifdef PROD_RACK
  tab=0;auto cx=[](int i){return 115.f+i*194;};const float y1=SY+216,y2=SY+342;const float A=45;
  auto K4=[&](int m,int p,int k,const char*l,float q=1.34f){add(KB,p,cx(m)+(k&1?A:-A),k>1?y2:y1,0,l,q>1?q:1.34f);};
#if defined(PROD_VOCE)
  #include "rack_voce.inc"
#elif defined(PROD_JAM)
  #include "rack_jam.inc"
#elif defined(PROD_TASTI)
  #include "rack_tasti.inc"
#else
  #include "rack_tobe.inc"
#endif
  for(int i=0;i<6;i++)if(F[i]>=0)add(PWR,F[i],cx(i),SY+504,0,0,1,0,104,46);
  add(MUTB,pTuner,960,32,-1,L("MUTO","MUT"),1,0,84,28);if(!SYNTH)add(CALB,-1,1044,32,-1,L("CALIBRA","CALIBREAZĂ"),1,0,76,28);
#ifdef PROD_TASTI
  add(KEYZ,-1,580,DY+49,-1,0,1,0,748,78);
#endif
#else
  static const char*T[]={L("PEDALI","PEDALE"),"AMPLI",L("CASSA","BOXĂ"),L("ACCORDA","ACORDOR")};for(int i=0;i<4;i++)add(TILE,-1,295+i*190,DY+48,-1,T[i],1,i,178,78);
  auto cx=[](int i){return 115.f+i*194;};const float y1=SY+152,y2=SY+262,O=38;
  add(KB,pComp,cx(0),SY+206,0,L("COMPRESSIONE","COMPRESIE"),1.9f);add(KB,pBoost,cx(1),SY+206,0,L("SPINTA","BOOST"),1.9f);
  add(KB,pDrive,cx(2)-O,y1,0,"DRIVE",1.16f);add(KB,pTone,cx(2)+O,y1,0,L("TONO","TON"),1.16f);add(KB,pLevel,cx(2)-O,y2,0,L("LIVELLO","NIVEL"),1.16f);add(SEL,pDrvType,cx(2)+O,y2,0,0,.78f);
  add(KB,pRate,cx(3)-O,y1,0,L("VELOCITÀ","VITEZĂ"),1.16f);add(KB,pDepth,cx(3)+O,y1,0,L("INTENSITÀ","INTENSITATE"),1.16f);add(SEL,pMod,cx(3),y2,0,0,.86f);
  add(KB,pDelay,cx(4)-O,y1,0,"MIX",1.16f);add(KB,pTime,cx(4)+O,y1,0,L("TEMPO","TIMP"),1.16f);add(KB,pFeedback,cx(4),y2,0,L("RIPETIZIONI","REPETĂRI"),1.16f);
  add(KB,pReverb,cx(5)-O,y1,0,"MIX",1.16f);add(KB,pSize,cx(5)+O,y1,0,L("AMBIENTE","SPAȚIU"),1.16f);add(KB,pShim,cx(5)-O,y2,0,"SHIMMER",1.16f);add(SEL,pRevType,cx(5)+O,y2,0,0,.78f);
  static const int F[]={pCompOn,pBoostOn,pDrvOn,pModOn,pDlyOn,pRevOn};for(int i=0;i<6;i++)add(FOOT,F[i],cx(i),SY+486,0,0,1);
  // ampli
  const float ay=SY+352;auto ax=[](int i){return 178.f+i*105.5f;};const float as=.86f;
  add(SEL,pAmp,ax(0),ay,1,"AMPLI",as);add(KA,pGain,ax(1),ay,1,"GAIN",as);add(TOG,pBright,ax(2),ay,1,L("BRILLANTE","STRĂLUCIRE"),as);add(KA,pBass,ax(3),ay,1,L("BASSI","JOASE"),as);add(KA,pMid,ax(4),ay,1,L("MEDI","MEDII"),as);add(KA,pTreble,ax(5),ay,1,L("ALTI","ÎNALTE"),as);add(KA,pPres,ax(6),ay,1,L("PRESENZA","PREZENȚĂ"),as);add(KA,pGate,ax(7),ay,1,"GATE",as);add(TOG,pDouble,ax(8),ay,1,L("DOPPIA","DUBLARE"),as);
  add(AMPP,-1,42,SY+262,1,0,1,0,60,90);add(AMPN_,-1,1158,SY+262,1,0,1,0,60,90);
  // cassa e microfoni
  add(MICZ,pBMic,0,0,2,"B",1,1,150,120);add(MICZ,pMic,0,0,2,"A",1,0,150,120);add(CABP,-1,24,SY+229,2,0,1,0,44,80);add(CABN_,-1,1176,SY+229,2,0,1,0,44,80);
  const float cy=SY+521,cs=.80f;add(SEL,pCab,120,cy,2,L("CASSA","BOXĂ"),cs);add(KA,pRoom,216,cy,2,L("STANZA","CAMERĂ"),cs);add(KA,pLoCut,306,cy,2,L("TAGLIO BASSI","TAIE JOASE"),cs);add(KA,pHiCut,396,cy,2,L("TAGLIO ALTI","TAIE ÎNALTE"),cs);
  add(SEL,pMicT,510,cy,2,L("MICROFONO A","MICROFON A"),cs);add(KA,pMicV,604,cy,2,L("VOLUME A","VOLUM A"),cs);add(TOG,pBOn,692,cy,2,L("ACCENDI B","PORNEȘTE B"),cs);add(SEL,pBT,788,cy,2,L("MICROFONO B","MICROFON B"),cs);add(KA,pBV,882,cy,2,L("VOLUME B","VOLUM B"),cs);add(TOG,pCabOn,972,cy,2,L("ATTIVA","ACTIVĂ"),cs);
  add(IRB,-1,1066,cy,2,L("CARICA LA TUA IR","ÎNCARCĂ IR-UL TĂU"),1,0,112,46);
  add(SRCB,pSrc,960,32,-1,0,1,0,104,28);add(CALB,-1,1052,32,-1,L("CALIBRA","CALIBREAZĂ"),1,0,68,28);
#endif
 }
protected:
 float sc()const{return getWidth()/LW;}
 NanoImage&I(int i){if(!im[i])im[i].reset(new NanoImage(createImageFromMemory(tb_gfx+GFX[i].off,GFX[i].size,IMAGE_GENERATE_MIPMAPS)));return *im[i];}
 void libera(int i){im[i].reset();}
 void match(){for(int i=0;i<NPR;i++){float q[kNumIn];presetValues(i,q);bool ok=true;for(int k=0;k<kNumIn&&ok;k++)if(!isRig(k)&&fabsf(q[k]-v[k])>.002f*(PI[k].mx-PI[k].mn))ok=false;if(ok){preset=i;return;}}}
 bool edited(){float q[kNumIn];presetValues(preset,q);for(int k=0;k<kNumIn;k++)if(!isRig(k)&&fabsf(q[k]-v[k])>.002f*(PI[k].mx-PI[k].mn))return true;return false;}
 void parameterChanged(uint32_t i,float x)override{if(i>=kNumAll||v[i]==x)return;v[i]=x;if(i<kNumIn&&drag<0)match();repaint();}
#ifndef PROD_RACK
 void stateChanged(const char*k,const char*x)override{if(strcmp(k,"ir"))return;std::string p=x?x:"";size_t q=p.find_last_of("/\\");irName=q==std::string::npos?p:p.substr(q+1);if(irName.size()>18)irName=irName.substr(0,16)+"...";if(!p.empty())v[pCab]=5;repaint();}
#endif
 void programLoaded(uint32_t i)override{if(i<(uint32_t)NPR){preset=i;presetValues(i,v);repaint();}}
 void uiIdle()override{float g=v[oLevel];if(g>1.0f)over=60;else if(over>0&&--over==0)repaint();
  if(cal>0){calPk=std::max(calPk,g/powf(10,v[pInput]/20));if(--cal==0&&calPk>.003f){float d=-8-20*log10f(calPk);tap(pInput,roundf(std::min(24.f,std::max(-24.f,d))*2)/2);calPk=0;touch=pInput;hot=160;}repaint();}
  float a=std::min(1.f,g*2.2f);glow+=(a>glow?.5f:.06f)*(a-glow);if(glow<.004f&&a<.004f)glow=0;if(hot>0&&drag<0&&--hot==0){touch=-1;repaint();}
  float t=g>1e-4f?std::min(1.06f,std::max(0.f,1+20*log10f(g)/40)):0;float n=vu+(t>vu?.22f:.10f)*(t-vu);if(n<.002f)n=0;if(fabsf(n-vu)>.0008f||glow>.01f){vu=n;repaint();}else vu=n;}
 void set(int p,float x){const PInfo&q=PI[p];x=x<q.mn?q.mn:x>q.mx?q.mx:x;v[p]=x;setParameterValue(p,x);touch=p;hot=70;repaint();}
 void tap(int p,float x){editParameter(p,true);set(p,x);editParameter(p,false);}
 void gira(int p,int d){int n=PI[p].nopt;int i=(int)(v[p]+.5f);
#ifndef PROD_RACK
  do i=(i+d+n)%n;while(p==pCab&&i==5&&irName.empty());
#else
  i=(i+d+n)%n;
#endif
  tap(p,(float)i);match();}
 void load(int i){preset=(i+NPR)%NPR;float q[kNumIn];presetValues(preset,q);for(int k=0;k<kNumIn;k++)if(!isRig(k)&&fabsf(q[k]-v[k])>1e-6f)tap(k,q[k]);touch=-1;hot=0;repaint();}
#ifndef PROD_RACK
 const Cono&cono(){return CONI[std::min(6,std::max(0,(int)(v[pCab]+.5f)))];}
 void punta(int b,float&x,float&y,float&q){const Cono&c=cono();float d=v[b?pBDist:pDist];x=b?c.bx+c.bl*v[pBMic]:c.ax+c.al*v[pMic];y=SY+(b?c.by:c.ay)+d*DISTY;q=c.q*(1+.30f*d);}
#endif
#ifndef PROD_RACK
 float verso(int b){return (b?-1.f:1.f)*((int)(v[pCab]+.5f)==0?1.f:-1.f);} // da che parte sporge il corpo del microfono
#endif
 void area(const Ctl&c,float&x,float&y,float&w,float&h){x=c.x;y=c.y;if(c.w>0){w=c.w;h=c.h;
#ifndef PROD_RACK
   if(c.t==MICZ){float q;punta(c.v,x,y,q);w*=q;h*=q;x+=verso(c.v)*w*.38f;y+=h*.34f;}
#endif
   return;}float s=c.s;if(c.t==KA||c.t==SEL){w=h=86*s;}else if(c.t==KB)w=h=62*s;else if(c.t==TOG){w=54;h=84;}else if(c.t==FOOT){w=130;h=120;}else w=h=100*s;}
 int hit(double x,double y){for(int i=(int)K.size()-1;i>=0;i--){const Ctl&c=K[i];if(c.tab>=0&&c.tab!=tab)continue;float a,b,w,h;area(c,a,b,w,h);if(fabs(x-a)<=w/2&&fabs(y-b)<=h/2)return i;}return -1;}
 static bool isK(int t){return t==KA||t==KB||t==SEL;}
 static float CW(){return 1136.f/NCAT;}
 void cell(int i,float&x,float&y){int row=0;for(int k=0;k<i;k++)if(PR[k].cat==PR[i].cat)row++;int c=PR[i].cat;x=36+c*CW();y=SY+66+row*47.f;}
 int cella(double x,double y){for(int i=0;i<NPR;i++){float a,b;cell(i,a,b);if(x>=a&&x<a+CW()-6&&y>=b&&y<b+46)return i;}return -1;}
#ifdef PROD_TASTI
 static const int K0=36,KNB=35;// 5 ottave: tasti bianchi
 static int bianco(int i){static const int w[]={0,2,4,5,7,9,11};return K0+i/7*12+w[i%7];}
 int tasto(double x,double y){float x0=206,w=748.f/KNB;if(x<x0||x>=x0+748||y<DY+10||y>DY+88)return -1;if(y<DY+56)for(int i=0;i<KNB;i++){int s=i%7;if(s==2||s==6)continue;float c=x0+(i+1)*w;if(fabs(x-c)<w*.32f)return bianco(i)+1;}return bianco((int)((x-x0)/w));}
 void suona(int n){if(n==keyDn)return;if(keyDn>=0)sendNote(0,keyDn,0);keyDn=n;if(n>=0)sendNote(0,n,100);repaint();}
#endif
 bool onMouse(const MouseEvent&ev)override{double x=ev.pos.getX()/sc(),y=ev.pos.getY()/sc();if(ev.button!=1)return false;
  if(!ev.press){bool r=downFoot;downFoot=false;
#ifdef PROD_TASTI
   if(keyDn>=0){suona(-1);r=true;}
#endif
   if(drag>=0){const Ctl q=K[drag];drag=-1;
#ifndef PROD_RACK
    if(q.t==MICZ){editParameter(q.v?pBMic:pMic,false);editParameter(q.v?pBDist:pDist,false);}else
#endif
    {if(q.t==SEL&&!moved){float n=v[q.p]+1;set(q.p,n>PI[q.p].mx?PI[q.p].mn:n);}editParameter(q.p,false);}hot=50;match();r=true;}if(r)repaint();return r;}
  int k=hit(x,y);if(list&&!(k>=0&&K[k].t==LANGB)){if(y>SY&&y<DY+96){int i=cella(x,y);if(i>=0)load(i);list=false;repaint();return true;}if(k>=0&&(K[k].t==LCDZ)){list=false;repaint();return true;}if(k<0||(K[k].t!=PREV&&K[k].t!=NEXT))list=false;}
  if(k<0){repaint();return false;}const Ctl c=K[k];
  switch(c.t){case LCDZ:list=true;hovP=-1;repaint();return true;case PREV:load(preset-1);return true;case NEXT:load(preset+1);return true;case LANGB:lingua::scegli(c.v);repaint();return true;
   case TILE:if((c.v==3)!=(tab==3))tap(pTuner,c.v==3);tab=c.v;touch=-1;hot=0;repaint();return true;
#ifdef PROD_TASTI
   case KEYZ:suona(tasto(x,y));return true;
#endif
#ifndef PROD_RACK
   case IRB:requestStateFile("ir");return true;case AMPP:gira(pAmp,-1);return true;case AMPN_:gira(pAmp,1);return true;case CABP:gira(pCab,-1);return true;case CABN_:gira(pCab,1);return true;
   case SRCB:tap(pSrc,v[pSrc]>.5f?0:1);return true;
   case MICZ:if(c.v&&v[pBOn]<.5f)tap(pBOn,1);{float a,b,q;punta(c.v,a,b,q);gx=a-x;gy=b-y;}drag=k;touch=c.v?pBMic:pMic;editParameter(c.v?pBMic:pMic,true);editParameter(c.v?pBDist:pDist,true);repaint();return true;
#endif
   case CALB:cal=cal?0:360;calPk=0;touch=-1;hot=0;repaint();return true;case PWR:case MUTB:tap(c.p,v[c.p]>.5f?0:1);match();return true;
   case FOOT:downFoot=true;lastK=k;/*fallthrough*/case TOG:tap(c.p,v[c.p]>.5f?0:1);match();return true;}
  if(lastK==k&&ev.time-lastClick<350&&c.t!=SEL){tap(c.p,PI[c.p].def);lastK=-1;match();return true;}lastK=k;lastClick=ev.time;
  moved=false;drag=k;dy=y;dv=v[c.p];touch=c.p;editParameter(c.p,true);repaint();return true;}
 bool onMotion(const MotionEvent&ev)override{double x=ev.pos.getX()/sc(),y=ev.pos.getY()/sc();
#ifdef PROD_TASTI
  if(keyDn>=0){int n=tasto(x,y);if(n>=0)suona(n);return true;}
#endif
#ifndef PROD_RACK
  if(drag>=0&&K[drag].t==MICZ){const bool b=K[drag].v;const Cono&c=cono();float p=(float)((x+gx)-(b?c.bx:c.ax))/(b?c.bl:c.al),d=(float)((y+gy)-SY-(b?c.by:c.ay))/DISTY;const int pd=b?pBDist:pDist,pp=b?pBMic:pMic;p=std::min(1.f,std::max(0.f,p));d=std::min(1.f,std::max(0.f,d));if(fabsf(d-v[pd])>.004f)set(pd,d);if(fabsf(p-v[pp])>.004f)set(pp,p);return true;}
#endif
  if(drag>=0){int p=K[drag].p;const PInfo&q=PI[p];float d=(dy-y)*(ev.mod&kModifierShift?.0010f:.0055f);dy=y;dv+=d*(q.mx-q.mn);dv=dv<q.mn?q.mn:dv>q.mx?q.mx:dv;float n=q.opt?roundf(dv):dv;if(n!=v[p]){moved=true;set(p,n);}return true;}
  if(list){int i=cella(x,y);if(i!=hovP){hovP=i;repaint();}}int h=hit(x,y);if(list&&h>=0&&K[h].y>SY)h=-1;if(h!=hover){hover=h;repaint();}return false;}
 bool onScroll(const ScrollEvent&ev)override{if(list)return true;int k=hit(ev.pos.getX()/sc(),ev.pos.getY()/sc());if(k<0)return false;float dir=ev.delta.getY()>0?1:-1;if(K[k].t==LCDZ){load(preset-(int)dir);return true;}if(!isK(K[k].t))return false;const PInfo&q=PI[K[k].p];float st=q.opt?1:(q.mx-q.mn)*.02f;tap(K[k].p,v[K[k].p]+dir*st);match();return true;}
 // ---- disegno
 float misura(FontId f,float s,const char*t,float sp=0){fontFaceId(f);fontSize(s);textLetterSpacing(sp);Rectangle<float>b;float w=textBounds(0,0,t,nullptr,b);textLetterSpacing(0);return w;}
 void txt(FontId f,float x,float y,float s,const char*t0,const C&c,int al=ALIGN_CENTER|ALIGN_MIDDLE,float sp=0,float max=0){const char*t=crudo?t0:tr(t0);if(max>0){float w=misura(f,s,t,sp);if(w>max)s*=max/w;}fontFaceId(f);fontSize(s);textAlign(al);textLetterSpacing(sp);fillColor(c);text(x,y,t,nullptr);textLetterSpacing(0);}
 void img(int i,float x,float y,float w,float h,float a=1){beginPath();rect(x,y,w,h);fillPaint(imagePattern(x,y,w,h,0,I(i),a));fill();}
 void spr(int i,float cx,float cy,float s,float a=1){float w=GFX[i].w*s,h=GFX[i].h*s;img(i,cx-w/2,cy-h/2,w,h,a);}
 std::string opz(int p){const char*o=PI[p].opt[(int)(v[p]+.5f)];
#ifndef PROD_RACK
  if(p==pAmp)return up(o);
#endif
  return up(tr(o));}
 std::string nomeP(int p){return up(tr(PI[p].name));}
 std::string val(int p){char b[64];const PInfo&q=PI[p];if(q.opt)return opz(p);if(!strcmp(q.unit,"dB"))snprintf(b,64,"%+.1f dB",v[p]);
#ifndef PROD_RACK
  else if((p==pMic||p==pBMic)&&v[pCab]<5.5f)snprintf(b,64,tr(L("%.0f%% VERSO IL BORDO","%.0f%% SPRE MARGINE")),100*v[p]);
  else if(p==pDist||p==pBDist)snprintf(b,64,"%.0f cm",30*v[p]);
#endif
  else if(q.mx>2)snprintf(b,64,"%.0f %s",v[p],q.unit);else snprintf(b,64,"%.0f%%",100*(v[p]-q.mn)/(q.mx-q.mn));return b;}
 void led(float x,float y,bool on,uint32_t c,float r=5){if(on){beginPath();circle(x,y,r*4.5f);fillPaint(radialGradient(x,y,r*.5f,r*4.5f,hex(c,.55f),hex(c,0)));fill();}beginPath();circle(x,y,r+1.2f);fillColor(hex(0,.55f));fill();beginPath();circle(x,y,r);fillPaint(radialGradient(x-r*.3f,y-r*.3f,0,r*1.2f,on?hex(0xFFF0D0):hex(0x4A2A22),on?hex(c):hex(0x1A0C0A)));fill();}
 void ticks(const Ctl&c,uint32_t col,int n){float r0=40*c.s,r1=45*c.s;for(int i=0;i<n;i++){float a=n>1?(-.75f+1.5f*i/(n-1))*M_PI-M_PI/2:-M_PI/2;beginPath();moveTo(c.x+cosf(a)*r0,c.y+sinf(a)*r0);lineTo(c.x+cosf(a)*r1,c.y+sinf(a)*r1);strokeColor(hex(col,.85f));strokeWidth(i%5==0||n<11?2.f:1.1f);stroke();}}
 // arco luminoso del valore: appare quando tocchi o passi sopra
 void arco(int i,float r,float t,bool bip){const Ctl&c=K[i];bool on=drag==i||hover==i||(touch==c.p&&hot>0);if(!on)return;float a0=(-.75f+(bip?.75f:0))*M_PI-M_PI/2,a=(-.75f+1.5f*t)*M_PI-M_PI/2;if(fabsf(a-a0)<.02f)return;for(int k=0;k<2;k++){beginPath();if(a>a0)arc(c.x,c.y,r,a0,a,NanoVG::CW);else arc(c.x,c.y,r,a,a0,NanoVG::CW);strokeColor(hex(ORANGE,k?1:.28f));strokeWidth(k?2.6f:8);lineCap(NanoVG::ROUND);stroke();}}
 void freccia(float x,float y,float d,bool ho){for(int k=0;k<2;k++){beginPath();moveTo(x-d*.5f,y-fabsf(d)*1.1f);lineTo(x+d*.5f,y);lineTo(x-d*.5f,y+fabsf(d)*1.1f);strokeColor(k?hex(ho?ORANGE:CREAM,ho?1:.85f):hex(0,.45f));strokeWidth(k?2.6f:6);lineCap(NanoVG::ROUND);lineJoin(NanoVG::ROUND);stroke();}}
 void pill(const Ctl&c,bool on,bool ho,const char*t,float fs=11.5f){beginPath();roundedRect(c.x-c.w/2,c.y-c.h/2,c.w,c.h,5);fillPaint(linearGradient(0,c.y-c.h/2,0,c.y+c.h/2,hex(on?0xFFA94A:0x2C2723),hex(on?0xF07F16:0x1C1815)));fill();strokeColor(hex(on?0xFFC98A:GOLD,ho?.8f:.28f));strokeWidth(1);stroke();txt(ft,c.x,c.y+.5f,fs,t,hex(on?0x2A0E00:CREAM,ho||on?1:.86f),ALIGN_CENTER|ALIGN_MIDDLE,.3f,c.w-10);}
 void ctl(int i){const Ctl&c=K[i];const int CM=ALIGN_CENTER|ALIGN_MIDDLE;
#ifdef PROD_RACK
  const bool gold=c.tab==0&&MLIGHT[std::min(5,(int)((c.x-18)/194))];
#else
  const int am=(int)(v[pAmp]+.5f);const bool gold=(c.tab==1&&LIGHT[am])||(c.tab==0&&c.p==pComp);
#endif
  const bool ho=hover==i||drag==i;const uint32_t lc=gold?DARK:CREAM;const PInfo*q=c.p>=0?&PI[c.p]:0;float t=q?(v[c.p]-q->mn)/(q->mx-q->mn):0,a=(-.75f+1.5f*t)*M_PI-M_PI/2;const bool bip=q&&q->mn<0&&!q->opt;
  switch(c.t){
  case KA:{ticks(c,gold?DARK:GOLD,11);arco(i,42.5f*c.s,t,bip);spr(G_KNOBA,c.x,c.y,c.s);float r0=20*c.s,r1=31*c.s;for(int k=0;k<2;k++){beginPath();moveTo(c.x+cosf(a)*r0*.35f,c.y+sinf(a)*r0*.35f);lineTo(c.x+cosf(a)*r1,c.y+sinf(a)*r1);strokeColor(k?hex(ho?0xFFB45A:0xFFF6E2):hex(0,.55f));strokeWidth((k?2.8f:4.8f)*c.s);lineCap(NanoVG::ROUND);stroke();}
   txt(ft,c.x,c.y+(c.tab<0?46:59*c.s+4),c.tab<0?12.5f:13.8f,c.lab,hex(lc,ho?1:.94f),CM,.5f,c.tab==2?88:c.tab==1?100:84);break;}
  case KB:{arco(i,32.5f*c.s,t,bip);spr(G_KNOBB,c.x,c.y,c.s);beginPath();moveTo(c.x+cosf(a)*5*c.s,c.y+sinf(a)*5*c.s);lineTo(c.x+cosf(a)*21*c.s,c.y+sinf(a)*21*c.s);strokeColor(hex(0x1A120A));strokeWidth(3*c.s);lineCap(NanoVG::ROUND);stroke();txt(ft,c.x,c.y+(c.s>1.6f?39:37)*c.s+6,c.s>1.6f?15:13.3f,c.lab,hex(lc,ho?1:.95f),CM,.2f,c.s>1.6f?140:
#ifdef PROD_RACK
   86
#else
   74
#endif
   );break;}
  case SEL:{int n=q->nopt;if(c.lab)ticks(c,gold?DARK:GOLD,n);int f=(int)lroundf(t*12);spr(G_SEL0+f,c.x,c.y,c.s);if(c.lab){txt(ft,c.x,c.y+59*c.s+4,13,c.lab,hex(lc,.95f),CM,.5f,98);if(c.tab!=1)txt(ft,c.x,c.y-57*c.s,13.5f,q->opt[(int)(v[c.p]+.5f)],gold?hex(0x8A1E08):hex(ORANGE),CM,0,102);}
   else{std::string s=opz(c.p);txt(ft,c.x,c.y+46*c.s+6,13,s.c_str(),hex(gold?0x7A2206:ORANGE),CM,0,86);}break;}
#ifndef PROD_RACK
  case TOG:{bool on=v[c.p]>.5f;spr(on?G_TOG1:G_TOG0,c.x,c.y+2,c.s);txt(ft,c.x,c.y+59*c.s+4,13,c.lab,hex(lc,.95f),CM,.2f,92);led(c.x,c.y-52*c.s,on,0xFF5A1E,4.5f);break;}
#endif
  case PWR:{bool on=v[c.p]>.5f;float w=c.w*240/204,h=c.h*120/84;img(on?G_BTN1:G_BTN,c.x-w/2,c.y-h/2,w,h);txt(fb,c.x,c.y+1,13,on?"ON":"OFF",hex(on?0x2A0E00:CREAM,on?1:.7f));break;}
  case MUTB:pill(c,v[c.p]>.5f,ho,c.lab);break;
  case CALB:pill(c,cal>0,ho,cal?"...":c.lab);break;
  case LANGB:{bool on=lingua::cur==c.v;beginPath();rect(c.x-c.w/2,c.y-c.h/2,c.w,c.h);fillColor(on?hex(ORANGE):hex(0x241F1B));fill();if(!on&&ho){strokeColor(hex(GOLD,.7f));strokeWidth(1);stroke();}txt(fb,c.x,c.y+.5f,11.5f,c.lab,hex(on?0x2A0E00:CREAM,on?1:ho?1:.7f));break;}
#ifndef PROD_RACK
  case SRCB:pill(c,v[pSrc]>.5f,ho,v[pSrc]>.5f?L("IN: PEDALIERA","IN: PEDALIERĂ"):L("IN: CHITARRA","IN: CHITARĂ"));break;
  case IRB:{bool on=(int)(v[pCab]+.5f)==5&&!irName.empty();pill(c,false,ho,irName.empty()?c.lab:irName.c_str(),12);if(on)led(c.x+c.w/2-8,c.y-c.h/2+8,true,0xFF7A20,3);break;}
  case AMPP:case CABP:freccia(c.x,c.y,-16,ho);break;case AMPN_:case CABN_:freccia(c.x,c.y,16,ho);break;
  case FOOT:{bool dn=downFoot&&lastK==i;spr(dn?G_FOOT1:G_FOOT,c.x,c.y,1.15f);led(c.x,SY+404,v[c.p]>.5f,0xFF3B14,6.5f);break;}
  case TILE:{bool on=tab==c.v&&!list;float x=c.x-c.w/2,y=c.y-c.h/2;int g=c.v==0?G_PEDALI:c.v==1?G_AMPLI0+(int)(v[pAmp]+.5f):G_CASSA0+scenaCassa((int)(v[pCab]+.5f));beginPath();roundedRect(x,y,c.w,c.h,7);
   if(c.v<3){fillPaint(imagePattern(x,y-5,c.w,c.w/2,0,I(g),on||ho?1:.72f));fill();}
   else{fillPaint(radialGradient(c.x,c.y,10,110,hex(0xFFA23A,on||ho?1:.72f),hex(0xF0700E,on||ho?1:.72f)));fill();float m=v[oNote];int mi=(int)lroundf(m);txt(fd,c.x,c.y-14,38,m>1?nota(mi):"-",hex(INK));for(int k=0;k<15;k++){beginPath();rect(x+24+k*9,y+50,6,6);fillColor(hex(INK,m>1&&k==(int)lroundf((m-mi+.5f)*14)?.95f:.15f));fill();}}
   beginPath();roundedRect(x,y+c.h-22,c.w,22,7);fillPaint(linearGradient(0,y+c.h-26,0,y+c.h,hex(0,c.v<3?.25f:.0f),hex(0,c.v<3?.85f:.0f)));fill();txt(fb,c.x,y+c.h-10,11.5f,c.lab,hex(c.v==3?INK:on?ORANGE:CREAM),CM,1.2f);
   beginPath();roundedRect(x+.5f,y+.5f,c.w-1,c.h-1,7);strokeColor(hex(on?ORANGE:ho?GOLD:0x000000,on?1:.7f));strokeWidth(on?2.4f:1.2f);stroke();if(c.v<3){float ax=x+c.w+6;beginPath();moveTo(ax-2,c.y-4);lineTo(ax+2,c.y);lineTo(ax-2,c.y+4);strokeColor(hex(GOLD,.5f));strokeWidth(1.4f);stroke();}break;}
  case MICZ:{const int b=c.v;const float vs=verso(b);const bool on=b?v[pBOn]>.5f:true;float x,y,s;punta(b,x,y,s);const int ty=(int)(v[b?pBT:pMicT]+.5f);static const int G4[]={G_MIC,G_MIC1,G_MIC2,G_MIC3};const float d=v[b?pBDist:pDist],al=on?1:ho?.6f:.30f;
   // ombra sul cono: piu' lontano, piu' larga e tenue
   beginPath();ellipse(x+vs*8,y+12+d*26,30*s,18*s);fillPaint(radialGradient(x+vs*8,y+12+d*26,2,30*s,hex(0,.55f*al*(1-.5f*d)),hex(0,0)));fill();
   save();translate(x,y);if(vs<0)scale(-1,1);const float w=300*s,h=230*s;beginPath();rect(0-88*s,0-73*s,w,h);fillPaint(imagePattern(-88*s,-73*s,w,h,0,I(G4[ty]),al));fill();restore();
   const float bx=x+vs*128*s,by=y+100*s;beginPath();circle(bx,by,12);fillColor(hex(on?ORANGE:0x3A322B,on?1:.9f));fill();txt(fb,bx,by+1,13,c.lab,hex(on?0x2A0E00:CREAM));if(ho){beginPath();circle(x,y,10);strokeColor(hex(ORANGE,.9f));strokeWidth(1.6f);stroke();}break;}
#endif
  case PREV:freccia(c.x,c.y,-11,ho);break;case NEXT:freccia(c.x,c.y,11,ho);break;
  }}
 void bar(float x,float y,float w,float h,int n,float f,bool ctr=false){float d=w/n;for(int i=0;i<n;i++){bool on=ctr?abs(i-(int)lroundf(f*(n-1)))<1:f*n>i+.25f;beginPath();rect(x+i*d,y,d-2,h);fillColor(hex(INK,on?.92f:.13f));fill();}}
 void grid(float x,float y,float w,float h){beginPath();for(float a=x;a<x+w;a+=3)rect(a,y,.7f,h);for(float b=y;b<y+h;b+=3)rect(x,b,w,.7f);fillColor(hex(0xFFC070,.17f));fill();}
 void panelLcd(float x,float y,float w,float h){beginPath();roundedRect(x-3,y-3,w+6,h+6,9);fillColor(hex(0x0A0807));fill();beginPath();roundedRect(x,y,w,h,6);fillPaint(radialGradient(x+w*.5f,y+h*.42f,h*.2f,w*.62f,hex(0xFFA23A),hex(0xF0700E)));fill();}
 void glass(float x,float y,float w,float h){grid(x,y,w,h);beginPath();roundedRect(x,y,w,h,6);fillPaint(boxGradient(x+2,y+4,w-4,h-4,8,12,hex(0x3A1200,0),hex(0x3A1200,.55f)));fill();beginPath();moveTo(x,y);lineTo(x+w*.42f,y);lineTo(x+w*.36f,y+h);lineTo(x,y+h);closePath();fillPaint(linearGradient(x,y,x+w*.3f,y+h,hex(0xFFFFFF,.12f),hex(0xFFFFFF,.02f)));fill();}
 void lcd(){const float x=340,y=6,w=520,h=52;panelLcd(x,y,w,h);char b[96];const C ink=hex(INK);const int LM=ALIGN_LEFT|ALIGN_MIDDLE,RM=ALIGN_RIGHT|ALIGN_MIDDLE;
  if(cal>0){txt(fd,x+w/2,y+20,27,
#if defined(PROD_VOCE)
   L("Canta forte, come nel ritornello","Cântă tare, ca la refren")
#elif defined(PROD_RACK)
   L("Suona forte per qualche secondo","Cântă tare câteva secunde")
#else
   L("Suona forte, accordi pieni","Cântă tare, acorduri pline")
#endif
  ,ink);bar(x+14,y+38,w-28,7,60,1-cal/360.f);glass(x,y,w,h);return;}
  if(touch>=0&&touch<kNumIn){const PInfo&q=PI[touch];txt(fl,x+14,y+19,24,nomeP(touch).c_str(),ink,LM,0,w*.48f);std::string s=val(touch);crudo=true;txt(fd,x+w-14,y+19,32,s.c_str(),ink,RM,0,w*.48f);crudo=false;if(!q.opt)bar(x+14,y+39,w-26,7,64,(v[touch]-q.mn)/(q.mx-q.mn));else bar(x+14,y+39,w-26,7,q.nopt,q.nopt>1?(v[touch]-q.mn)/(q.mx-q.mn):0,true);glass(x,y,w,h);return;}
  snprintf(b,96,"%02d/%02d",preset+1,NPR);txt(fl,x+12,y+17,20,b,ink,LM);txt(fl,x+12,y+38,17,catN[PR[preset].cat],ink,LM,0,104);if(edited())txt(fl,x+w-12,y+17,17,L("  *MODIFICATO","  *MODIFICAT"),ink,RM,0,104);
#if defined(PROD_VOCE)
  {std::string q=std::string(nota((int)(v[pKey]+.5f)))+" "+opz(pScale);txt(fl,x+w-12,y+38,17,q.c_str(),ink,RM,0,104);}
#elif defined(PROD_JAM)
  {std::string q=opz(pStyle);txt(fl,x+w-12,y+38,17,q.c_str(),ink,RM,0,104);}
#elif defined(PROD_TASTI)
  {std::string q=opz(pWave);txt(fl,x+w-12,y+38,17,q.c_str(),ink,RM,0,104);}
#elif !defined(PROD_RACK)
  {std::string q=opz(pAmp);crudo=true;txt(fl,x+w-12,y+38,17,q.c_str(),ink,RM,0,104);crudo=false;}
#endif
  txt(fd,x+w/2,y+18,31,PR[preset].name,ink,ALIGN_CENTER|ALIGN_MIDDLE,0,290);txt(fl,x+w/2,y+39,18,PR[preset].hint,ink,ALIGN_CENTER|ALIGN_MIDDLE,0,286);glass(x,y,w,h);}
 // strumento a lancetta: livello d'uscita
 void vumetro(float cx,float cy){const float w=118,h=74,x=cx-w/2,y=cy-h/2;beginPath();roundedRect(x-4,y-4,w+8,h+8,8);fillColor(hex(0x0A0807));fill();beginPath();roundedRect(x,y,w,h,5);fillPaint(radialGradient(cx,y+h*.9f,10,80,hex(0xFFE2A8),hex(0xE2B878)));fill();
  const float px=cx,py=y+h+18,R=66;auto an=[&](float t){return (-.5f+(t-.5f)*.56f)*(float)M_PI;};beginPath();arc(px,py,R,an(0),an(.84f),NanoVG::CW);strokeColor(hex(INK,.85f));strokeWidth(1.4f);stroke();beginPath();arc(px,py,R,an(.84f),an(1),NanoVG::CW);strokeColor(hex(0xB3200E));strokeWidth(3);stroke();
  for(int i=0;i<=8;i++){float t=i/8.f,a=an(t);beginPath();moveTo(px+cosf(a)*R,py+sinf(a)*R);lineTo(px+cosf(a)*(R+(i%2?4:7)),py+sinf(a)*(R+(i%2?4:7)));strokeColor(hex(t>.84f?0xB3200E:INK));strokeWidth(1.2f);stroke();}
  float a=an(vu);scissor(x,y,w,h);for(int k=0;k<2;k++){beginPath();moveTo(px+(k?0:2),py+(k?0:3));lineTo(px+cosf(a)*(R+5)+(k?0:2),py+sinf(a)*(R+5)+(k?0:3));strokeColor(k?hex(0x1A0A04):hex(0,.18f));strokeWidth(1.7f);stroke();}beginPath();circle(px,y+h+2,11);fillColor(hex(0x17110C));fill();resetScissor();
  txt(ft,x+16,y+h-9,10,"dB",hex(INK,.7f));led(x+w-13,y+h-11,over>0,0xFF2A10,4);beginPath();roundedRect(x,y,w,h,5);fillPaint(linearGradient(x,y,x+w*.6f,y+h,hex(0xFFFFFF,.20f),hex(0xFFFFFF,0)));fill();}
 void tuner(){const float X=24,Y=SY+14,W=1152,H=572;panelLcd(X,Y,W,H);const C ink=hex(INK);float m=v[oNote];int mi=(int)lroundf(m);float c=(m-mi)*100;char b[64];txt(fl,60,Y+32,28,L("ACCORDATORE","ACORDOR"),ink,ALIGN_LEFT|ALIGN_MIDDLE);txt(fl,1140,Y+32,28,L("USCITA MUTA","SUNET OPRIT"),ink,ALIGN_RIGHT|ALIGN_MIDDLE);
  bool on=m>1,ok=on&&fabsf(c)<4;txt(fd,600,Y+215,on?270:120,on?nota(mi):"---",ink);if(on){snprintf(b,64,"%d",mi/12-1);txt(fd,800,Y+290,70,b,ink);}
  for(int i=0;i<51;i++){float x=120+i*19.2f,hh=i==25?74:i%5==0?48:30;int q=on?(int)lroundf((c/50+1)*25):-9;beginPath();rect(x-6,Y+410-hh/2,12,hh);fillColor(hex(INK,q==i?.95f:i==25?.45f:.15f));fill();}
  snprintf(b,64,"%+.0f CENT",c);txt(fd,600,Y+500,48,!on?L("SUONA UNA CORDA","CIUPEȘTE O COARDĂ"):ok?L("INTONATO","ACORDAT"):b,ink);static const int M6[]={40,45,50,55,59,64};for(int i=0;i<6;i++){float x=375+i*90;bool h=on&&mi==M6[i];beginPath();roundedRect(x-34,Y+62,68,34,4);fillColor(hex(INK,h?.92f:.12f));fill();txt(fd,x,Y+79,27,nota(M6[i]),hex(h?ORANGE:INK));}glass(X,Y,W,H);}
 void cornice(){ // barra alta e base
  beginPath();rect(0,0,1200,SY);fillPaint(linearGradient(0,0,0,SY,hex(0x211C18),hex(0x14110E)));fill();beginPath();rect(0,SY-1,1200,1);fillColor(hex(GOLD,.35f));fill();
  beginPath();rect(0,DY,1200,LH-DY);fillPaint(linearGradient(0,DY,0,LH,hex(0x1E1916),hex(0x0F0C0A)));fill();beginPath();rect(0,DY,1200,1);fillColor(hex(GOLD,.35f));fill();
  const float lh=46,lw=lh*260/96;img(G_LOGO,16,9,lw,lh);
#if defined(PROD_RACK)
#if defined(PROD_VOCE)
  const char*TT="VOCE";
#elif defined(PROD_JAM)
  const char*TT="JAM";
#elif defined(PROD_TASTI)
  const char*TT=L("TASTI","CLAPE");
#else
  const char*TT=L("BATTERIA","TOBE");
#endif
  beginPath();rect(134,18,1,28);fillColor(hex(GOLD,.5f));fill();txt(ft,148,33,15,TT,hex(GOLD),ALIGN_LEFT|ALIGN_MIDDLE,4);
#endif
 }
#ifdef PROD_RACK
 void base(){ // schermo in basso, diverso per ogni prodotto
  const C ink=hex(INK);char b[64];(void)b;(void)ink;const float x=206,y=DY+12,w=748,h=72;
#ifdef PROD_TASTI
  const float kw=w/KNB;const float y0=DY+10,hh=76;beginPath();roundedRect(x-4,y0-4,w+8,hh+8,5);fillColor(hex(0x060505));fill();for(int i=0;i<KNB;i++){bool d=keyDn==bianco(i);beginPath();roundedRect(x+i*kw+.7f,y0,kw-1.4f,hh-(d?1:3),2.5f);fillPaint(linearGradient(0,y0,0,y0+hh,hex(d?0xFFB45A:0xCFC4AE),hex(d?0xFF9428:0xF3E9D5)));fill();if(i%7==0){snprintf(b,64,"%s%d",nota(0),bianco(i)/12-1);txt(ft,x+(i+.5f)*kw,y0+hh-12,9.5f,b,hex(INK,.7f));}}
  for(int i=0;i<KNB-1;i++){int s=i%7;if(s==2||s==6)continue;bool d=keyDn==bianco(i)+1;beginPath();roundedRect(x+(i+1)*kw-kw*.31f,y0,kw*.62f,hh*(d?.62f:.60f),2);fillPaint(linearGradient(0,y0,0,y0+hh*.6f,hex(d?0xC26410:0x2A2522),hex(d?0xFF9428:0x0B0908)));fill();}
  return;
#else
  panelLcd(x,y,w,h);
#if defined(PROD_JAM)
  {static const char*QL[]={"","m","","dim"};int c=(int)(v[oChord]+.5f),k=(int)(v[oKeyD]+.5f);std::string a=std::string(NEN[(c/4)%12])+QL[c%4];txt(fl,x+20,y+20,19,up(tr(L("Accordo","Acord"))).c_str(),ink,ALIGN_LEFT|ALIGN_MIDDLE);txt(fd,x+20,y+48,44,a.c_str(),ink,ALIGN_LEFT|ALIGN_MIDDLE);
   std::string q=v[pListen]>.5f?(v[oKeyD]<-.5f?std::string(tr(L("ASCOLTO...","ASCULT..."))):std::string(nota(k%12))+" "+up(tr(oScale[k/12]))):std::string(nota((int)(v[pKey]+.5f)))+" "+opz(pScale);txt(fl,x+170,y+20,19,L("TONALITÀ","TONALITATE"),ink,ALIGN_LEFT|ALIGN_MIDDLE);txt(fd,x+170,y+48,34,q.c_str(),ink,ALIGN_LEFT|ALIGN_MIDDLE);
   int bt=((int)v[oBeat])%4;for(int i=0;i<4;i++){beginPath();roundedRect(x+420+i*78,y+16,66,40,4);fillColor(hex(INK,i==bt?.92f:.13f));fill();snprintf(b,64,"%d",i+1);txt(fd,x+453+i*78,y+36,30,b,hex(i==bt?ORANGE:INK,i==bt?1:.5f));}}
#else
#ifdef PROD_VOCE
  {float m=v[oNote];int mi=(int)lroundf(m);txt(fl,x+20,y+18,19,L("NOTA","NOTĂ"),ink,ALIGN_LEFT|ALIGN_MIDDLE);if(m>1)snprintf(b,64,"%s%d",nota(mi),mi/12-1);txt(fd,x+20,y+47,42,m>1?b:"---",ink,ALIGN_LEFT|ALIGN_MIDDLE);bar(x+130,y+38,230,18,23,m>1?.5f+(m-mi):-9,true);txt(fl,x+130,y+18,19,L("INTONAZIONE","TON"),ink,ALIGN_LEFT|ALIGN_MIDDLE);}
  const float X0=390;
#else
  const float X0=20;
#endif
  {float g=v[oGr]*24;const int n=(int)((w-X0-20)/14);snprintf(b,64,g<.05f?"0.0 dB":"-%.1f dB",g);txt(fl,x+X0,y+18,19,L("COMPRESSORE","COMPRESOR"),ink,ALIGN_LEFT|ALIGN_MIDDLE);txt(fl,x+w-20,y+18,21,b,ink,ALIGN_RIGHT|ALIGN_MIDDLE);bar(x+X0,y+38,w-X0-20,18,n,std::min(1.f,g/18));}
#endif
  glass(x,y,w,h);
#endif
 }
 void scena(){img(G_RACK,0,SY,1200,600);
#if defined(PROD_VOCE)
   static const char*PN[]={L("INTONAZIONE","TON"),L("PULIZIA","CURĂȚARE"),L("TONO","EGALIZARE"),L("COMPRESSORE","COMPRESOR"),L("DOPPIA","DUBLARE"),L("SPAZIO","SPAȚIU")};
#elif defined(PROD_JAM)
   static const char*PN[]={L("ARMONIA","ARMONIE"),"GROOVE",L("BATTERIA","TOBE"),L("BASSO","BAS"),L("TASTIERE","CLAPE"),L("TU E LA SALA","TU ȘI SALA")},*PL[]={L("ASCOLTA LA CHITARRA","ASCULTĂ CHITARA"),L("SUONA ANCHE DA FERMO","CÂNTĂ ȘI PE STOP"),"","","",L("RIVERBERO","REVERB")};
   for(int i=0;i<6;i++)txt(ft,115+i*194,SY+464,12.5f,PL[i],hex(MLIGHT[i]?DARK:CREAM,.9f),ALIGN_CENTER|ALIGN_MIDDLE,.2f,166);
#elif defined(PROD_TASTI)
   static const char*PN[]={L("SUONO","SUNET"),L("FILTRO","FILTRU"),L("INVILUPPO","ANVELOPĂ"),L("MOVIMENTO","MIȘCARE"),L("CARATTERE","CARACTER"),L("SPAZIO","SPAȚIU")};
#else
   static const char*PN[]={L("PULIZIA","CURĂȚARE"),L("IMPATTO","IMPACT"),L("TONO","EGALIZARE"),L("COMPRESSORE","COMPRESOR"),L("CARATTERE","CARACTER"),L("SPAZIO","SPAȚIU")};
#endif
   for(int i=0;i<6;i++)txt(fb,115+i*194,SY+131,16,PN[i],hex(MLIGHT[i]?DARK:CREAM,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.6f,164);
#ifdef PROD_VOCE
   led(115,SY+464,v[oNote]>1&&v[pTunOn]>.5f,0xFF7A20,4);
#endif
 }
#else
 void base(){}
 void scena(){const int am=(int)(v[pAmp]+.5f),cb=scenaCassa((int)(v[pCab]+.5f));for(int i=0;i<NAMP;i++)if(i!=am)libera(G_AMPLI0+i);for(int i=0;i<6;i++)if(i!=cb)libera(G_CASSA0+i);const int CM=ALIGN_CENTER|ALIGN_MIDDLE;
  img(tab==0?G_PEDALI:tab==2?G_CASSA0+cb:G_AMPLI0+am,0,SY,1200,600);
  if(tab==0){static const char*PN[]={L("VELLUTO","CATIFEA"),L("SPINTA","BOOST"),L("GRAFFIO","ZGÂRIETURA"),L("GIOSTRA","CARUSEL"),L("ECO A NASTRO","ECOU"),L("CATTEDRALE","CATEDRALA")};static const char*PD[]={L("compressore ottico","compresor optic"),L("boost trasparente","boost transparent"),"overdrive",L("modulazione","modulație"),"delay",L("riverbero","reverb")};for(int i=0;i<6;i++){float x=115+i*194;uint32_t c=i==0?0x2A2014:CREAM;txt(fb,x,SY+358,17,PN[i],hex(c),CM,.3f,150);txt(ft,x,SY+379,13.5f,PD[i],hex(c,.85f),CM,0,150);}}
  if(tab==1){ // la valvola si accende quando suoni; nome dell'ampli sulla tela della cassa
   beginPath();rect(120,SY+108,960,170);fillPaint(radialGradient(600,SY+290,20,520,hex(0xFF7A1E,.26f*glow),hex(0xFF7A1E,0)));fill();
   beginPath();rect(250,SY+496,700,100);fillPaint(radialGradient(600,SY+545,20,300,hex(0,.72f),hex(0,0)));fill();crudo=true;txt(fs_,600,SY+535,40,oAmp[am],hex(0xF6EAD2));crudo=false;txt(ft,600,SY+569,15,oAmpD[am+0],hex(GOLD),CM,.4f);}
  if(tab==2){beginPath();rect(0,SY+434,1200,18);fillColor(hex(0,.45f));fill();txt(ft,600,SY+443,13,L("Trascina i microfoni: di lato la posizione, su e giù la distanza","Trage microfoanele: lateral poziția, sus-jos distanța"),hex(CREAM,.9f));
  }}

 void guida(){const bool ac=v[pCab]>5.5f;const Cono&c=cono();
   for(int b=0;b<2;b++){if(drag<0||K[drag].t!=MICZ||K[drag].v!=b)continue;const float x0=b?c.bx:c.ax,l=b?c.bl:c.al,y=SY+(b?c.by:c.ay)+v[b?pBDist:pDist]*DISTY;beginPath();moveTo(x0,y);lineTo(x0+l,y);strokeColor(hex(ORANGE,.8f));strokeWidth(1.4f);stroke();for(int k=0;k<2;k++){beginPath();circle(x0+l*k,y,3.5f);fillColor(hex(ORANGE));fill();txt(ft,x0+l*k,y-14,12.5f,ac?(k?L("BUCA","GURĂ"):b?L("PONTE","PUNTE"):L("MANICO","GRIF")):(k?L("BORDO","MARGINE"):L("CENTRO","CENTRU")),hex(ORANGE));}std::string cm=val(b?pBDist:pDist);float mx,my,mq;punta(b,mx,my,mq);const float tx=mx+verso(b)*128*mq,ty=my+100*mq+26;beginPath();roundedRect(tx-30,ty-11,60,22,4);fillColor(hex(0,.72f));fill();txt(ft,tx,ty+.5f,14,cm.c_str(),hex(ORANGE));}
 }
#endif
 void onNanoDisplay()override{scale(sc(),sc());if(tab==3)tunerBg();else scena();cornice();base();
  for(size_t i=0;i<K.size();i++)if(K[i].tab<0||K[i].tab==tab){if(K[i].t==LCDZ||K[i].t==KEYZ)continue;if(list&&K[i].tab>=0)continue;ctl(i);}
#ifndef PROD_RACK
  if(tab==2&&!list)guida();
#endif
  vumetro(1036,DY+48);if(tab==3)tuner();lcd();
  if(list){beginPath();rect(0,SY,1200,600);fillColor(hex(0x0A0706,.90f));fill();panelLcd(24,SY+14,1152,572);for(int c=0;c<NCAT;c++)txt(fd,46+c*CW(),SY+42,NCAT>4?27:31,catN[c],hex(INK),ALIGN_LEFT|ALIGN_MIDDLE,0,CW()-20);
   for(int i=0;i<NPR;i++){float x,y;cell(i,x,y);bool on=i==preset,ho=i==hovP;if(on||ho){beginPath();roundedRect(x,y,CW()-6,44,3);fillColor(hex(INK,on?.93f:.14f));fill();}const C c=hex(on?ORANGE:INK);txt(fd,x+8,NCAT>4?y+22:y+14,NCAT>4?23:25,PR[i].name,c,ALIGN_LEFT|ALIGN_MIDDLE,0,CW()-22);if(NCAT<=4)txt(fl,x+8,y+33,16,PR[i].hint,c,ALIGN_LEFT|ALIGN_MIDDLE,0,CW()-26);}
   if(NCAT>4){int i=hovP>=0?hovP:preset;beginPath();rect(44,SY+544,1112,1.5f);fillColor(hex(INK,.5f));fill();txt(fd,46,SY+565,24,PR[i].name,hex(INK),ALIGN_LEFT|ALIGN_MIDDLE);txt(fl,1154,SY+565,21,PR[i].hint,hex(INK),ALIGN_RIGHT|ALIGN_MIDDLE);}glass(24,SY+14,1152,572);}
 }
 void tunerBg(){beginPath();rect(0,SY,1200,600);fillColor(hex(0x0E0B09));fill();}
};
UI*createUI(){return new AmpUI();}
END_NAMESPACE_DISTRHO
