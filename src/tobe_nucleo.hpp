// GENERATO da tobe_params.hpp per Jam
#pragma once
namespace bt{
// Mix batteria: parametri e preset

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

#undef KN
#undef SW
}
