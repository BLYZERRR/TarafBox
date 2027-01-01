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
static const char* const oWave[]={L("Archi","Corzi"),L("Quadra","Pătrat"),L("Piano FM","Pian FM"),L("Campana","Clopot"),L("Organo","Orgă"),L("Coro","Cor"),"Reese","808"};
static const PInfo PI[kNumAll]={
 {"input",L("Volume","Volum"),-24,24,0,0,0,"dB"},KN("warm",L("Calore","Căldură"),.2f),{"out",L("Uscita","Ieșire"),-24,12,0,0,0,"dB"},SW("tuner",L("Muto","Mut"),0),
 {"wave",L("Suono","Sunet"),0,7,0,oWave,8,""},KN("color",L("Colore","Culoare"),.4f),KN("det",L("Detune","Detune"),.3f),KN("sub","Sub",0),
 KN("cut",L("Taglio","Filtru"),.7f),KN("res",L("Risonanza","Rezonanță"),.1f),KN("env",L("Inviluppo","Anvelopă"),.2f),KN("trk",L("Tocco","Atingere"),.5f),
 KN("att",L("Attacco","Atac"),.05f),KN("dec",L("Discesa","Cădere"),.5f),KN("sus",L("Tenuta","Susținere"),.7f),KN("rel",L("Rilascio","Eliberare"),.3f),
 KN("lfo",L("Velocita' LFO","Viteză LFO"),.4f),KN("vib","Vibrato",.05f),KN("wob",L("Onda sul filtro","Val pe filtru"),0),KN("glide",L("Scivolo","Alunecare"),0),
 SW("fxon",L("Carattere attivo","Caracter activ"),1),KN("drv","Drive",0),KN("cho","Chorus",.3f),KN("wid",L("Larghezza","Lățime"),.5f),KN("bit","Lo-Fi",0),
 SW("spcon",L("Spazio attivo","Spațiu activ"),1),KN("rev",L("Riverbero","Reverb"),.25f),KN("size",L("Ambiente","Mărime"),.5f),KN("dly","Delay",0),{"time",L("Tempo delay","Timp delay"),40,1000,375,0,0,"ms"},
 {"o_level",L("Livello","Nivel"),0,1,0,0,0,""},{"o_note",L("Nota","Notă"),0,127,0,0,0,""},{"o_gr","Gr",0,1,0,0,0,""}};

#undef KN
#undef SW
}
