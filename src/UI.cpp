#include "DistrhoUI.hpp"
#include "params.hpp"
#include "fonts.hpp"
#include "gfx.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
extern "C" const unsigned char tb_gfx[];
START_NAMESPACE_DISTRHO
typedef DGL_NAMESPACE::Color C;
static C hex(uint32_t h,float a=1){return C(int(h>>16&255),int(h>>8&255),int(h&255),a);}
static const float LW=1200,LH=760,SY=170; // coordinate logiche
static const uint32_t INK=0x241003,ORANGE=0xFF9428,CREAM=0xEFE3C8,GOLD=0xD9AE6B,DARK=0x120D08;
enum{KA,KB,SEL,TOG,FOOT,BTN,RNDB,TABB,PREV,NEXT,LCDZ};
struct Ctl{int t,p;float x,y,w,h;int tab,v;const char*lab;float s;};
static const char*NN[]={"DO","DO#","RE","RE#","MI","FA","FA#","SOL","SOL#","LA","LA#","SI"};
static std::string up(const char*s){std::string o;for(const unsigned char*p=(const unsigned char*)s;*p;p++){if(*p>='a'&&*p<='z')o+=char(*p-32);else if(*p==0xC3&&p[1]>=0xA0&&p[1]!=0xB7){o+=char(0xC3);o+=char(p[1]-32);p++;}else if((*p==0xC4&&p[1]==0x83)){o+=char(0xC4);o+=char(0x82);p++;}else if(*p==0xC8&&(p[1]==0x9B||p[1]==0x99)){o+=char(0xC8);o+=char(p[1]-1);p++;}else o+=char(*p);}return o;}
class TarafUI:public UI{
 float v[kNumAll];std::vector<Ctl>K;NanoImage im[GFX_N];int tab=0,drag=-1,hover=-1,preset=0,touch=-1,hot=0;double dy=0;float dv=0,glow=0,lev=0;bool list=false,downFoot=false;FontId fb,ft,fl,fd;uint lastClick=0;int lastK=-1;float blink=0;
 void add(int t,int p,float x,float y,int tb,const char*l=0,float s=1,int val=0,float w=0,float h=0){K.push_back({t,p,x,y,w,h,tb,val,l,s});}
public:
 TarafUI():UI(DISTRHO_UI_DEFAULT_WIDTH,DISTRHO_UI_DEFAULT_HEIGHT){
  fb=createFontFromMemory("b",fontBold,sizeof fontBold,false);ft=createFontFromMemory("t",fontText,sizeof fontText,false);fl=createFontFromMemory("l",fontLcd,sizeof fontLcd,false);fd=createFontFromMemory("d",fontBig,sizeof fontBig,false);
  for(int i=0;i<GFX_N;i++)im[i]=createImageFromMemory(tb_gfx+GFX[i].off,GFX[i].size,IMAGE_GENERATE_MIPMAPS);
  setGeometryConstraints(600,380,true);const double sf=getScaleFactor();if(sf>1.05)setSize(uint(DISTRHO_UI_DEFAULT_WIDTH*sf),uint(DISTRHO_UI_DEFAULT_HEIGHT*sf));
  for(int i=0;i<kNumAll;i++)v[i]=PI[i].def;v[oStep]=-1;
  // barra alta
  add(KA,pInput,62,104,-1,"INGRESSO",.68f);add(KA,pWarm,142,104,-1,"CALORE",.68f);add(KA,pOut,222,104,-1,"USCITA",.68f);add(LCDZ,-1,570,85,-1,0,1,0,560,130);add(PREV,-1,908,56,-1,"◀",1,0,52,40);add(NEXT,-1,908,114,-1,"▶",1,0,52,40);
  static const char*T[]={"AMPLI","PEDALI","STRUMENTI","JAM"};for(int i=0;i<4;i++)add(TABB,-1,1008+(i%2)*114,56+(i/2)*58,-1,T[i],1,i,108,42);
  // ampli
  const float ay=SY+434;add(SEL,pAmp,142,ay,0,"CANALE");add(KA,pGain,258,ay,0,"GAIN");add(TOG,pBright,344,ay,0,"BRILLANTE");add(KA,pBass,434,ay,0,"BASSI");add(KA,pMid,544,ay,0,"MEDI");add(KA,pTreble,654,ay,0,"ALTI");add(KA,pMic,764,ay,0,"MICROFONO");add(KA,pGate,874,ay,0,"GATE");add(TOG,pDouble,962,ay,0,"DOPPIA");add(SEL,pCab,1060,ay,0,"CASSA");
  // pedali
  auto cx=[](int i){return 115.f+i*194;};const float y1=SY+176;
  add(KB,pComp,cx(0),SY+200,1,"COMPRESSIONE",1.25f);add(KB,pDrive,cx(1)-38,y1,1,"DRIVE",.95f);add(KB,pTone,cx(1)+38,y1+62,1,"TONO",.95f);add(KB,pWah,cx(2),SY+200,1,"SENSIBILITÀ",1.25f);
  add(KB,pRate,cx(3)-38,y1-26,1,"VELOCITÀ",.85f);add(KB,pDepth,cx(3)+38,y1-26,1,"INTENSITÀ",.85f);add(SEL,pMod,cx(3),SY+244,1,0,.72f);
  add(KB,pDelay,cx(4)-38,y1-26,1,"MIX",.85f);add(KB,pTime,cx(4)+38,y1-26,1,"TEMPO",.85f);add(KB,pFeedback,cx(4),y1+62,1,"RIPETIZIONI",.85f);
  add(KB,pReverb,cx(5)-38,y1-26,1,"MIX",.85f);add(KB,pSize,cx(5)+38,y1-26,1,"AMBIENTE",.85f);add(KB,pShim,cx(5),y1+62,1,"SHIMMER",.85f);
  static const int F[]={pCompOn,pDrvOn,pWahOn,pModOn,pDlyOn,pRevOn};for(int i=0;i<6;i++)add(FOOT,F[i],cx(i),SY+434,1,0,1);
  // strumenti
  for(int i=0;i<10;i++)add(BTN,pInst,176+(i%5)*212,SY+112+(i/5)*92,2,oInst[i],1,i,196,76);
  add(KA,pMorph,150,SY+376,2,"MIX",1.1f);add(KA,pExpr,276,SY+376,2,"ESPRESSIONE");add(KA,pVib,396,SY+376,2,"VIBRATO");add(KA,pSustain,516,SY+376,2,"SUSTAIN");
  for(int i=0;i<5;i++)add(BTN,pHarm,674+i*102,SY+382,2,oHarm[i],.8f,i,98,50);
  // jam
  add(RNDB,pJam,156,SY+150,3,0,1.05f);for(int i=0;i<8;i++)add(BTN,pStyle,326+(i%4)*152,SY+96+(i/4)*56,3,oStyle[i],.86f,i,146,50);
  add(SEL,pKey,972,SY+118,3,"TONALITÀ",.95f);add(TOG,pMinor,1078,SY+118,3,"MODO");add(TOG,pSync,1050,SY+240,3,0,.8f);
  static const int JK[]={pBpm,pDrums,pBassVol,pChords,pSoloVol};static const char*JN[]={"VELOCITÀ","BATTERIA","BASSO","ACCORDI","SOLISTA"};for(int i=0;i<5;i++)add(KA,JK[i],128+i*108,SY+392,3,JN[i],.92f);
  for(int i=0;i<3;i++)add(BTN,pSoloMode,716+i*150,SY+334,3,oSoloM[i],.86f,i,144,48);for(int i=0;i<9;i++)add(BTN,pSoloInst,690+(i%5)*98,SY+424+(i/5)*50,3,oInst[i+1],.72f,i+1,94,44);
 }
protected:
 float sc()const{return getWidth()/LW;}
 void match(){for(int i=0;i<NPR;i++){float q[kNumIn];presetValues(i,q);bool ok=true;for(int k=0;k<kNumIn&&ok;k++)if(k!=pInput&&k!=pSync&&fabsf(q[k]-v[k])>.002f*(PI[k].mx-PI[k].mn))ok=false;if(ok){preset=i;return;}}}
 bool edited(){float q[kNumIn];presetValues(preset,q);for(int k=0;k<kNumIn;k++)if(k!=pInput&&k!=pSync&&fabsf(q[k]-v[k])>.002f*(PI[k].mx-PI[k].mn))return true;return false;}
 void parameterChanged(uint32_t i,float x)override{if(i>=kNumAll||v[i]==x)return;v[i]=x;if(i<kNumIn&&drag<0)match();repaint();}
 void programLoaded(uint32_t i)override{if(i<(uint32_t)NPR){preset=i;presetValues(i,v);repaint();}}
 void uiIdle()override{float g=v[oLevel];float a=std::min(1.f,g*2.2f);glow+=(a>glow?.5f:.06f)*(a-glow);if(hot>0&&drag<0&&--hot==0){touch=-1;repaint();}if(glow>.02f){glow=glow<.03f&&a<.01f?0:glow;if(tab==0)repaint();}}
 void set(int p,float x){const PInfo&q=PI[p];x=x<q.mn?q.mn:x>q.mx?q.mx:x;v[p]=x;setParameterValue(p,x);touch=p;hot=70;repaint();}
 void tap(int p,float x){editParameter(p,true);set(p,x);editParameter(p,false);}
 void load(int i){preset=(i+NPR)%NPR;float q[kNumIn];presetValues(preset,q);for(int k=0;k<kNumIn;k++)if(k!=pInput&&k!=pSync&&fabsf(q[k]-v[k])>1e-6f)tap(k,q[k]);touch=-1;hot=0;repaint();}
 void ext(const Ctl&c,float&w,float&h){if(c.w>0){w=c.w;h=c.h;return;}float s=c.s;if(c.t==KA||c.t==SEL){w=h=82*s;}else if(c.t==KB)w=h=56*s;else if(c.t==TOG){w=54;h=80;}else if(c.t==FOOT){w=120;h=110;}else w=h=136*s;}
 int hit(double x,double y){for(int i=(int)K.size()-1;i>=0;i--){const Ctl&c=K[i];if(c.tab>=0&&c.tab!=tab)continue;float w,h;ext(c,w,h);if(fabs(x-c.x)<=w/2&&fabs(y-c.y)<=h/2)return i;}return -1;}
 static bool isK(int t){return t==KA||t==KB||t==SEL;}
 void cell(int i,float&x,float&y){int row=0;for(int k=0;k<i;k++)if(PR[k].cat==PR[i].cat)row++;int c=PR[i].cat;x=44+(c>2?2:c)*374;y=SY+60+(c==3?row+7.75f:row)*35.6f;}
 bool onMouse(const MouseEvent&ev)override{double x=ev.pos.getX()/sc(),y=ev.pos.getY()/sc();if(ev.button!=1)return false;
  if(!ev.press){bool r=downFoot;downFoot=false;if(drag>=0){editParameter(K[drag].p,false);drag=-1;hot=50;match();r=true;}if(r)repaint();return r;}
  int k=hit(x,y);if(list){if(y>SY){for(int i=0;i<NPR;i++){float a,b;cell(i,a,b);if(x>=a&&x<a+364&&y>=b&&y<b+35){load(i);break;}}list=false;repaint();return true;}if(k>=0&&(K[k].t==LCDZ)){list=false;repaint();return true;}list=false;}
  if(k<0){repaint();return false;}const Ctl&c=K[k];
  switch(c.t){case LCDZ:list=true;repaint();return true;case PREV:load(preset-1);return true;case NEXT:load(preset+1);return true;case TABB:tab=c.v;repaint();return true;
   case BTN:tap(c.p,(float)c.v);match();return true;case FOOT:downFoot=true;lastK=k;/*fallthrough*/case TOG:case RNDB:tap(c.p,v[c.p]>.5f?0:1);match();return true;}
  if(lastK==k&&ev.time-lastClick<350&&c.t!=SEL){tap(c.p,PI[c.p].def);lastK=-1;match();return true;}lastK=k;lastClick=ev.time;
  if(c.t==SEL&&PI[c.p].nopt<=4){float n=v[c.p]+1;tap(c.p,n>PI[c.p].mx?PI[c.p].mn:n);match();return true;}
  drag=k;dy=y;dv=v[c.p];touch=c.p;editParameter(c.p,true);repaint();return true;}
 bool onMotion(const MotionEvent&ev)override{double x=ev.pos.getX()/sc(),y=ev.pos.getY()/sc();if(drag>=0){int p=K[drag].p;const PInfo&q=PI[p];float d=(dy-y)*(ev.mod&kModifierShift?.0010f:.0055f);dy=y;dv+=d*(q.mx-q.mn);dv=dv<q.mn?q.mn:dv>q.mx?q.mx:dv;float n=q.opt||p==pBpm?roundf(dv):dv;if(n!=v[p])set(p,n);return true;}int h=list?-1:hit(x,y);if(h!=hover){hover=h;repaint();}return false;}
 bool onScroll(const ScrollEvent&ev)override{if(list)return true;int k=hit(ev.pos.getX()/sc(),ev.pos.getY()/sc());if(k<0)return false;float dir=ev.delta.getY()>0?1:-1;if(K[k].t==LCDZ){load(preset-(int)dir);return true;}if(!isK(K[k].t))return false;const PInfo&q=PI[K[k].p];float st=q.opt||K[k].p==pBpm?1:(q.mx-q.mn)*.02f;tap(K[k].p,v[K[k].p]+dir*st);match();return true;}
 // ---- disegno
 void txt(FontId f,float x,float y,float s,const char*t,const C&c,int al=ALIGN_CENTER|ALIGN_MIDDLE,float sp=0){fontFaceId(f);fontSize(s);textAlign(al);textLetterSpacing(sp);fillColor(c);text(x,y,t,nullptr);textLetterSpacing(0);}
 void img(int i,float x,float y,float w,float h,float a=1){beginPath();rect(x,y,w,h);fillPaint(imagePattern(x,y,w,h,0,im[i],a));fill();}
 void spr(int i,float cx,float cy,float s){float w=GFX[i].w*s,h=GFX[i].h*s;img(i,cx-w/2,cy-h/2,w,h);}
 std::string val(int p){char b[64];const PInfo&q=PI[p];if(q.opt){int i=(int)(v[p]+.5f);if(p==pSync)return i?"SEGUE LA DAW":"LIBERO";return up(q.opt[i]);}if(!strcmp(q.unit,"dB"))snprintf(b,64,"%+.1f dB",v[p]);else if(q.mx>2)snprintf(b,64,"%.0f %s",v[p],q.unit);else snprintf(b,64,"%.0f%%",100*(v[p]-q.mn)/(q.mx-q.mn));return b;}
 void led(float x,float y,bool on,uint32_t c,float r=5){if(on){beginPath();circle(x,y,r*4.5f);fillPaint(radialGradient(x,y,r*.5f,r*4.5f,hex(c,.55f),hex(c,0)));fill();}beginPath();circle(x,y,r);fillPaint(radialGradient(x-r*.3f,y-r*.3f,0,r*1.2f,on?hex(0xFFF0D0):hex(0x4A2A22),on?hex(c):hex(0x1A0C0A)));fill();}
 void ticks(const Ctl&c,uint32_t col,int n){float r0=40*c.s,r1=45*c.s;for(int i=0;i<n;i++){float a=(-.75f+1.5f*i/(n-1))*M_PI-M_PI/2;beginPath();moveTo(c.x+cosf(a)*r0,c.y+sinf(a)*r0);lineTo(c.x+cosf(a)*r1,c.y+sinf(a)*r1);strokeColor(hex(col,.85f));strokeWidth(i%5==0||n<11?2.f:1.1f);stroke();}}
 void ctl(int i){const Ctl&c=K[i];const bool gold=c.tab==0;const uint32_t lc=gold?DARK:CREAM;const PInfo*q=c.p>=0?&PI[c.p]:0;float t=q?(v[c.p]-q->mn)/(q->mx-q->mn):0,a=(-.75f+1.5f*t)*M_PI-M_PI/2;
  switch(c.t){
  case KA:{ticks(c,gold?DARK:GOLD,11);spr(G_KNOBA,c.x,c.y,c.s);float r0=20*c.s,r1=31*c.s;for(int k=0;k<2;k++){beginPath();moveTo(c.x+cosf(a)*r0*.35f,c.y+sinf(a)*r0*.35f);lineTo(c.x+cosf(a)*r1,c.y+sinf(a)*r1);strokeColor(k?hex(0xFFF6E2):hex(0,.55f));strokeWidth((k?2.6f:4.6f)*c.s);lineCap(NanoVG::ROUND);stroke();}
   txt(ft,c.x,c.y+59*c.s+2,gold?14:13.5f,c.lab,hex(lc,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.8f);break;}
  case KB:{const bool dk=c.p==pComp;(void)dk;spr(G_KNOBB,c.x,c.y,c.s);beginPath();moveTo(c.x+cosf(a)*5*c.s,c.y+sinf(a)*5*c.s);lineTo(c.x+cosf(a)*21*c.s,c.y+sinf(a)*21*c.s);strokeColor(hex(0x1A120A));strokeWidth(3*c.s);lineCap(NanoVG::ROUND);stroke();txt(ft,c.x,c.y+34*c.s+2,11.5f,c.lab,hex(CREAM,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.3f);break;}
  case SEL:{int n=q->nopt;if(c.lab)ticks(c,gold?DARK:GOLD,n);int f=(int)lroundf(t*12);spr(G_SEL0+f,c.x,c.y,c.s);if(c.lab){txt(ft,c.x,c.y+60*c.s+2,gold?14:13.5f,c.lab,hex(lc,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.8f);txt(ft,c.x,c.y-59*c.s,14.5f,q->opt[(int)(v[c.p]+.5f)],gold?hex(0x8A1E08):hex(ORANGE));}else txt(ft,c.x,c.y+38,13,up(q->opt[(int)(v[c.p]+.5f)]).c_str(),hex(ORANGE));break;}
  case TOG:{bool on=v[c.p]>.5f;spr(on?G_TOG1:G_TOG0,c.x,c.y,c.s);if(c.p==pMinor){txt(ft,c.x,c.y-52,13,"MINORE",on?hex(ORANGE):hex(CREAM,.5f));txt(ft,c.x,c.y+57,13,"MAGGIORE",!on?hex(ORANGE):hex(CREAM,.5f));}
   else if(c.p==pSync){txt(ft,c.x+30,c.y-11,12.5f,"DAW",on?hex(ORANGE):hex(CREAM,.5f),ALIGN_LEFT|ALIGN_MIDDLE);txt(ft,c.x+30,c.y+11,12.5f,"LIBERO",!on?hex(ORANGE):hex(CREAM,.5f),ALIGN_LEFT|ALIGN_MIDDLE);}
   else{txt(ft,c.x,c.y+61,13,c.lab,hex(lc,.95f),ALIGN_CENTER|ALIGN_MIDDLE,.3f);led(c.x,c.y-50,on,0xFF5A1E,4.5f);}break;}
  case FOOT:{spr(downFoot&&lastK==i?G_FOOT1:G_FOOT,c.x,c.y,1.05f);led(c.x,SY+362,v[c.p]>.5f,0xFF3B14,6);break;}
  case PREV:case NEXT:case TABB:case BTN:{bool on=c.t==TABB?tab==c.v:c.t==BTN&&(int)(v[c.p]+.5f)==c.v;float w=c.w*240/204,h=c.h*120/84;img(on?G_BTN1:G_BTN,c.x-w/2,c.y-h/2,w,h);bool ho=hover==i;
   if(c.t==PREV||c.t==NEXT){float d=c.t==NEXT?7:-7;beginPath();moveTo(c.x+d,c.y);lineTo(c.x-d*.7f,c.y-8);lineTo(c.x-d*.7f,c.y+8);closePath();fillColor(hex(ho?0xFFB45A:CREAM));fill();}
   else{float fs=c.t==TABB?14.5f:c.p==pInst?20:c.s<.8f?13:15;txt(c.t==TABB||c.p==pInst?fb:ft,c.x,c.y+1,c.t==TABB||c.p==pInst?fs*.84f:fs,c.lab,on?hex(0x2A0E00):hex(ho?0xFFFFFF:CREAM,ho?1:.88f));}break;}
  case RNDB:{bool on=v[c.p]>.5f;spr(on?G_ROUND1:G_ROUND0,c.x,c.y,c.s);if(on){beginPath();circle(c.x,c.y,110);fillPaint(radialGradient(c.x,c.y,58,110,hex(0xFF4020,.28f),hex(0xFF4020,0)));fill();}beginPath();if(on)roundedRect(c.x-15,c.y-24,30,30,3);else{moveTo(c.x-12,c.y-26);lineTo(c.x+18,c.y-7);lineTo(c.x-12,c.y+12);closePath();}fillColor(on?hex(0x3A0500):hex(CREAM));fill();txt(ft,c.x,c.y+33,14,on?"STOP":"SUONA",on?hex(0x3A0500):hex(CREAM));break;}
  }}
 void bar(float x,float y,float w,float h,int n,float f,bool ctr=false){float d=w/n;for(int i=0;i<n;i++){bool on=ctr?abs(i-(int)lroundf(f*(n-1)))<1:f*n>i+.25f;beginPath();rect(x+i*d,y,d-2,h);fillColor(hex(INK,on?.92f:.13f));fill();}}
 void grid(float x,float y,float w,float h){beginPath();for(float a=x;a<x+w;a+=3)rect(a,y,.7f,h);for(float b=y;b<y+h;b+=3)rect(x,b,w,.7f);fillColor(hex(0xFFC070,.17f));fill();}
 void panelLcd(float x,float y,float w,float h){beginPath();roundedRect(x,y,w,h,7);fillPaint(radialGradient(x+w*.5f,y+h*.42f,h*.2f,w*.62f,hex(0xFFA23A),hex(0xF0700E)));fill();}
 void glass(float x,float y,float w,float h){grid(x,y,w,h);beginPath();roundedRect(x,y,w,h,7);fillPaint(boxGradient(x+3,y+6,w-6,h-6,9,16,hex(0x3A1200,0),hex(0x3A1200,.62f)));fill();beginPath();moveTo(x,y);lineTo(x+w*.42f,y);lineTo(x+w*.30f,y+h);lineTo(x,y+h);closePath();fillPaint(linearGradient(x,y,x+w*.3f,y+h,hex(0xFFFFFF,.13f),hex(0xFFFFFF,.02f)));fill();}
 void lcd(){const float x=291,y=21,w=558,h=128;panelLcd(x,y,w,h);char b[96];const C ink=hex(INK);const int L=ALIGN_LEFT|ALIGN_MIDDLE,R=ALIGN_RIGHT|ALIGN_MIDDLE;
  beginPath();rect(x+12,y+30,w-24,1.5f);rect(x+12,y+98,w-24,1.5f);fillColor(hex(INK,.75f));fill();
  if(touch>=0&&touch<kNumIn){const PInfo&q=PI[touch];txt(fl,x+16,y+17,22,up(q.name).c_str(),ink,L);std::string s=val(touch);txt(fd,x+w/2,y+64,52,s.c_str(),ink);if(!q.opt)bar(x+16,y+106,w-32,13,60,(v[touch]-q.mn)/(q.mx-q.mn));else bar(x+16,y+106,w-32,13,q.nopt,q.nopt>1?(v[touch]-q.mn)/(q.mx-q.mn):0,true);glass(x,y,w,h);return;}
  snprintf(b,96,"%02d/%02d  %s%s",preset+1,NPR,catN[PR[preset].cat],edited()?"  *MODIFICATO":"");txt(fl,x+16,y+17,22,b,ink,L);
  bool jam=v[pJam]>.5f;if(jam){int k=(int)v[oKey];snprintf(b,96,"%s %s  %s",NN[k%12],k>11?"MIN":"MAG",up(oStyle[(int)v[pStyle]]).c_str());txt(fl,x+w-16,y+17,22,b,ink,R);}else txt(fl,x+w-16,y+17,22,v[pInst]>.5f?up(oInst[(int)v[pInst]]).c_str():up(oAmp[(int)v[pAmp]]).c_str(),ink,R);
  txt(fd,x+w/2,y+53,40,PR[preset].name,ink);
  const char*hi=PR[preset].hint;if(jam&&v[oSolo]>.25f)hi="IL SOLISTA STA SUONANDO";else if(jam&&(int)v[pSoloMode]==1&&v[oNote]>1)hi="TI ASCOLTO...";txt(fl,x+w/2,y+84,21,hi,ink);
  float m=v[oNote];int mi=(int)lroundf(m);if(m>1){snprintf(b,96,"%s%d",NN[mi%12],mi/12-1);txt(fd,x+42,y+114,25,b,ink);}else txt(fl,x+42,y+114,21,"---",ink);bar(x+82,y+107,210,13,21,m>1?.5f+(m-mi):-9,true);beginPath();moveTo(x+186,y+104);lineTo(x+182,y+100);lineTo(x+190,y+100);closePath();fillColor(ink);fill();
  float lv=v[oLevel]>1e-4f?1+20*log10f(v[oLevel])/54:0;txt(fl,x+330,y+114,21,"LIV",ink);bar(x+356,y+107,186,13,24,lv<0?0:lv>1?1:lv);glass(x,y,w,h);}
 void onNanoDisplay()override{scale(sc(),sc());img(G_TOP,0,0,1200,170);img(G_AMPLI+tab,0,SY,1200,590);
  if(tab==0&&glow>.01f){static const float TX[]={334,446,754,866,182,246,954,1018};for(int i=0;i<8;i++){float r=i<4?95:58,cy=SY+(i<4?205:232);beginPath();circle(TX[i],cy,r);fillPaint(radialGradient(TX[i],cy,4,r,hex(0xFF8A30,.62f*glow),hex(0xFF5A10,0)));fill();}}
  if(tab==1){static const char*PN[]={"VELLUTO","TARTINA","BAU-WAH","GIOSTRA","ECO A NASTRO","CATTEDRALE"};static const char*PD[]={"compressore","overdrive","auto-wah","modulazione","delay","riverbero"};for(int i=0;i<6;i++){float x=115+i*194;uint32_t c=i==0?0x2A2014:CREAM;txt(fb,x,SY+320,i==4?15:17,PN[i],hex(c));txt(ft,x,SY+338,13,PD[i],hex(c,.8f));}}
  if(tab==2){txt(ft,92,SY+58,15,"LA TUA CHITARRA SUONA COME",hex(GOLD),ALIGN_LEFT|ALIGN_MIDDLE,1);txt(ft,626,SY+336,15,"SECONDA VOCE",hex(GOLD),ALIGN_LEFT|ALIGN_MIDDLE,1);}
  if(tab==3){txt(ft,252,SY+58,15,"LA BAND SUONA",hex(GOLD),ALIGN_LEFT|ALIGN_MIDDLE,1);txt(ft,644,SY+302,15,"IL SOLISTA",hex(GOLD),ALIGN_LEFT|ALIGN_MIDDLE,1);int st=(int)v[pStyle],ns=st==1?12:st==4?14:16,be=st==1?3:4;float d=680.f/ns;for(int i=0;i<ns;i++){bool on=v[pJam]>.5f&&(int)v[oStep]==i;led(260+d*(i+.5f),SY+240,on,i%be==0?0xFF3B14:0xFF9A28,i%be==0?7.5f:5.5f);}}
  for(size_t i=0;i<K.size();i++)if(K[i].tab<0||K[i].tab==tab)if(K[i].t!=LCDZ)ctl(i);lcd();
  if(list){beginPath();rect(0,SY,1200,590);fillColor(hex(0x0A0706,.88f));fill();panelLcd(24,SY+10,1152,568);for(int c=0;c<4;c++){txt(fd,54+(c>2?2:c)*374,c==3?SY+320:SY+40,28,catN[c],hex(INK),ALIGN_LEFT|ALIGN_MIDDLE);}
   for(int i=0;i<NPR;i++){float x,y;cell(i,x,y);bool on=i==preset;if(on){beginPath();rect(x,y,364,34);fillColor(hex(INK,.93f));fill();}txt(fd,x+10,y+11.5f,22,PR[i].name,hex(on?ORANGE:INK),ALIGN_LEFT|ALIGN_MIDDLE);txt(fl,x+10,y+26.5f,16.5f,PR[i].hint,hex(on?ORANGE:INK,.9f),ALIGN_LEFT|ALIGN_MIDDLE);}glass(24,SY+10,1152,568);}
 }
};
UI*createUI(){return new TarafUI();}
END_NAMESPACE_DISTRHO
