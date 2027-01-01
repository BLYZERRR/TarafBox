// Herta: parametri (comuni) e preset (per prodotto)
#pragma once
 #define L(it,ro) it
 static const int AMP0=0,NAMP=10;
enum P { pInput, pWarm, pOut, pGate, pTuner,
 pCompOn, pComp, pBoostOn, pBoost, pDrvOn, pDrvType, pDrive, pTone, pLevel,
 pModOn, pMod, pRate, pDepth, pDlyOn, pDelay, pTime, pFeedback, pRevOn, pRevType, pReverb, pSize, pShim,
 pAmp, pGain, pBright, pBass, pMid, pTreble, pPres, pDouble,
 pCab, pCabOn, pMic, pRoom, pLoCut, pHiCut, pSrc, kNumIn,
 oLevel = kNumIn, oNote, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oAmp[]={"Limpido","Perla","Campana","Ambra","Cristallo","Velluto","Fumo","Rubino","Tuono","Acciaio"};
static const char* const oDrv[]={"Verde","Blu","Oro"};
static const char* const oMod[]={"Chorus","Vibe","Phaser","Tremolo","Flanger"};
static const char* const oRev[]={"Molla","Piatto","Sala"};
static const char* const oCab[]={"1x12","2x12","4x12","Britannica","Moderna","Tua IR"};
static const char* const oSrc[]={"Chitarra","Pedaliera"};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input","Ingresso",-24,24,0,0,0,"dB"},KN("warm","Calore",.25f),{"out","Uscita",-24,12,0,0,0,"dB"},KN("gate","Gate",.12f),SW("tuner","Accordatore (muto)",0),
 SW("compon","Compressore attivo",0),KN("comp","Compressione",.4f),SW("booston","Boost attivo",0),KN("boost","Boost",.4f),
 SW("drvon","Overdrive attivo",0),{"drvtype","Tipo overdrive",0,2,0,oDrv,3,""},KN("drive","Drive",.35f),KN("tone","Tono",.5f),KN("level","Livello drive",.5f),
 SW("modon","Modulazione attiva",0),{"mod","Modulazione",0,4,0,oMod,5,""},KN("rate","Velocità",.3f),KN("depth","Intensità",.4f),
 SW("dlyon","Delay attivo",0),KN("delay","Mix delay",.3f),{"time","Tempo delay",40,1000,380,0,0,"ms"},{"feedback","Ripetizioni",0,.9f,.35f,0,0,""},
 SW("revon","Riverbero attivo",1),{"revtype","Tipo riverbero",0,2,1,oRev,3,""},KN("reverb","Mix riverbero",.2f),KN("size","Ambiente",.45f),KN("shimmer","Shimmer",0),
 {"amp","Ampli",0,NAMP-1,0,oAmp,NAMP,""},KN("gain","Gain",.4f),SW("bright","Brillante",0),KN("bass","Bassi",.5f),KN("mid","Medi",.5f),KN("treble","Alti",.5f),KN("pres","Presenza",.5f),SW("double","Doppia",0),
 {"cab","Cassa",0,5,0,oCab,6,""},SW("cabon","Cassa attiva",1),KN("mic","Posizione microfono",.3f),KN("room","Stanza",.12f),{"locut","Taglio bassi",20,300,75,0,0,"Hz"},{"hicut","Taglio alti",3000,16000,12000,0,0,"Hz"},
 {"src","Sorgente",0,1,0,oSrc,2,""},
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""}};
struct KV{int p;float v;};
struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define A(a,g,b,m,t,p) {pAmp,a},{pGain,g},{pBass,b},{pMid,m},{pTreble,t},{pPres,p}
#define RV(ty,mx,sz) {pRevType,ty},{pReverb,mx},{pSize,sz}
#define DL(mx,t,fb) {pDelay,mx},{pTime,t},{pFeedback,fb}
#define MD(ty,r,d) {pMod,ty},{pRate,r},{pDepth,d}
#define OD(ty,d,t,l) {pDrvType,ty},{pDrive,d},{pTone,t},{pLevel,l}
 #include "presets_herta.hpp"
#undef A
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++){float x=q->v;switch(q->p){case pMod:v[pModOn]=1;break;case pComp:v[pCompOn]=1;break;case pBoost:v[pBoostOn]=1;break;case pDrive:v[pDrvOn]=1;break;case pDelay:v[pDlyOn]=1;break;}v[q->p]=x;}v[pOut]=TRIM[i];}
// comandi che appartengono al tuo impianto e non al preset
inline bool isRig(int k){return k==pInput||k==pTuner||k==pSrc;}
