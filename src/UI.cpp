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
#include <cmath>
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
typedef DGL_NAMESPACE::Color C;
static C hex(uint32_t h,float a=1){return C(int(h>>16&255),int(h>>8&255),int(h&255),a);}
static const float LW=1200,LH=760,SY=170; // coordinate logiche
static const uint32_t INK=0x241003,ORANGE=0xFF9428,CREAM=0xEFE3C8,GOLD=0xD9AE6B,DARK=0x120D08;
enum{KA,KB,SEL,TOG,FOOT,BTN,RNDB,TABB,PREV,NEXT,LCDZ,MICZ,IRB,CALB,SRCB,PWR,MUTB};
struct Ctl{int t,p;float x,y,w,h;int tab,v;const char*lab;float s;};
static const char*NN[]={"DO","DO#","RE","RE#","MI","FA","FA#","SOL","SOL#","LA","LA#","SI"};
static const bool LIGHT[]={0,1,1,1,1,0,1,1,0,0};
#ifdef PROD_RACK
static const bool MLIGHT[]={0,1,0,0,0,1};
#endif
static std::string up(const char*s){std::string o;for(const unsigned char*p=(const unsigned char*)s;*p;p++){if(*p>='a'&&*p<='z')o+=char(*p-32);else if(*p==0xC3&&p[1]>=0xA0&&p[1]!=0xB7){o+=char(0xC3);o+=char(p[1]-32);p++;}else if((*p==0xC4&&p[1]==0x83)){o+=char(0xC4);o+=char(0x82);p++;}else if(*p==0xC8&&(p[1]==0x9B||p[1]==0x99)){o+=char(0xC8);o+=char(p[1]-1);p++;}else o+=char(*p);}return o;}
class AmpUI:public UI{
 float v[kNumAll];std::vector<Ctl>K;NanoImage im[GFX_N];int tab=1,drag=-1,hover=-1,preset=0,touch=-1,hot=0;double dy=0;float dv=0,glow=0,lev=0;bool list=false,downFoot=false,moved=false;FontId fb,ft,fl,fd;uint lastClick=0;int lastK=-1;float blink=0;std::string irName;int cal=0;float calPk=0;int over=0;
 void add(int t,int p,float x,float y,int tb,const char*l=0,float s=1,int val=0,float w=0,float h=0){K.push_back({t,p,x,y,w,h,tb,val,l,s});}
public:
 AmpUI():UI(DISTRHO_UI_DEFAULT_WIDTH,DISTRHO_UI_DEFAULT_HEIGHT){
  fb=createFontFromMemory("b",fontBold,sizeof fontBold,false);ft=createFontFromMemory("t",fontText,sizeof fontText,false);fl=createFontFromMemory("l",fontLcd,sizeof fontLcd,false);fd=createFontFromMemory("d",fontBig,sizeof fontBig,false);
  for(int i=0;i<GFX_N;i++)im[i]=createImageFromMemory(tb_gfx+GFX[i].off,GFX[i].size,IMAGE_GENERATE_MIPMAPS);
  setGeometryConstraints(600,380,true);const double sf=getScaleFactor();if(sf>1.05)setSize(uint(DISTRHO_UI_DEFAULT_WIDTH*sf),uint(DISTRHO_UI_DEFAULT_HEIGHT*sf));
  for(int i=0;i<kNumAll;i++)v[i]=PI[i].def;
  // barra alta
  add(KA,pInput,62,104,-1,SYNTH?"VOLUME":"INGRESSO",.68f);add(KA,pWarm,142,104,-1,"CALORE",.68f);add(KA,pOut,222,104,-1,"USCITA",.68f);add(LCDZ,-1,570,85,-1,0,1,0,560,130);add(PREV,-1,908,42,-1,"◀",1,0,52,40);add(NEXT,-1,908,92,-1,"▶",1,0,52,40);
#ifdef PROD_RACK
  tab=0;auto cx=[](int i){return 115.f+i*194;};const float y1=SY+182,y2=SY+298;const float A=44;
  auto K4=[&](int m,int p,int k,const char*l,float q=.98f){add(KB,p,cx(m)+(k&1?A:-A),k>1?y2:y1,0,l,q);};
#if defined(PROD_VOCE)
  #include "rack_voce.inc"
#elif defined(PROD_JAM)
  #include "rack_jam.inc"
#elif defined(PROD_TASTI)
  #include "rack_tasti.inc"
#else
  #include "rack_tobe.inc"
#endif
  for(int i=0;i<6;i++)if(F[i]>=0)add(PWR,F[i],cx(i),SY+462,0,0,1,0,96,44);
  add(MUTB,pTuner,1008,42,-1,"MUTO",1,0,108,42);if(!SYNTH)add(CALB,-1,1122,42,-1,"CALIBRA",1,0,108,42);
#else
  static const char*T[]={"PEDALI","AMPLI","CASSA","ACCORDA"};for(int i=0;i<4;i++)add(TABB,-1,1008+(i%2)*114,42+(i/2)*50,-1,T[i],1,i,108,42);
  auto cx=[](int i){return 115.f+i*194;};const float y1=SY+158,y2=SY+240;
  add(KB,pComp,cx(0),SY+196,0,"COMPRESSIONE",1.3f);add(KB,pBoost,cx(1),SY+196,0,"SPINTA",1.3f);
  add(KB,pDrive,cx(2)-38,y1,0,"DRIVE",.88f);add(KB,pTone,cx(2)+38,y1,0,"TONO",.88f);add(KB,pLevel,cx(2)-38,y2,0,"LIVELLO",.88f);add(SEL,pDrvType,cx(2)+38,y2,0,0,.62f);
  add(KB,pRate,cx(3)-38,y1,0,"VELOCITÀ",.88f);add(KB,pDepth,cx(3)+38,y1,0,"INTENSITÀ",.88f);add(SEL,pMod,cx(3),y2,0,0,.68f);
  add(KB,pDelay,cx(4)-38,y1,0,"MIX",.88f);add(KB,pTime,cx(4)+38,y1,0,"TEMPO",.88f);add(KB,pFeedback,cx(4),y2,0,"RIPETIZIONI",.88f);
  add(KB,pReverb,cx(5)-38,y1,0,"MIX",.88f);add(KB,pSize,cx(5)+38,y1,0,"AMBIENTE",.88f);add(KB,pShim,cx(5)-38,y2,0,"SHIMMER",.88f);add(SEL,pRevType,cx(5)+38,y2,0,0,.62f);
  static const int F[]={pCompOn,pBoostOn,pDrvOn,pModOn,pDlyOn,pRevOn};for(int i=0;i<6;i++)add(FOOT,F[i],cx(i),SY+434,0,0,1);
  const float ay=SY+434;add(SEL,pAmp,142,ay,1,"AMPLI");add(KA,pGain,258,ay,1,"GAIN");add(TOG,pBright,344,ay,1,"BRILLANTE");add(KA,pBass,434,ay,1,"BASSI");add(KA,pMid,544,ay,1,"MEDI");add(KA,pTreble,654,ay,1,"ALTI");add(KA,pPres,764,ay,1,"PRESENZA");add(KA,pGate,874,ay,1,"GATE");add(TOG,pDouble,962,ay,1,"DOPPIA");add(SEL,pCab,1060,ay,1,"CASSA");
  const float cy=SY+464;add(MICZ,pMic,330+60,SY+211,2,0,1,0,300,250);add(SEL,pCab,170,cy,2,"CASSA",.95f);add(KA,pMic,310,cy,2,"MICROFONO",.95f);add(KA,pRoom,440,cy,2,"STANZA",.95f);add(KA,pLoCut,570,cy,2,"TAGLIO BASSI",.95f);add(KA,pHiCut,700,cy,2,"TAGLIO ALTI",.95f);add(KA,pWarm,830,cy,2,"CALORE",.95f);add(KA,pPres,960,cy,2,"PRESENZA",.95f);add(TOG,pCabOn,1064,cy-2,2,"ATTIVA");
  add(IRB,-1,1040,SY+338,2,"CARICA LA TUA IR",1,0,176,40);
  add(SRCB,pSrc,1008,134,-1,0,1,0,108,24);add(CALB,-1,1122,134,-1,"CALIBRA",1,0,108,24);
#endif
 }
protected:
 float sc()const{return getWidth()/LW;}
 void match(){for(int i=0;i<NPR;i++){float q[kNumIn];presetValues(i,q);bool ok=true;for(int k=0;k<kNumIn&&ok;k++)if(!isRig(k)&&fabsf(q[k]-v[k])>.002f*(PI[k].mx-PI[k].mn))ok=false;if(ok){preset=i;return;}}}
 bool edited(){float q[kNumIn];presetValues(preset,q);for(int k=0;k<kNumIn;k++)if(!isRig(k)&&fabsf(q[k]-v[k])>.002f*(PI[k].mx-PI[k].mn))return true;return false;}
 void parameterChanged(uint32_t i,float x)override{if(i>=kNumAll||v[i]==x)return;v[i]=x;if(i<kNumIn&&drag<0)match();repaint();}
#ifndef PROD_RACK
 void stateChanged(const char*k,const char*x)override{if(strcmp(k,"ir"))return;std::string p=x?x:"";size_t q=p.find_last_of("/\\");irName=q==std::string::npos?p:p.substr(q+1);if(irName.size()>26)irName=irName.substr(0,23)+"...";
#ifndef PROD_RACK
  if(!p.empty())v[pCab]=5;
#endif
  repaint();}
#endif
 void programLoaded(uint32_t i)override{if(i<(uint32_t)NPR){preset=i;presetValues(i,v);repaint();}}
 void uiIdle()override{float g=v[oLevel];if(g>1.0f)over=60;else if(over>0&&--over==0)repaint();if(cal>0){calPk=std::max(calPk,g/powf(10,v[pInput]/20));if(--cal==0&&calPk>.003f){float d=-8-20*log10f(calPk);tap(pInput,roundf(std::min(24.f,std::max(-24.f,d))*2)/2);calPk=0;touch=pInput;hot=160;}repaint();}float a=std::min(1.f,g*2.2f);glow+=(a>glow?.5f:.06f)*(a-glow);if(hot>0&&drag<0&&--hot==0){touch=-1;repaint();}if(glow>.02f){glow=glow<.03f&&a<.01f?0:glow;if(tab==1
#ifdef PROD_RACK
  ||true
#endif
  )repaint();}}
 void set(int p,float x){const PInfo&q=PI[p];x=x<q.mn?q.mn:x>q.mx?q.mx:x;v[p]=x;setParameterValue(p,x);touch=p;hot=70;repaint();}
 void tap(int p,float x){editParameter(p,true);set(p,x);editParameter(p,false);}
 void load(int i){preset=(i+NPR)%NPR;float q[kNumIn];presetValues(preset,q);for(int k=0;k<kNumIn;k++)if(!isRig(k)&&fabsf(q[k]-v[k])>1e-6f)tap(k,q[k]);touch=-1;hot=0;repaint();}
 void ext(const Ctl&c,float&w,float&h){if(c.w>0){w=c.w;h=c.h;return;}float s=c.s;if(c.t==KA||c.t==SEL){w=h=82*s;}else if(c.t==KB)w=h=56*s;else if(c.t==TOG){w=54;h=80;}else if(c.t==FOOT){w=120;h=110;}else w=h=136*s;}
 int hit(double x,double y){for(int i=(int)K.size()-1;i>=0;i--){const Ctl&c=K[i];if(c.tab>=0&&c.tab!=tab)continue;float w,h;ext(c,w,h);if(fabs(x-c.x)<=w/2&&fabs(y-c.y)<=h/2)return i;}return -1;}
 static bool isK(int t){return t==KA||t==KB||t==SEL;}
 static float CW(){return 1132.f/NCAT;}
 void cell(int i,float&x,float&y){int row=0;for(int k=0;k<i;k++)if(PR[k].cat==PR[i].cat)row++;int c=PR[i].cat;x=36+c*CW();y=SY+70+row*49.f;}
 bool onMouse(const MouseEvent&ev)override{double x=ev.pos.getX()/sc(),y=ev.pos.getY()/sc();if(ev.button!=1)return false;
  if(!ev.press){bool r=downFoot;downFoot=false;if(drag>=0){const Ctl&q=K[drag];if(q.t==SEL&&!moved){float n=v[q.p]+1;set(q.p,n>PI[q.p].mx?PI[q.p].mn:n);}editParameter(q.p,false);drag=-1;hot=50;match();r=true;}if(r)repaint();return r;}
  int k=hit(x,y);if(list){if(y>SY){for(int i=0;i<NPR;i++){float a,b;cell(i,a,b);if(x>=a&&x<a+CW()-6&&y>=b&&y<b+47){load(i);break;}}list=false;repaint();return true;}if(k>=0&&(K[k].t==LCDZ)){list=false;repaint();return true;}list=false;}
  if(k<0){repaint();return false;}const Ctl&c=K[k];
  switch(c.t){case LCDZ:list=true;repaint();return true;case PREV:load(preset-1);return true;case NEXT:load(preset+1);return true;case TABB:if((c.v==3)!=(tab==3))tap(pTuner,c.v==3);tab=c.v;touch=-1;hot=0;repaint();return true;
#ifndef PROD_RACK
   case IRB:requestStateFile("ir");return true;
#endif
   case CALB:cal=cal?0:360;calPk=0;touch=-1;hot=0;repaint();return true;case PWR:case MUTB:tap(c.p,v[c.p]>.5f?0:1);match();return true;
#ifndef PROD_RACK
   case SRCB:tap(pSrc,v[pSrc]>.5f?0:1);return true;
   case MICZ:drag=k;touch=pMic;editParameter(pMic,true);set(pMic,(float)(x-330)/118);return true;
#endif
   case BTN:tap(c.p,(float)c.v);match();return true;case FOOT:downFoot=true;lastK=k;/*fallthrough*/case TOG:tap(c.p,v[c.p]>.5f?0:1);match();return true;}
  if(lastK==k&&ev.time-lastClick<350&&c.t!=SEL){tap(c.p,PI[c.p].def);lastK=-1;match();return true;}lastK=k;lastClick=ev.time;
  moved=false;drag=k;dy=y;dv=v[c.p];touch=c.p;editParameter(c.p,true);repaint();return true;}
 bool onMotion(const MotionEvent&ev)override{double x=ev.pos.getX()/sc(),y=ev.pos.getY()/sc();
#ifndef PROD_RACK
  if(drag>=0&&K[drag].t==MICZ){set(pMic,(float)(x-330)/118);return true;}
#endif
  if(drag>=0){int p=K[drag].p;const PInfo&q=PI[p];float d=(dy-y)*(ev.mod&kModifierShift?.0010f:.0055f);dy=y;dv+=d*(q.mx-q.mn);dv=dv<q.mn?q.mn:dv>q.mx?q.mx:dv;float n=q.opt||false?roundf(dv):dv;if(n!=v[p]){moved=true;set(p,n);}return true;}int h=list?-1:hit(x,y);if(h!=hover){hover=h;repaint();}return false;}
 bool onScroll(const ScrollEvent&ev)override{if(list)return true;int k=hit(ev.pos.getX()/sc(),ev.pos.getY()/sc());if(k<0)return false;float dir=ev.delta.getY()>0?1:-1;if(K[k].t==LCDZ){load(preset-(int)dir);return true;}if(!isK(K[k].t))return false;const PInfo&q=PI[K[k].p];float st=q.opt||false?1:(q.mx-q.mn)*.02f;tap(K[k].p,v[K[k].p]+dir*st);match();return true;}
 // ---- disegno
 void txt(FontId f,float x,float y,float s,const char*t,const C&c,int al=ALIGN_CENTER|ALIGN_MIDDLE,float sp=0){fontFaceId(f);fontSize(s);textAlign(al);textLetterSpacing(sp);fillColor(c);text(x,y,t,nullptr);textLetterSpacing(0);}
 void img(int i,float x,float y,float w,float h,float a=1){beginPath();rect(x,y,w,h);fillPaint(imagePattern(x,y,w,h,0,im[i],a));fill();}
 void spr(int i,float cx,float cy,float s){float w=GFX[i].w*s,h=GFX[i].h*s;img(i,cx-w/2,cy-h/2,w,h);}
 std::string val(int p){char b[64];const PInfo&q=PI[p];if(q.opt){int i=(int)(v[p]+.5f);return up(q.opt[i]);}if(!strcmp(q.unit,"dB"))snprintf(b,64,"%+.1f dB",v[p]);
#ifndef PROD_RACK
  else if(p==pMic)snprintf(b,64,"%.0f%% VERSO IL BORDO",100*v[p]);
#endif
  else if(q.mx>2)snprintf(b,64,"%.0f %s",v[p],q.unit);else snprintf(b,64,"%.0f%%",100*(v[p]-q.mn)/(q.mx-q.mn));return b;}
 void led(float x,float y,bool on,uint32_t c,float r=5){if(on){beginPath();circle(x,y,r*4.5f);fillPaint(radialGradient(x,y,r*.5f,r*4.5f,hex(c,.55f),hex(c,0)));fill();}beginPath();circle(x,y,r);fillPaint(radialGradient(x-r*.3f,y-r*.3f,0,r*1.2f,on?hex(0xFFF0D0):hex(0x4A2A22),on?hex(c):hex(0x1A0C0A)));fill();}
 void ticks(const Ctl&c,uint32_t col,int n){float r0=40*c.s,r1=45*c.s;for(int i=0;i<n;i++){float a=(-.75f+1.5f*i/(n-1))*M_PI-M_PI/2;beginPath();moveTo(c.x+cosf(a)*r0,c.y+sinf(a)*r0);lineTo(c.x+cosf(a)*r1,c.y+sinf(a)*r1);strokeColor(hex(col,.85f));strokeWidth(i%5==0||n<11?2.f:1.1f);stroke();}}
 void ctl(int i){const Ctl&c=K[i];
#ifdef PROD_RACK
  const bool gold=c.tab==0&&MLIGHT[(int)(c.x/200)];
#else
  const int am=(int)(v[pAmp]+.5f);const bool gold=c.tab==1&&LIGHT[am];
#endif
  const uint32_t lc=gold?DARK:CREAM;const PInfo*q=c.p>=0?&PI[c.p]:0;float t=q?(v[c.p]-q->mn)/(q->mx-q->mn):0,a=(-.75f+1.5f*t)*M_PI-M_PI/2;
  switch(c.t){
  case KA:{ticks(c,gold?DARK:GOLD,11);spr(G_KNOBA,c.x,c.y,c.s);float r0=20*c.s,r1=31*c.s;for(int k=0;k<2;k++){beginPath();moveTo(c.x+cosf(a)*r0*.35f,c.y+sinf(a)*r0*.35f);lineTo(c.x+cosf(a)*r1,c.y+sinf(a)*r1);strokeColor(k?hex(0xFFF6E2):hex(0,.55f));strokeWidth((k?2.6f:4.6f)*c.s);lineCap(NanoVG::ROUND);stroke();}
   txt(ft,c.x,c.y+59*c.s+2,gold?14:13.5f,c.lab,hex(lc,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.8f);break;}
  case KB:{spr(G_KNOBB,c.x,c.y,c.s);beginPath();moveTo(c.x+cosf(a)*5*c.s,c.y+sinf(a)*5*c.s);lineTo(c.x+cosf(a)*21*c.s,c.y+sinf(a)*21*c.s);strokeColor(hex(0x1A120A));strokeWidth(3*c.s);lineCap(NanoVG::ROUND);stroke();txt(ft,c.x,c.y+34*c.s+2,11.5f,c.lab,hex(tab==0&&gold?DARK:CREAM,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.3f);break;}
  case SEL:{int n=q->nopt;if(c.lab)ticks(c,gold?DARK:GOLD,n);int f=(int)lroundf(t*12);spr(G_SEL0+f,c.x,c.y,c.s);if(c.lab){txt(ft,c.x,c.y+60*c.s+2,gold?14:13.5f,c.lab,hex(lc,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.8f);txt(ft,c.x,c.y-59*c.s,14.5f,q->opt[(int)(v[c.p]+.5f)],gold?hex(0x8A1E08):hex(ORANGE));}else txt(ft,c.x,c.y+38,13,up(q->opt[(int)(v[c.p]+.5f)]).c_str(),hex(gold?0x7A2206:ORANGE));break;}
  case TOG:{bool on=v[c.p]>.5f;spr(on?G_TOG1:G_TOG0,c.x,c.y,c.s);txt(ft,c.x,c.y+61,13,c.lab,hex(lc,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.3f);led(c.x,c.y-50,on,0xFF5A1E,4.5f);break;}
  case PWR:{bool on=v[c.p]>.5f;float w=c.w*240/204,h=c.h*120/84;img(on?G_BTN1:G_BTN,c.x-w/2,c.y-h/2,w,h);txt(fb,c.x,c.y+1,12.5f,on?"ON":"OFF",hex(on?0x2A0E00:CREAM,on?1:.7f));break;}
  case MUTB:
#ifdef PROD_RACK
  case CALB:
#endif
  {bool on=c.t==MUTB?v[c.p]>.5f:cal>0;float w=c.w*240/204,h=c.h*120/84;img(on?G_BTN1:G_BTN,c.x-w/2,c.y-h/2,w,h);txt(fb,c.x,c.y+1,11.5f,c.t==CALB&&cal?"...":c.lab,hex(on?0x2A0E00:CREAM,.92f));break;}
#ifndef PROD_RACK
  case IRB:case CALB:case SRCB:{bool ho=hover==i,on=c.t==SRCB?v[pSrc]>.5f:c.t==CALB?cal>0:false;beginPath();roundedRect(c.x-c.w/2,c.y-c.h/2,c.w,c.h,4);fillColor(hex(on?ORANGE:0x0C0A09,on?.95f:.72f));fill();strokeColor(hex(GOLD,ho?.95f:.45f));strokeWidth(1);stroke();
   std::string t=c.t==SRCB?std::string("IN: ")+up(oSrc[(int)(v[pSrc]+.5f)]):c.t==CALB&&cal?"SUONA FORTE":c.lab;txt(ft,c.x,c.y+(c.t==IRB&&!irName.empty()?-8:0),12.5f,t.c_str(),hex(on?0x2A0E00:CREAM,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.5f);if(c.t==IRB&&!irName.empty())txt(ft,c.x,c.y+9,11.5f,irName.c_str(),hex(ORANGE));break;}
#endif
  case FOOT:{spr(downFoot&&lastK==i?G_FOOT1:G_FOOT,c.x,c.y,1.05f);led(c.x,SY+362,v[c.p]>.5f,0xFF3B14,6);break;}
  case PREV:case NEXT:case TABB:case BTN:{bool on=c.t==TABB?tab==c.v:c.t==BTN&&(int)(v[c.p]+.5f)==c.v;float w=c.w*240/204,h=c.h*120/84;img(on?G_BTN1:G_BTN,c.x-w/2,c.y-h/2,w,h);bool ho=hover==i;
   if(c.t==PREV||c.t==NEXT){float d=c.t==NEXT?7:-7;beginPath();moveTo(c.x+d,c.y);lineTo(c.x-d*.7f,c.y-8);lineTo(c.x-d*.7f,c.y+8);closePath();fillColor(hex(ho?0xFFB45A:CREAM));fill();}
   else{float fs=c.t==TABB?14.5f:false?20:c.s<.8f?13:15;txt(c.t==TABB||false?fb:ft,c.x,c.y+1,c.t==TABB||false?fs*.84f:fs,c.lab,on?hex(0x2A0E00):hex(ho?0xFFFFFF:CREAM,ho?1:.88f));}break;}
  }}
 void bar(float x,float y,float w,float h,int n,float f,bool ctr=false){float d=w/n;for(int i=0;i<n;i++){bool on=ctr?abs(i-(int)lroundf(f*(n-1)))<1:f*n>i+.25f;beginPath();rect(x+i*d,y,d-2,h);fillColor(hex(INK,on?.92f:.13f));fill();}}
 void grid(float x,float y,float w,float h){beginPath();for(float a=x;a<x+w;a+=3)rect(a,y,.7f,h);for(float b=y;b<y+h;b+=3)rect(x,b,w,.7f);fillColor(hex(0xFFC070,.17f));fill();}
 void panelLcd(float x,float y,float w,float h){beginPath();roundedRect(x,y,w,h,7);fillPaint(radialGradient(x+w*.5f,y+h*.42f,h*.2f,w*.62f,hex(0xFFA23A),hex(0xF0700E)));fill();}
 void glass(float x,float y,float w,float h){grid(x,y,w,h);beginPath();roundedRect(x,y,w,h,7);fillPaint(boxGradient(x+3,y+6,w-6,h-6,9,16,hex(0x3A1200,0),hex(0x3A1200,.62f)));fill();beginPath();moveTo(x,y);lineTo(x+w*.42f,y);lineTo(x+w*.30f,y+h);lineTo(x,y+h);closePath();fillPaint(linearGradient(x,y,x+w*.3f,y+h,hex(0xFFFFFF,.13f),hex(0xFFFFFF,.02f)));fill();}
 void lcd(){const float x=291,y=21,w=558,h=128;panelLcd(x,y,w,h);char b[96];const C ink=hex(INK);const int L=ALIGN_LEFT|ALIGN_MIDDLE,R=ALIGN_RIGHT|ALIGN_MIDDLE;
  beginPath();rect(x+12,y+30,w-24,1.5f);rect(x+12,y+98,w-24,1.5f);fillColor(hex(INK,.75f));fill();
  if(cal>0){txt(fl,x+w/2,y+17,22,"CALIBRAZIONE",ink);txt(fd,x+w/2,y+62,34,
#ifdef PROD_RACK
   
#ifdef PROD_VOCE
   "Canta forte, come nel ritornello"
#else
   "Suona forte per qualche secondo"
#endif
  
#else
   "Suona forte, accordi pieni"
#endif
  ,ink);bar(x+16,y+106,w-32,13,60,1-cal/360.f);glass(x,y,w,h);return;}
  if(touch>=0&&touch<kNumIn){const PInfo&q=PI[touch];txt(fl,x+16,y+17,22,up(q.name).c_str(),ink,L);std::string s=val(touch);txt(fd,x+w/2,y+64,52,s.c_str(),ink);if(!q.opt)bar(x+16,y+106,w-32,13,60,(v[touch]-q.mn)/(q.mx-q.mn));else bar(x+16,y+106,w-32,13,q.nopt,q.nopt>1?(v[touch]-q.mn)/(q.mx-q.mn):0,true);glass(x,y,w,h);return;}
  snprintf(b,96,"%02d/%02d  %s%s",preset+1,NPR,catN[PR[preset].cat],edited()?"  *MODIFICATO":"");txt(fl,x+16,y+17,22,b,ink,L);
  
#ifdef PROD_RACK
#if defined(PROD_VOCE)
  {std::string q=up(oKey[(int)(v[pKey]+.5f)])+" "+up(oScale[(int)(v[pScale]+.5f)]);txt(fl,x+w-16,y+17,22,q.c_str(),ink,R);}
#elif defined(PROD_JAM)
  {static const char*QL[]={"","m","","dim"};int k=(int)(v[oKeyD]+.5f);int c=(int)(v[oChord]+.5f);std::string q=v[pListen]>.5f?(v[oKeyD]<-.5f?std::string("ASCOLTO..."):up(oKey[k%12])+" "+up(oScale[k/12])):up(oKey[(int)(v[pKey]+.5f)])+" "+up(oScale[(int)(v[pScale]+.5f)]);txt(fl,x+w-16,y+17,22,q.c_str(),ink,R);
   static const char*EN_[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};std::string a=std::string(EN_[(c/4)%12])+QL[c%4];txt(fd,x+w-30,y+53,30,a.c_str(),ink,R);int b=((int)v[oBeat])%4;for(int i=0;i<4;i++){beginPath();rect(x+18+i*14,y+48,10,10);fillColor(hex(INK,i==b?.9f:.16f));fill();}}
#elif defined(PROD_TASTI)
  txt(fl,x+w-16,y+17,22,up(oWave[(int)(v[pWave]+.5f)]).c_str(),ink,R);
#endif
#else
  txt(fl,x+w-16,y+17,22,up(oAmp[(int)(v[pAmp]+.5f)]).c_str(),ink,R);
#endif
  
  txt(fd,x+w/2,y+53,40,PR[preset].name,ink);
  txt(fl,x+w/2,y+84,21,PR[preset].hint,ink);
  float m=v[oNote];int mi=(int)lroundf(m);if(m>1){snprintf(b,96,"%s%d",NN[mi%12],mi/12-1);txt(fd,x+42,y+114,25,b,ink);}else txt(fl,x+42,y+114,21,"---",ink);bar(x+82,y+107,210,13,21,m>1?.5f+(m-mi):-9,true);beginPath();moveTo(x+186,y+104);lineTo(x+182,y+100);lineTo(x+190,y+100);closePath();fillColor(ink);fill();
  float lv=v[oLevel]>1e-4f?1+20*log10f(v[oLevel])/54:0;txt(fl,x+330,y+114,21,over>0?"FORTE":"LIV",ink);bar(x+356,y+107,186,13,24,lv<0?0:lv>1?1:lv);glass(x,y,w,h);}
 void tuner(){panelLcd(24,SY+10,1152,568);const C ink=hex(INK);float m=v[oNote];int mi=(int)lroundf(m);float c=(m-mi)*100;char b[64];txt(fl,60,SY+42,26,"ACCORDATORE",ink,ALIGN_LEFT|ALIGN_MIDDLE);txt(fl,1140,SY+42,26,"USCITA MUTA",ink,ALIGN_RIGHT|ALIGN_MIDDLE);
  bool on=m>1,ok=on&&fabsf(c)<4;txt(fd,600,SY+225,on?270:120,on?NN[mi%12]:"---",ink);if(on){snprintf(b,64,"%d",mi/12-1);txt(fd,790,SY+300,70,b,ink);}
  for(int i=0;i<51;i++){float x=120+i*19.2f,hh=i==25?74:i%5==0?48:30;int q=on?(int)lroundf((c/50+1)*25):-9;beginPath();rect(x-6,SY+420-hh/2,12,hh);fillColor(hex(INK,q==i?.95f:i==25?.45f:.15f));fill();}
  snprintf(b,64,"%+.0f CENT",c);txt(fd,600,SY+505,46,!on?"SUONA UNA CORDA":ok?"INTONATO":b,ink);static const char*S6[]={"MI","LA","RE","SOL","SI","MI"};static const int M6[]={40,45,50,55,59,64};for(int i=0;i<6;i++){float x=375+i*90;bool h=on&&mi==M6[i];beginPath();roundedRect(x-34,SY+72,68,34,4);fillColor(hex(INK,h?.92f:.12f));fill();txt(fd,x,SY+89,27,S6[i],hex(h?ORANGE:INK));}glass(24,SY+10,1152,568);}
#ifdef PROD_RACK
 void onNanoDisplay()override{scale(sc(),sc());img(G_TOP,0,0,1200,170);img(G_RACK,0,SY,1200,590);
  {
#if defined(PROD_VOCE)
   static const char*PN[]={"INTONAZIONE","PULIZIA","TONO","COMPRESSORE","DOPPIA","SPAZIO"},*TT="VOCE";
#elif defined(PROD_JAM)
   static const char*PN[]={"ARMONIA","GROOVE","BATTERIA","BASSO","TASTIERE","TU E LA SALA"},*TT="JAM",*PL[]={"ASCOLTA LA CHITARRA","SUONA ANCHE DA FERMO","","","","RIVERBERO"};
   for(int i=0;i<6;i++)txt(ft,115+i*194,SY+414,11.5f,PL[i],hex(MLIGHT[i]?DARK:CREAM,.85f),ALIGN_CENTER|ALIGN_MIDDLE,.3f);
#elif defined(PROD_TASTI)
   static const char*PN[]={"SUONO","FILTRO","INVILUPPO","MOVIMENTO","CARATTERE","SPAZIO"},*TT="TASTI";
#else
   static const char*PN[]={"PULIZIA","IMPATTO","TONO","COMPRESSORE","CARATTERE","SPAZIO"},*TT="BATTERIA";
#endif
for(int i=0;i<6;i++)txt(fb,115+i*194,SY+98,15,PN[i],hex(MLIGHT[i]?DARK:CREAM,.95f));
   txt(fb,1065,104,strlen(TT)>6?17:21,TT,hex(GOLD,.9f),ALIGN_CENTER|ALIGN_MIDDLE,strlen(TT)>6?4:8);
   // riduzione del compressore: lancetta a led
   float g=v[oGr]*24;
#ifdef PROD_JAM
   g=0;if(false)
#else
   if(!SYNTH)
#endif
   for(int k=0;k<12;k++){float x=115+3*194-66+k*12;beginPath();roundedRect(x,SY+412,8,5,1.5f);fillColor(g>k*1.5f+.5f?hex(0xFF7A20):hex(0x000000,.30f));fill();}
   
#ifdef PROD_VOCE
   bool t=v[oNote]>1&&v[pTunOn]>.5f;led(115,SY+415,t,0xFF7A20,4);
#endif
   }
#else
 void onNanoDisplay()override{scale(sc(),sc());img(G_TOP,0,0,1200,170);int am=(int)(v[pAmp]+.5f);img(tab==0?G_PEDALI:tab==1?G_AMPLI0+am:G_CASSA,0,SY,1200,590);
  if(tab==1){float X=1100,Y=SY+450;(void)X;(void)Y;}
  if(tab==0){static const char*PN[]={"VELLUTO","SPINTA","GRAFFIO","GIOSTRA","ECO A NASTRO","CATTEDRALE"};static const char*PD[]={"compressore ottico","boost trasparente","overdrive","modulazione","delay","riverbero"};for(int i=0;i<6;i++){float x=115+i*194;uint32_t c=i==0?0x2A2014:CREAM;txt(fb,x,SY+324,i==4?15:17,PN[i],hex(c));txt(ft,x,SY+341,13,PD[i],hex(c,.8f));}}
  if(tab==2){float X=330+v[pMic]*118;spr(G_MIC,X+62*1.35f,SY+211+42*1.35f,1.35f);txt(ft,330,SY+345,13,"CENTRO",hex(CREAM,v[pMic]<.4f?.95f:.4f));txt(ft,452,SY+345,13,"BORDO",hex(CREAM,v[pMic]>.6f?.95f:.4f));}
#endif
  for(size_t i=0;i<K.size();i++)if(K[i].tab<0||K[i].tab==tab)if(K[i].t!=LCDZ&&K[i].t!=MICZ&&(tab!=3||K[i].tab<0))ctl(i);if(tab==3)tuner();lcd();
  if(list){beginPath();rect(0,SY,1200,590);fillColor(hex(0x0A0706,.88f));fill();panelLcd(24,SY+10,1152,568);for(int c=0;c<NCAT;c++){txt(fd,46+c*CW(),SY+44,NCAT>4?26:30,catN[c],hex(INK),ALIGN_LEFT|ALIGN_MIDDLE);}
   for(int i=0;i<NPR;i++){float x,y;cell(i,x,y);bool on=i==preset;if(on){beginPath();rect(x,y,CW()-6,46);fillColor(hex(INK,.93f));fill();}scissor(x,y,CW()-8,47);txt(fd,x+8,NCAT>4?y+23:y+16,NCAT>4?20:25,PR[i].name,hex(on?ORANGE:INK),ALIGN_LEFT|ALIGN_MIDDLE);if(NCAT<=4)txt(fl,x+8,y+35,16,PR[i].hint,hex(on?ORANGE:INK,.9f),ALIGN_LEFT|ALIGN_MIDDLE);resetScissor();}glass(24,SY+10,1152,568);}
 }
};
UI*createUI(){return new AmpUI();}
END_NAMESPACE_DISTRHO
