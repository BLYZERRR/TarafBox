// TarafBox 3 - solo chitarra: parametri e preset
#pragma once
enum P { pInput, pWarm, pOut, pGate, pTuner,
 pCompOn, pComp, pBoostOn, pBoost, pDrvOn, pDrvType, pDrive, pTone, pLevel,
 pModOn, pMod, pRate, pDepth, pDlyOn, pDelay, pTime, pFeedback, pRevOn, pRevType, pReverb, pSize, pShim,
 pAmp, pGain, pBright, pBass, pMid, pTreble, pPres, pDouble,
 pCab, pMic, pRoom, pLoCut, pHiCut, kNumIn,
 oLevel = kNumIn, oNote, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oAmp[]={"Limpido","Ambra","Cristallo","Velluto","Rubino"};
static const char* const oDrv[]={"Verde","Blu","Oro"};
static const char* const oMod[]={"Chorus","Vibe","Phaser","Tremolo","Flanger"};
static const char* const oRev[]={"Molla","Piatto","Sala"};
static const char* const oCab[]={"1x12","2x12","4x12"};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input","Ingresso",-12,24,0,0,0,"dB"},KN("warm","Calore",.3f),{"out","Uscita",-24,12,0,0,0,"dB"},KN("gate","Gate",.15f),SW("tuner","Accordatore (muto)",0),
 SW("compon","Compressore attivo",0),KN("comp","Compressione",.4f),SW("booston","Boost attivo",0),KN("boost","Boost",.4f),
 SW("drvon","Overdrive attivo",0),{"drvtype","Tipo overdrive",0,2,0,oDrv,3,""},KN("drive","Drive",.35f),KN("tone","Tono",.5f),KN("level","Livello drive",.5f),
 SW("modon","Modulazione attiva",0),{"mod","Modulazione",0,4,0,oMod,5,""},KN("rate","Velocità",.3f),KN("depth","Intensità",.4f),
 SW("dlyon","Delay attivo",0),KN("delay","Mix delay",.3f),{"time","Tempo delay",40,1000,380,0,0,"ms"},{"feedback","Ripetizioni",0,.9f,.35f,0,0,""},
 SW("revon","Riverbero attivo",1),{"revtype","Tipo riverbero",0,2,1,oRev,3,""},KN("reverb","Mix riverbero",.2f),KN("size","Ambiente",.45f),KN("shimmer","Shimmer",0),
 {"amp","Ampli",0,4,1,oAmp,5,""},KN("gain","Gain",.4f),SW("bright","Brillante",0),KN("bass","Bassi",.5f),KN("mid","Medi",.5f),KN("treble","Alti",.5f),KN("pres","Presenza",.5f),SW("double","Doppia",0),
 {"cab","Cassa",0,2,0,oCab,3,""},KN("mic","Posizione microfono",.3f),KN("room","Stanza",.15f),{"locut","Taglio bassi",20,300,75,0,0,"Hz"},{"hicut","Taglio alti",3000,16000,12000,0,0,"Hz"},
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""}};
struct KV{int p;float v;};
struct Preset{const char*name,*hint;int cat;KV kv[32];};
static const char* const catN[]={"PULITI","BLUES","ROCK","ATMOSFERE"};
#define END {-1,0}
#define A(a,g,b,m,t,p) {pAmp,a},{pGain,g},{pBass,b},{pMid,m},{pTreble,t},{pPres,p}
#define RV(ty,mx,sz) {pRevType,ty},{pReverb,mx},{pSize,sz}
#define DL(mx,t,fb) {pDelay,mx},{pTime,t},{pFeedback,fb}
#define MD(ty,r,d) {pMod,ty},{pRate,r},{pDepth,d}
#define OD(ty,d,t,l) {pDrvType,ty},{pDrive,d},{pTone,t},{pLevel,l}
static const Preset PR[]={
{"Gravità Zero","pulito che si apre col tocco",0,{A(1,.42f,.55f,.52f,.46f,.45f),{pComp,.32f},RV(0,.24f,.4f),{pWarm,.4f},{pCab,1},{pMic,.35f},END}},
{"Neon a Mezzanotte","fingerstyle nitido e arioso",0,{A(0,.40f,.52f,.44f,.56f,.52f),{pComp,.52f},{pBright,1},RV(1,.16f,.35f),{pCab,0},{pMic,.2f},{pWarm,.2f},END}},
{"Ballo Lento","pulito largo e dolce per ballate",0,{A(0,.44f,.56f,.5f,.44f,.42f),{pComp,.42f},MD(0,.12f,.22f),DL(.14f,410,.25f),RV(1,.32f,.62f),{pWarm,.42f},{pDouble,1},END}},
{"Vetro Soffiato","scintillante, perfetto per arpeggi",0,{A(0,.36f,.46f,.45f,.62f,.6f),{pComp,.5f},{pBright,1},DL(.18f,320,.28f),RV(2,.26f,.55f),{pDouble,1},{pCab,1},END}},
{"Manico e Dita","jazz-soul, pickup al manico",0,{A(1,.34f,.56f,.56f,.32f,.28f),{pComp,.45f},RV(1,.18f,.35f),{pWarm,.6f},{pMic,.65f},{pCab,0},END}},
{"Ritmica Funk","secco, compresso, tagliente",0,{A(0,.42f,.38f,.55f,.6f,.58f),{pComp,.72f},{pBright,1},RV(1,.08f,.2f),{pLoCut,110},{pWarm,.15f},{pMic,.2f},END}},
{"Pulito da Studio","neutro, dritto, si siede nel mix",0,{A(0,.42f,.5f,.5f,.5f,.5f),{pComp,.35f},RV(1,.12f,.3f),{pCab,1},END}},
{"Surf d'Inverno","molla che gocciola e tremolo",0,{A(0,.46f,.48f,.48f,.58f,.55f),{pBright,1},MD(3,.42f,.35f),RV(0,.48f,.6f),END}},
{"Country Fuori Stagione","twang rapido, slapback corto",0,{A(2,.24f,.42f,.52f,.58f,.5f),{pComp,.66f},DL(.2f,118,.08f),RV(0,.14f,.3f),{pLoCut,90},END}},
{"Chorus '87","pulito lucido e liquido",0,{A(0,.38f,.48f,.46f,.56f,.55f),{pComp,.5f},MD(0,.3f,.62f),DL(.16f,350,.25f),RV(2,.28f,.6f),{pDouble,1},END}},
{"Texas al Tramonto","shuffle grasso, corde grosse",1,{A(1,.60f,.55f,.60f,.50f,.48f),OD(0,.28f,.5f,.6f),RV(0,.24f,.4f),{pWarm,.45f},{pCab,1},END}},
{"Fiducia Cieca","solo cantabile con boost trasparente",1,{A(1,.62f,.52f,.64f,.46f,.44f),{pBoost,.42f},{pComp,.25f},DL(.14f,380,.25f),RV(1,.24f,.5f),{pWarm,.42f},{pCab,1},END}},
{"Sull'Orlo","piano pulito, forte graffia",1,{A(1,.56f,.52f,.55f,.50f,.48f),RV(0,.18f,.35f),{pWarm,.38f},END}},
{"Tre Pedali Verdi","ampli spinto da un overdrive medio",1,{A(1,.52f,.5f,.58f,.5f,.46f),OD(0,.42f,.46f,.62f),{pBoost,.2f},RV(0,.2f,.38f),{pWarm,.4f},{pCab,1},END}},
{"Lead di Velluto","sustain rotondo da ampli boutique",1,{A(3,.44f,.5f,.62f,.42f,.4f),{pComp,.3f},DL(.18f,420,.3f),RV(1,.24f,.55f),{pWarm,.45f},{pCab,1},{pMic,.4f},END}},
{"Re del Blues","caldo, medi in avanti, vibrato largo",1,{A(1,.58f,.55f,.68f,.40f,.36f),OD(2,.25f,.42f,.55f),RV(1,.2f,.45f),{pWarm,.55f},{pMic,.5f},END}},
{"Club Fumoso","piccolo combo in fondo alla sala",1,{A(1,.54f,.5f,.58f,.44f,.4f),RV(0,.3f,.45f),{pRoom,.45f},{pWarm,.6f},{pCab,0},{pMic,.55f},END}},
{"Slide sul Portico","combo valvolare che ringhia",1,{A(2,.50f,.5f,.62f,.46f,.42f),OD(1,.3f,.45f,.5f),RV(0,.22f,.35f),{pWarm,.5f},{pCab,0},END}},
{"Blu Notte","lead setoso con vibe lento",1,{A(3,.36f,.5f,.58f,.42f,.4f),MD(1,.18f,.45f),DL(.2f,460,.32f),RV(1,.28f,.6f),{pWarm,.45f},END}},
{"Chitarra Parlante","overdrive blu, risponde al tocco",1,{A(1,.5f,.5f,.6f,.48f,.46f),OD(1,.45f,.5f,.6f),{pComp,.2f},RV(1,.18f,.4f),{pWarm,.35f},{pCab,1},END}},
{"Inglese in Collina","crunch brillante da combo britannico",2,{A(2,.52f,.48f,.55f,.52f,.5f),RV(1,.12f,.35f),{pCab,1},{pWarm,.3f},END}},
{"Muro di Mattoni","lead spaziale, sapore anni '70",2,{A(3,.58f,.52f,.6f,.45f,.42f),OD(0,.3f,.45f,.55f),MD(0,.12f,.22f),DL(.32f,440,.38f),RV(2,.32f,.75f),{pCab,2},{pDouble,1},END}},
{"Riff sul Lago","power chord pieni, medio gain",2,{A(2,.70f,.54f,.6f,.46f,.44f),{pBoost,.25f},RV(1,.1f,.3f),{pCab,2},{pWarm,.35f},END}},
{"Vudù Lento","vibe e fuzz gentile",2,{A(1,.68f,.52f,.58f,.48f,.46f),OD(2,.55f,.5f,.6f),MD(1,.34f,.65f),RV(0,.2f,.4f),{pCab,2},{pWarm,.4f},END}},
{"Solista Rubino","lead saturo e fluido",2,{A(4,.55f,.5f,.6f,.46f,.44f),DL(.2f,400,.3f),RV(1,.2f,.5f),{pCab,2},{pGate,.35f},END}},
{"Ritmica Rubino","muro doppio, stretto e grosso",2,{A(4,.42f,.55f,.48f,.5f,.48f),{pDouble,1},{pCab,2},{pGate,.4f},{pLoCut,85},RV(1,.05f,.2f),END}},
{"Stadio di Notte","crunch largo con eco puntato",2,{A(2,.46f,.46f,.55f,.54f,.52f),{pComp,.35f},DL(.38f,357,.4f),RV(2,.24f,.6f),{pDouble,1},{pCab,1},END}},
{"Pioggia Viola","pulito-crunch, chorus e sala",2,{A(1,.52f,.5f,.54f,.5f,.48f),{pComp,.4f},MD(0,.18f,.48f),DL(.2f,480,.3f),RV(2,.4f,.75f),{pDouble,1},END}},
{"Power Trio","riempie da solo, bassi solidi",2,{A(1,.72f,.58f,.6f,.5f,.48f),OD(0,.35f,.5f,.6f),RV(1,.1f,.3f),{pCab,2},{pDouble,1},{pWarm,.4f},END}},
{"Garage","sporco, vicino, senza filtri",2,{A(2,.78f,.5f,.62f,.5f,.46f),OD(1,.5f,.52f,.6f),{pRoom,.35f},{pRevOn,0},{pCab,1},END}},
{"Cattedrale d'Ambra","shimmer: accordi che fioriscono",3,{A(0,.36f,.5f,.48f,.46f,.45f),{pComp,.5f},MD(0,.12f,.3f),DL(.32f,520,.48f),RV(2,.58f,.95f),{pShim,.5f},{pDouble,1},{pWarm,.4f},END}},
{"Nastro Consumato","lo-fi ondeggiante, vecchia cassetta",3,{A(1,.44f,.52f,.58f,.34f,.3f),MD(0,.34f,.9f),DL(.28f,290,.5f),RV(1,.24f,.4f),{pWarm,1},{pHiCut,5200},{pLoCut,120},END}},
{"Oceano","solista infinito, eco e shimmer",3,{A(3,.46f,.5f,.6f,.4f,.38f),{pComp,.45f},DL(.4f,480,.5f),RV(2,.48f,.95f),{pShim,.22f},{pDouble,1},{pWarm,.5f},END}},
{"Aurora","pulito sospeso, phaser lentissimo",3,{A(0,.36f,.48f,.46f,.5f,.48f),{pComp,.5f},MD(2,.1f,.5f),DL(.36f,600,.5f),RV(2,.5f,.85f),{pDouble,1},END}},
{"Vibe Subacqueo","rotante, lento, ipnotico",3,{A(1,.44f,.5f,.52f,.46f,.44f),MD(1,.26f,.8f),RV(0,.3f,.5f),{pWarm,.45f},END}},
{"Notte a Tangeri","tremolo e riverbero scuro",3,{A(1,.5f,.52f,.55f,.4f,.36f),MD(3,.4f,.55f),DL(.26f,460,.42f),RV(0,.42f,.7f),{pWarm,.55f},END}},
{"Eco Puntata","delay ritmico in primo piano",3,{A(0,.42f,.46f,.5f,.54f,.52f),{pComp,.55f},DL(.52f,375,.45f),RV(1,.2f,.5f),{pDouble,1},END}},
{"Vento d'Archi","attacco sfumato in un mare di sala",3,{A(0,.34f,.5f,.5f,.4f,.36f),{pComp,.8f},DL(.45f,700,.6f),RV(2,.75f,1),{pShim,.35f},{pWarm,.45f},{pDouble,1},END}},
{"Radio Lontana","stretta e nostalgica",3,{A(1,.52f,.3f,.72f,.4f,.35f),{pLoCut,280},{pHiCut,3600},{pWarm,.8f},{pRoom,.5f},RV(0,.25f,.5f),END}},
{"Alba","chorus, slapback e tanta aria",3,{A(0,.4f,.46f,.46f,.58f,.6f),{pComp,.5f},{pBright,1},MD(0,.2f,.45f),DL(.24f,240,.3f),RV(2,.38f,.7f),{pDouble,1},END}},
};
#undef A
static const int NPR=sizeof(PR)/sizeof(PR[0]);
#include "trim.hpp"
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++){float x=q->v;switch(q->p){case pMod:v[pModOn]=1;break;case pComp:v[pCompOn]=1;break;case pBoost:v[pBoostOn]=1;break;case pDrive:v[pDrvOn]=1;break;case pDelay:v[pDlyOn]=1;break;}v[q->p]=x;}v[pOut]=TRIM[i];}
