// Jam: la band che ti segue - parametri e preset
#pragma once
 #define L(it,ro) it
enum P { pInput, pWarm, pOut, pTuner,
 pListen, pKey, pScale, pProg, pLen,
 pPlay, pStyle, pEnergy, pSwing, pFill,
 pDrOn, pDrVol, pKit, pPunch, pRoomD,
 pBsOn, pBsVol, pBsSnd, pBsMov,
 pKyOn, pKyVol, pKySnd, pKyMov,
 pMxOn, pThru, pFollow, pBpm, pRev, kNumIn,
 oLevel = kNumIn, oNote, oGr, oKeyD, oBeat, oChord, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oKey[]={"Do","Do#","Re","Re#","Mi","Fa","Fa#","Sol","Sol#","La","La#","Si"};
static const char* const oScale[]={"Maggiore","Minore"};
static const char* const oProg[]={"1-5-6-4","6-4-1-5","1-6-4-5","1-4-5-4","1-7-6-7","1-6-3-7","1-4-6-5","1-1-4-5"};
static const char* const oLen[]={"1/2 batt.","1 batt.","2 batt."};
static const char* const oStyle[]={"Pop-Rock","Ballata '80","Arena","Trap","Trap lenta","Indie","Funk","Terzinato"};
static const char* const oKit[]={"Studio","Rock","Digitale"};
static const char* const oBsS[]={"Elettrico","Digitale","808","Analogico"};
static const char* const oKyS[]={"Pianoforte","Rhodes","Archi","Coro","Piano FM","Campane"};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input","Ingresso",-24,24,0,0,0,"dB"},KN("warm","Calore",.2f),{"out","Uscita",-24,12,0,0,0,"dB"},SW("tuner","Muto",0),
 SW("listen","Ascolta la tonalita'",0),{"key","Tonalita'",0,11,9,oKey,12,""},{"scale","Scala",0,1,1,oScale,2,""},{"prog","Accordi",0,7,0,oProg,8,""},{"len","Durata accordo",0,2,1,oLen,3,""},
 SW("play","Suona anche da fermo",0),{"style","Stile",0,7,0,oStyle,8,""},KN("energy","Energia",.5f),KN("swing","Swing",0),KN("fill","Rullate",.5f),
 SW("dron","Batteria",1),KN("drvol","Volume batteria",.6f),{"kit","Kit",0,2,0,oKit,3,""},KN("punch","Punch",.5f),KN("roomd","Sala batteria",.2f),
 SW("bson","Basso",1),KN("bsvol","Volume basso",.6f),{"bssnd","Suono basso",0,3,0,oBsS,4,""},KN("bsmov","Movimento basso",.4f),
 SW("kyon","Tastiere",1),KN("kyvol","Volume tastiere",.5f),{"kysnd","Suono tastiere",0,5,0,oKyS,6,""},KN("kymov","Movimento tastiere",.4f),
 SW("mxon","Spazio attivo",1),KN("thru","Il tuo suono",.7f),KN("follow","Segue la tua forza",.5f),{"bpm","Tempo da fermo",60,180,100,0,0,"BPM"},KN("rev","Riverbero",.25f),
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""},{"o_gr","Gr",0,1,0,0,0,""},{"o_keyd","Tonalita' trovata",-1,23,-1,0,0,""},{"o_beat","Beat",0,64,0,0,0,""},{"o_chord","Accordo",0,47,0,0,0,""}};
struct KV{int p;float v;};struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define ST(s,e,sw,f) {pStyle,s},{pEnergy,e},{pSwing,sw},{pFill,f}
#define AR(p,l) {pProg,p},{pLen,l}
#define DR(v,k,p,r) {pDrVol,v},{pKit,k},{pPunch,p},{pRoomD,r}
#define BS(v,s,m) {pBsVol,v},{pBsSnd,s},{pBsMov,m}
#define KY(v,s,m) {pKyVol,v},{pKySnd,s},{pKyMov,m}
static const char* const catN[]={"POP-ROCK","ANNI '80","TRAP","LIVE"};
static const Preset PR[]={
{"Strofa e Ritornello","batteria vera, basso, piano",0,{ST(0,.5f,0,.5f),AR(0,1),DR(.6f,0,.55f,.2f),BS(.6f,0,.4f),KY(.45f,0,.4f),{pBpm,104},END}},
{"Chitarra e Voce","leggera, lascia spazio",0,{ST(5,.3f,.1f,.3f),AR(2,1),DR(.5f,0,.4f,.25f),BS(.55f,0,.25f),KY(.4f,1,.3f),{pBpm,92},END}},
{"Pop-Rock Solare","diretta, da ritornello",0,{ST(0,.75f,0,.6f),AR(0,1),DR(.65f,1,.65f,.25f),BS(.62f,0,.6f),KY(.42f,0,.6f),{pBpm,120},END}},
{"Funk","basso che cammina",0,{ST(6,.6f,.15f,.5f),AR(7,1),DR(.6f,0,.65f,.12f),BS(.65f,0,.8f),KY(.42f,1,.7f),{pBpm,106},END}},
{"Ballata da Stadio","lenta, archi e sala grande",1,{ST(1,.45f,0,.6f),AR(2,1),DR(.6f,1,.6f,.6f),BS(.58f,1,.2f),KY(.5f,2,.2f),{pRev,.45f},{pBpm,74},END}},
{"Arena","cassa dritta, coro dietro",1,{ST(2,.8f,0,.7f),AR(4,1),DR(.66f,1,.7f,.5f),BS(.62f,3,.6f),KY(.44f,3,.2f),{pRev,.35f},{pBpm,122},END}},
{"Synth Pop","tutto elettronico e lucido",1,{ST(2,.6f,0,.4f),AR(1,1),DR(.6f,2,.6f,.35f),BS(.62f,1,.8f),KY(.46f,2,.3f),{pBpm,112},END}},
{"Vento del Cambio","piano digitale, entra piano",1,{ST(1,.3f,0,.4f),AR(3,1),DR(.52f,1,.5f,.5f),BS(.55f,0,.2f),KY(.5f,4,.4f),{pRev,.45f},{pBpm,76},END}},
{"Trap Melodica","808, campane, hi-hat fitti",2,{ST(3,.55f,0,.5f),AR(5,1),DR(.6f,2,.6f,.05f),BS(.68f,2,.4f),KY(.44f,5,.5f),{pBpm,142},END}},
{"Trap Scura","lenta, piano minore",2,{ST(4,.4f,0,.4f),AR(5,2),DR(.58f,2,.55f,.1f),BS(.7f,2,.2f),KY(.46f,0,.35f),{pRev,.35f},{pBpm,130},END}},
{"Emo Trap","chitarra davanti, 808 sotto",2,{ST(3,.45f,0,.4f),AR(1,1),DR(.6f,2,.6f,.08f),BS(.68f,2,.3f),KY(.3f,2,.1f),{pBpm,150},END}},
{"Jam Blues","terzinata, ti segue",3,{ST(7,.45f,0,.5f),AR(7,2),DR(.58f,0,.5f,.25f),BS(.62f,0,.7f),KY(.4f,1,.5f),{pFollow,.8f},{pBpm,84},END}},
{"Power Trio","solo basso e batteria",3,{ST(0,.8f,0,.8f),AR(3,1),DR(.66f,1,.7f,.3f),BS(.68f,0,.6f),KY(0,0,0),{pKyOn,0},{pFollow,.8f},{pBpm,126},END}},
{"Tappeto","solo accordi, per provare melodie",3,{ST(5,.3f,0,0),AR(0,2),{pDrOn,0},{pBsOn,0},KY(.6f,2,.1f),{pRev,.45f},{pBpm,90},END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++)v[q->p]=q->v;}
inline bool isRig(int k){return k==pInput||k==pTuner||k==pKey||k==pScale||k==pPlay||k==pListen||k==pThru;}
