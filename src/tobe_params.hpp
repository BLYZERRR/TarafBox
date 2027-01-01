// Mix batteria: parametri e preset
#pragma once
 #define L(it,ro) it
enum P { pInput, pWarm, pOut, pTuner,
 pClnOn, pLoCut, pTail,
 pTrOn, pAtk, pBodyT,
 pEqOn, pLow, pMud, pSnap, pAir,
 pCmpOn, pComp, pPunch, pCmix,
 pChOn, pSat, pClip, pLofi,
 pSpcOn, pRev, pSize, pRType, kNumIn,
 oLevel = kNumIn, oNote, oGr, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const char* const oRT[]={"Stanza","Piatto","Gated"};
static const PInfo PI[kNumAll]={
 {"input","Ingresso",-24,24,0,0,0,"dB"},KN("warm","Calore",.15f),{"out","Uscita",-24,12,0,0,0,"dB"},SW("tuner","Muto",0),
 SW("clnon","Pulizia attiva",1),{"locut","Taglio bassi",20,200,28,0,0,"Hz"},KN("tail","Asciuga",0),
 SW("tron","Transienti attivi",1),KN("atk","Attacco",.6f),KN("bodyt","Coda",.5f),
 SW("eqon","Tono attivo",1),KN("low","Cassa",.55f),KN("mud","Medio-bassi",.42f),KN("snap","Rullante",.58f),KN("air","Piatti",.55f),
 SW("cmpon","Compressore attivo",1),KN("comp","Compressione",.4f),KN("punch","Punch",.6f),KN("cmix","Mix",.6f),
 SW("chon","Carattere attivo",1),KN("sat","Saturazione",.2f),KN("clip","Volume percepito",.2f),KN("lofi","Lo-Fi",0),
 SW("spcon","Spazio attivo",1),KN("rev","Riverbero",.1f),KN("size","Ambiente",.35f),{"rtype","Tipo",0,2,0,oRT,3,""},
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""},{"o_gr","Gr",0,1,0,0,0,""}};
struct KV{int p;float v;};struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define TR(a,b) {pAtk,a},{pBodyT,b}
#define EQ(l,m,s,a) {pLow,l},{pMud,m},{pSnap,s},{pAir,a}
#define CP(c,p,m) {pComp,c},{pPunch,p},{pCmix,m}
#define CH(s,c,l) {pSat,s},{pClip,c},{pLofi,l}
#define RV(t,r,s) {pRType,t},{pRev,r},{pSize,s}
static const char* const catN[]={"POP-ROCK","ANNI '80","TRAP","LO-FI"};
static const Preset PR[]={
{"Pronta per il Mix","equilibrio e impatto",0,{TR(.62f,.5f),EQ(.58f,.38f,.6f,.58f),CP(.42f,.6f,.6f),CH(.2f,.25f,0),RV(0,.08f,.3f),END}},
{"Rock Dritto","rullante davanti",0,{TR(.68f,.55f),EQ(.56f,.34f,.7f,.58f),CP(.55f,.7f,.7f),CH(.35f,.35f,0),RV(0,.14f,.4f),END}},
{"Ritornello Largo","stanza aperta",0,{TR(.6f,.62f),EQ(.58f,.36f,.64f,.66f),CP(.5f,.6f,.6f),CH(.25f,.35f,0),RV(1,.2f,.55f),END}},
{"Colpo Secco","stretta e vicina",0,{{pTail,.45f},TR(.75f,.25f),EQ(.56f,.32f,.66f,.55f),CP(.4f,.75f,.5f),CH(.2f,.3f,0),{pSpcOn,0},END}},
{"Ballata","morbida, spazzole o bacchette",0,{TR(.48f,.58f),EQ(.55f,.42f,.52f,.6f),CP(.3f,.4f,.5f),CH(.1f,.1f,0),RV(1,.18f,.6f),{pWarm,.35f},END}},
{"Stadio '84","riverbero che si chiude di colpo",1,{TR(.68f,.6f),EQ(.6f,.34f,.7f,.58f),CP(.55f,.7f,.7f),CH(.3f,.35f,0),RV(2,.5f,.7f),END}},
{"Power Ballad","rullante enorme, tempo lento",1,{TR(.6f,.7f),EQ(.58f,.38f,.66f,.6f),CP(.5f,.6f,.65f),CH(.25f,.3f,0),RV(2,.38f,1),{pWarm,.3f},END}},
{"Synth Pop","batteria elettronica lucida",1,{TR(.66f,.45f),EQ(.58f,.36f,.62f,.68f),CP(.4f,.6f,.6f),CH(.15f,.3f,0),RV(2,.24f,.4f),END}},
{"Trap Moderna","cassa piena, hi-hat nitidi",2,{TR(.66f,.48f),EQ(.68f,.3f,.6f,.66f),CP(.4f,.7f,.55f),CH(.3f,.55f,0),{pSpcOn,0},END}},
{"Drill","scattante, bassi controllati",2,{{pTail,.25f},TR(.72f,.4f),EQ(.62f,.3f,.66f,.62f),CP(.45f,.7f,.6f),CH(.35f,.55f,0),{pSpcOn,0},END}},
{"Rage","al limite, tutto saturo",2,{TR(.64f,.6f),EQ(.66f,.34f,.64f,.6f),CP(.7f,.6f,.8f),CH(.7f,.85f,0),{pSpcOn,0},END}},
{"Plugg","leggera e rotonda",2,{TR(.56f,.5f),EQ(.62f,.38f,.52f,.6f),CP(.3f,.5f,.5f),CH(.15f,.3f,.1f),RV(1,.14f,.5f),END}},
{"Vinile","campionata da un disco",3,{TR(.45f,.55f),EQ(.56f,.52f,.5f,.3f),CP(.55f,.4f,.8f),CH(.4f,.25f,.45f),RV(0,.1f,.3f),{pWarm,.7f},END}},
{"Nastro","calda, angoli tondi",3,{TR(.42f,.58f),EQ(.58f,.48f,.5f,.42f),CP(.5f,.35f,.8f),CH(.5f,.2f,.15f),RV(0,.12f,.35f),{pWarm,1},END}},
{"Cassetta Rotta","sgranata",3,{TR(.5f,.5f),EQ(.5f,.55f,.55f,.25f),CP(.7f,.4f,.9f),CH(.6f,.4f,.8f),RV(0,.14f,.3f),{pWarm,.6f},END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
#include "trim_tobe.hpp"
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;v[pOut]=TRIM[i];for(const KV*q=PR[i].kv;q->p>=0;q++)v[q->p]=q->v;}
inline bool isRig(int k){return k==pInput||k==pTuner;}
