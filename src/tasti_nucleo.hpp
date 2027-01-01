// GENERATO da tasti_params.hpp: serve al motore Jam per usare le tastiere con parametri propri
#pragma once
namespace tk{
// Tastiere e basso digitale: parametri e preset

enum P { pInput, pWarm, pOut, pTuner,
 pWave, pColor, pDet, pSub,
 pCut, pRes, pEnv, pTrk,
 pAtt, pDec, pSus, pRel,
 pLfo, pVib, pWob, pGlide,
 pFxOn, pDrv, pCho, pWid, pBit,
 pSpcOn, pRev, pSize, pDly, pTime, kNumIn,
 oLevel = kNumIn, oNote, oGr, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const char* const oWave[]={"Archi","Quadra","Piano FM","Campana","Organo","Coro","Reese","808"};
static const PInfo PI[kNumAll]={
 {"input","Volume",-24,24,0,0,0,"dB"},KN("warm","Calore",.2f),{"out","Uscita",-24,12,0,0,0,"dB"},SW("tuner","Muto",0),
 {"wave","Suono",0,7,0,oWave,8,""},KN("color","Colore",.4f),KN("det","Detune",.3f),KN("sub","Sub",0),
 KN("cut","Taglio",.7f),KN("res","Risonanza",.1f),KN("env","Inviluppo",.2f),KN("trk","Tocco",.5f),
 KN("att","Attacco",.05f),KN("dec","Discesa",.5f),KN("sus","Tenuta",.7f),KN("rel","Rilascio",.3f),
 KN("lfo","Velocita' LFO",.4f),KN("vib","Vibrato",.05f),KN("wob","Onda sul filtro",0),KN("glide","Scivolo",0),
 SW("fxon","Carattere attivo",1),KN("drv","Drive",0),KN("cho","Chorus",.3f),KN("wid","Larghezza",.5f),KN("bit","Lo-Fi",0),
 SW("spcon","Spazio attivo",1),KN("rev","Riverbero",.25f),KN("size","Ambiente",.5f),KN("dly","Delay",0),{"time","Tempo delay",40,1000,375,0,0,"ms"},
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""},{"o_gr","Gr",0,1,0,0,0,""}};

#undef KN
#undef SW
}
