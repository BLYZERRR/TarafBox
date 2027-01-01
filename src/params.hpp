// Herta: parametri (comuni) e preset (per prodotto)
#pragma once
#include "testi.hpp"
 static const int AMP0=0,NAMP=10;
enum P { pInput, pWarm, pOut, pGate, pTuner,
 pCompOn, pComp, pBoostOn, pBoost, pDrvOn, pDrvType, pDrive, pTone, pLevel,
 pModOn, pMod, pRate, pDepth, pDlyOn, pDelay, pTime, pFeedback, pRevOn, pRevType, pReverb, pSize, pShim,
 pAmp, pGain, pBright, pBass, pMid, pTreble, pPres, pDouble,
 pCab, pCabOn, pMic, pRoom, pLoCut, pHiCut, pSrc,
 pMicT, pDist, pMicV, pBOn, pBT, pBMic, pBDist, pBV, kNumIn,
 oLevel = kNumIn, oNote, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oAmp[]={"Limpido","Perla","Campana","Ambra","Cristallo","Velluto","Fumo","Rubino","Tuono","Acciaio"};
static const char* const oAmpD[]={"pulito cristallino","pulito caldo e rotondo","squillante, britannico","bordo di rottura, blues","crunch britannico","solista boutique","crunch fumoso","solista saturo","rock anni '80","moderno, serrato"};
static const char* const oDrv[]={L("Verde","Verde"),L("Blu","Albastru"),L("Oro","Auriu")};
static const char* const oMod[]={"Chorus","Vibe","Phaser","Tremolo","Flanger"};
static const char* const oRev[]={L("Molla","Arc"),L("Piatto","Placă"),L("Sala","Sală")};
static const char* const oMicT[]={L("Dinamico 57","Dinamic 57"),L("Dinamico 421","Dinamic 421"),"Ribbon 121","Condenser 87"};
static const char* const oCab[]={"1x12 Combo","2x12 Vintage","4x12 Vintage",L("4x12 Britannica","4x12 Britanică"),L("4x12 Moderna","4x12 Modernă"),L("Tua IR","IR-ul tău"),L("Acustica","Acustică")};
static const char* const oSrc[]={L("Chitarra","Chitară"),L("Pedaliera","Pedalieră")};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input",L("Ingresso","Intrare"),-24,24,0,0,0,"dB"},KN("warm",L("Calore","Căldură"),.25f),{"out",L("Uscita","Ieșire"),-24,12,0,0,0,"dB"},KN("gate","Gate",.12f),SW("tuner",L("Accordatore (muto)","Acordor (mut)"),0),
 SW("compon",L("Compressore attivo","Compresor activ"),0),KN("comp",L("Compressione","Compresie"),.4f),SW("booston",L("Boost attivo","Boost activ"),0),KN("boost","Boost",.4f),
 SW("drvon",L("Overdrive attivo","Overdrive activ"),0),{"drvtype",L("Tipo overdrive","Tip overdrive"),0,2,0,oDrv,3,""},KN("drive","Drive",.35f),KN("tone",L("Tono","Ton"),.5f),KN("level",L("Livello drive","Nivel drive"),.5f),
 SW("modon",L("Modulazione attiva","Modulație activă"),0),{"mod",L("Modulazione","Modulație"),0,4,0,oMod,5,""},KN("rate",L("Velocità","Viteză"),.3f),KN("depth",L("Intensità","Intensitate"),.4f),
 SW("dlyon",L("Delay attivo","Delay activ"),0),KN("delay",L("Mix delay","Mix delay"),.3f),{"time",L("Tempo delay","Timp delay"),40,1000,380,0,0,"ms"},{"feedback",L("Ripetizioni","Repetări"),0,.9f,.35f,0,0,""},
 SW("revon",L("Riverbero attivo","Reverb activ"),1),{"revtype",L("Tipo riverbero","Tip reverb"),0,2,1,oRev,3,""},KN("reverb",L("Mix riverbero","Mix reverb"),.2f),KN("size",L("Ambiente","Spațiu"),.45f),KN("shimmer","Shimmer",0),
 {"amp",L("Ampli","Amplificator"),0,NAMP-1,0,oAmp,NAMP,""},KN("gain","Gain",.4f),SW("bright",L("Brillante","Strălucire"),0),KN("bass",L("Bassi","Joase"),.5f),KN("mid",L("Medi","Medii"),.5f),KN("treble",L("Alti","Înalte"),.5f),KN("pres",L("Presenza","Prezență"),.5f),SW("double",L("Doppia","Dublare"),0),
 {"cab",L("Cassa","Boxă"),0,6,0,oCab,7,""},SW("cabon",L("Cassa attiva","Boxă activă"),1),KN("mic",L("Posizione A","Poziție A"),.3f),KN("room",L("Stanza","Cameră"),.12f),{"locut",L("Taglio bassi","Taie joase"),20,300,75,0,0,"Hz"},{"hicut",L("Taglio alti","Taie înalte"),3000,16000,12000,0,0,"Hz"},
 {"src",L("Sorgente","Sursă"),0,1,0,oSrc,2,""},
 {"mict",L("Microfono A","Microfon A"),0,3,0,oMicT,4,""},KN("dist",L("Distanza A","Distanță A"),.1f),KN("micv",L("Volume A","Volum A"),1),SW("bon",L("Microfono B attivo","Microfon B activ"),0),{"bt",L("Microfono B","Microfon B"),0,3,2,oMicT,4,""},KN("bmic",L("Posizione B","Poziție B"),.5f),KN("bdist",L("Distanza B","Distanță B"),.1f),KN("bv",L("Volume B","Volum B"),.8f),
 {"o_level",L("Livello","Nivel"),0,1,0,0,0,""},{"o_note",L("Nota","Notă"),0,127,0,0,0,""}};
struct KV{int p;float v;};
struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define A(a,g,b,m,t,p) {pAmp,a},{pGain,g},{pBass,b},{pMid,m},{pTreble,t},{pPres,p}
#define RV(ty,mx,sz) {pRevType,ty},{pReverb,mx},{pSize,sz}
#define MB(ty,pos,ds,vol) {pBOn,1},{pBT,ty},{pBMic,pos},{pBDist,ds},{pBV,vol}
#define DL(mx,t,fb) {pDelay,mx},{pTime,t},{pFeedback,fb}
#define MD(ty,r,d) {pMod,ty},{pRate,r},{pDepth,d}
#define OD(ty,d,t,l) {pDrvType,ty},{pDrive,d},{pTone,t},{pLevel,l}
 #include "presets_herta.hpp"
#undef A
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++){float x=q->v;switch(q->p){case pMod:v[pModOn]=1;break;case pComp:v[pCompOn]=1;break;case pBoost:v[pBoostOn]=1;break;case pDrive:v[pDrvOn]=1;break;case pDelay:v[pDlyOn]=1;break;}v[q->p]=x;}v[pOut]=TRIM[i];}
// comandi che appartengono al tuo impianto e non al preset
inline bool isRig(int k){return k==pInput||k==pTuner||k==pSrc;}
