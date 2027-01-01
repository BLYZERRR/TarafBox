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
static const char* const oRT[]={L("Stanza","Cameră"),L("Piatto","Placă"),"Gated"};
static const PInfo PI[kNumAll]={
 {"input",L("Ingresso","Intrare"),-24,24,0,0,0,"dB"},KN("warm",L("Calore","Căldură"),.15f),{"out",L("Uscita","Ieșire"),-24,12,0,0,0,"dB"},SW("tuner",L("Muto","Mut"),0),
 SW("clnon",L("Pulizia attiva","Curățare activă"),1),{"locut",L("Taglio bassi","Taie joase"),20,200,28,0,0,"Hz"},KN("tail",L("Asciuga","Usucă"),0),
 SW("tron",L("Transienti attivi","Tranzienți activi"),1),KN("atk",L("Attacco","Atac"),.6f),KN("bodyt",L("Coda","Coadă"),.5f),
 SW("eqon",L("Tono attivo","Ton activ"),1),KN("low",L("Cassa","Tobă mare"),.55f),KN("mud",L("Medio-bassi","Medii-joase"),.42f),KN("snap",L("Rullante","Premier"),.58f),KN("air",L("Piatti","Cinele"),.55f),
 SW("cmpon",L("Compressore attivo","Compresor activ"),1),KN("comp",L("Compressione","Compresie"),.4f),KN("punch","Punch",.6f),KN("cmix","Mix",.6f),
 SW("chon",L("Carattere attivo","Caracter activ"),1),KN("sat",L("Saturazione","Saturație"),.2f),KN("clip",L("Volume percepito","Volum perceput"),.2f),KN("lofi","Lo-Fi",0),
 SW("spcon",L("Spazio attivo","Spațiu activ"),1),KN("rev",L("Riverbero","Reverb"),.1f),KN("size",L("Ambiente","Mărime"),.35f),{"rtype",L("Tipo","Tip"),0,2,0,oRT,3,""},
 {"o_level",L("Livello","Nivel"),0,1,0,0,0,""},{"o_note",L("Nota","Notă"),0,127,0,0,0,""},{"o_gr","Gr",0,1,0,0,0,""}};

#undef KN
#undef SW
}
