// Voce: parametri e preset
#pragma once
 #define L(it,ro) it
enum P { pInput, pWarm, pOut, pTuner,
 pTunOn, pAmt, pSpd, pKey, pScale,
 pClnOn, pGate, pDeess, pLoCut,
 pEqOn, pBody, pPres, pAir,
 pCmpOn, pComp, pPunch, pCmix,
 pDblOn, pDbl, pSat, pHarm,
 pSpcOn, pRev, pSize, pDly, pTime, kNumIn,
 oLevel = kNumIn, oNote, oGr, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oKey[]={"Do","Do#","Re","Re#","Mi","Fa","Fa#","Sol","Sol#","La","La#","Si"};
static const char* const oScale[]={"Cromatica","Maggiore","Minore"};
static const char* const oHarm[]={"Off","Terza","Quinta","Ottava su","Ottava giu'"};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input","Ingresso",-24,24,0,0,0,"dB"},KN("warm","Calore",.2f),{"out","Uscita",-24,12,0,0,0,"dB"},SW("tuner","Muto",0),
 SW("tunon","Intonazione attiva",1),KN("amt","Correzione",.5f),KN("spd","Velocita' correzione",.3f),{"key","Tonalita'",0,11,0,oKey,12,""},{"scale","Scala",0,2,0,oScale,3,""},
 SW("clnon","Pulizia attiva",1),KN("gate","Gate",.15f),KN("deess","De-esser",.4f),{"locut","Taglio bassi",20,250,90,0,0,"Hz"},
 SW("eqon","Tono attivo",1),KN("body","Corpo",.5f),KN("pres","Presenza",.6f),KN("air","Aria",.5f),
 SW("cmpon","Compressore attivo",1),KN("comp","Compressione",.45f),KN("punch","Punch",.4f),KN("cmix","Mix",.9f),
 SW("dblon","Doppia attiva",0),KN("dbl","Larghezza",.35f),KN("sat","Saturazione",.15f),{"harm","Armonia",0,4,0,oHarm,5,""},
 SW("spcon","Spazio attivo",1),KN("rev","Riverbero",.2f),KN("size","Ambiente",.45f),KN("dly","Delay",0),{"time","Tempo delay",40,1000,375,0,0,"ms"},
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""},{"o_gr","Riduzione",0,1,0,0,0,""}};
struct KV{int p;float v;};struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define TN(a,s) {pAmt,a},{pSpd,s}
#define EQ(b,p,a) {pBody,b},{pPres,p},{pAir,a}
#define CP(c,p,m) {pComp,c},{pPunch,p},{pCmix,m}
#define RV(r,s) {pRev,r},{pSize,s}
#define DL(d,t) {pDly,d},{pTime,t}
#define DB(w,s) {pDblOn,1},{pDbl,w},{pSat,s}
static const char* const catN[]={"TRAP","ROCK '80","MELODICA","EFFETTI"};
static const Preset PR[]={
{"Trap Lead","intonazione dura, secca e davanti",0,{TN(1,.95f),EQ(.42f,.7f,.72f),CP(.68f,.5f,1),{pSat,.2f},{pDblOn,1},{pDbl,.1f},RV(.12f,.35f),DL(.1f,321),END}},
{"Melodica Scura","autotune morbido, riverbero lungo",0,{TN(.95f,.8f),EQ(.5f,.55f,.5f),CP(.62f,.35f,1),DB(.35f,.1f),RV(.34f,.75f),DL(.16f,428),END}},
{"Ad-lib Larghi","ai lati, con eco",0,{TN(1,.95f),EQ(.3f,.66f,.66f),CP(.7f,.4f,1),DB(.95f,.25f),RV(.28f,.55f),DL(.28f,214),{pLoCut,170},END}},
{"Rage","saturo, schiacciato, in faccia",0,{TN(1,1),EQ(.45f,.78f,.62f),CP(.9f,.6f,1),{pSat,.65f},{pDblOn,1},{pDbl,.2f},RV(.1f,.3f),END}},
{"Strofa Rap","asciutta, ogni parola chiara",0,{TN(.5f,.5f),EQ(.48f,.7f,.58f),CP(.66f,.6f,1),{pSat,.15f},RV(.05f,.2f),END}},
{"Nuvola","shimmer finto, voce che galleggia",0,{TN(.95f,.75f),EQ(.38f,.58f,.8f),CP(.6f,.25f,1),DB(.7f,0),RV(.48f,.9f),DL(.24f,428),END}},
{"Ballata da Stadio","grande sala, aria e calore",1,{TN(.35f,.25f),EQ(.5f,.64f,.58f),CP(.52f,.35f,.95f),RV(.38f,.8f),DL(.14f,430),{pWarm,.35f},END}},
{"Hard Rock","graffio e compressione",1,{TN(.3f,.25f),EQ(.48f,.72f,.5f),CP(.7f,.6f,1),{pSat,.45f},{pDblOn,1},{pDbl,.15f},RV(.18f,.45f),DL(.12f,320),END}},
{"Coro Anni '80","tante voci larghe",1,{TN(.7f,.55f),EQ(.4f,.66f,.64f),CP(.65f,.35f,1),DB(.95f,.15f),{pHarm,2},RV(.34f,.7f),END}},
{"Vento dell'Est","lirica, eco lontana",1,{TN(.35f,.25f),EQ(.54f,.58f,.56f),CP(.5f,.3f,.9f),RV(.34f,.85f),DL(.2f,460),END}},
{"Pop Lucido","pronta per il mix",2,{TN(.65f,.55f),EQ(.43f,.7f,.74f),CP(.62f,.45f,1),DB(.25f,.1f),RV(.15f,.4f),DL(.08f,375),END}},
{"Naturale","solo pulita ed equilibrata",2,{{pTunOn,0},EQ(.5f,.55f,.52f),CP(.35f,.3f,.8f),RV(.1f,.35f),END}},
{"Intima","vicina, calda",2,{TN(.35f,.2f),EQ(.6f,.55f,.64f),CP(.52f,.2f,.95f),RV(.08f,.25f),{pWarm,.35f},END}},
{"Terza Sopra","armonia nella scala scelta",2,{TN(.8f,.6f),EQ(.44f,.62f,.62f),CP(.6f,.35f,1),DB(.4f,.1f),{pHarm,1},{pScale,2},RV(.24f,.5f),END}},
{"Telefono","banda stretta",3,{TN(.4f,.3f),EQ(.1f,.95f,.05f),CP(.8f,.4f,1),{pSat,.6f},{pDblOn,1},{pDbl,0},{pLoCut,250},RV(.05f,.3f),END}},
{"Demone","ottava sotto",3,{TN(.8f,.8f),EQ(.6f,.6f,.45f),CP(.75f,.5f,1),DB(.4f,.45f),{pHarm,4},RV(.24f,.6f),END}},
{"Lancio nel Vuoto","eco infinita a fine frase",3,{TN(.8f,.6f),EQ(.45f,.62f,.6f),CP(.6f,.3f,1),DL(.55f,428),RV(.45f,.95f),END}},
{"Nastro","lo-fi caldo",3,{TN(.5f,.4f),EQ(.6f,.45f,.2f),CP(.6f,.35f,1),{pWarm,1},{pSat,.3f},{pDblOn,1},{pDbl,.15f},RV(.16f,.4f),END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++)v[q->p]=q->v;}
inline bool isRig(int k){return k==pInput||k==pTuner||k==pKey||k==pScale;}
