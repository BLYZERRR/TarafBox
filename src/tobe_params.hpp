// Mix batteria: parametri e preset
#pragma once
#include "testi.hpp"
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
struct KV{int p;float v;};struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define TR(a,b) {pAtk,a},{pBodyT,b}
#define EQ(l,m,s,a) {pLow,l},{pMud,m},{pSnap,s},{pAir,a}
#define CP(c,p,m) {pComp,c},{pPunch,p},{pCmix,m}
#define CH(s,c,l) {pSat,s},{pClip,c},{pLofi,l}
#define RV(t,r,s) {pRType,t},{pRev,r},{pSize,s}
static const char* const catN[]={"POP-ROCK",L("ANNI '80","ANII '80"),"TRAP","LO-FI"};
static const Preset PR[]={
{L("Pronta per il Mix","Gata de Mix"),L("equilibrio e impatto","echilibru și impact"),0,{TR(.62f,.5f),EQ(.58f,.38f,.6f,.58f),CP(.42f,.6f,.6f),CH(.2f,.25f,0),RV(0,.08f,.3f),END}},
{L("Rock Dritto","Rock Direct"),L("rullante davanti","premierul în față"),0,{TR(.68f,.55f),EQ(.56f,.34f,.7f,.58f),CP(.55f,.7f,.7f),CH(.35f,.35f,0),RV(0,.14f,.4f),END}},
{L("Ritornello Largo","Refren Larg"),L("stanza aperta","cameră deschisă"),0,{TR(.6f,.62f),EQ(.58f,.36f,.64f,.66f),CP(.5f,.6f,.6f),CH(.25f,.35f,0),RV(1,.2f,.55f),END}},
{L("Colpo Secco","Lovitură Uscată"),L("stretta e vicina","strânsă și aproape"),0,{{pTail,.45f},TR(.75f,.25f),EQ(.56f,.32f,.66f,.55f),CP(.4f,.75f,.5f),CH(.2f,.3f,0),{pSpcOn,0},END}},
{L("Ballata","Baladă"),L("morbida, spazzole o bacchette","moale, pentru piese lente"),0,{TR(.48f,.58f),EQ(.55f,.42f,.52f,.6f),CP(.3f,.4f,.5f),CH(.1f,.1f,0),RV(1,.18f,.6f),{pWarm,.35f},END}},
{L("Stadio '84","Stadion '84"),L("riverbero che si chiude di colpo","reverb tăiat brusc"),1,{TR(.68f,.6f),EQ(.6f,.34f,.7f,.58f),CP(.55f,.7f,.7f),CH(.3f,.35f,0),RV(2,.5f,.7f),END}},
{L("Power Ballad","Baladă Power"),L("rullante enorme, tempo lento","premier uriaș, tempo lent"),1,{TR(.6f,.7f),EQ(.58f,.38f,.66f,.6f),CP(.5f,.6f,.65f),CH(.25f,.3f,0),RV(2,.38f,1),{pWarm,.3f},END}},
{L("Synth Pop","Synth Pop"),L("batteria elettronica lucida","tobe electronice lucioase"),1,{TR(.66f,.45f),EQ(.58f,.36f,.62f,.68f),CP(.4f,.6f,.6f),CH(.15f,.3f,0),RV(2,.24f,.4f),END}},
{L("Trap Moderna","Trap Modern"),L("cassa piena, hi-hat nitidi","tobă plină, hi-hat clar"),2,{TR(.66f,.48f),EQ(.68f,.3f,.6f,.66f),CP(.4f,.7f,.55f),CH(.3f,.55f,0),{pSpcOn,0},END}},
{"Drill",L("scattante, bassi controllati","rapid, joase controlate"),2,{{pTail,.25f},TR(.72f,.4f),EQ(.62f,.3f,.66f,.62f),CP(.45f,.7f,.6f),CH(.35f,.55f,0),{pSpcOn,0},END}},
{"Rage",L("al limite, tutto saturo","la limită, saturat"),2,{TR(.64f,.6f),EQ(.66f,.34f,.64f,.6f),CP(.7f,.6f,.8f),CH(.7f,.85f,0),{pSpcOn,0},END}},
{"Plugg",L("leggera e rotonda","ușor și rotund"),2,{TR(.56f,.5f),EQ(.62f,.38f,.52f,.6f),CP(.3f,.5f,.5f),CH(.15f,.3f,.1f),RV(1,.14f,.5f),END}},
{L("Vinile","Vinil"),L("campionata da un disco","ca de pe un disc"),3,{TR(.45f,.55f),EQ(.56f,.52f,.5f,.3f),CP(.55f,.4f,.8f),CH(.4f,.25f,.45f),RV(0,.1f,.3f),{pWarm,.7f},END}},
{L("Nastro","Bandă"),L("calda, angoli tondi","caldă, colțuri rotunde"),3,{TR(.42f,.58f),EQ(.58f,.48f,.5f,.42f),CP(.5f,.35f,.8f),CH(.5f,.2f,.15f),RV(0,.12f,.35f),{pWarm,1},END}},
{L("Cassetta Rotta","Casetă Stricată"),L("sgranata","granulată"),3,{TR(.5f,.5f),EQ(.5f,.55f,.55f,.25f),CP(.7f,.4f,.9f),CH(.6f,.4f,.8f),RV(0,.14f,.3f),{pWarm,.6f},END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
#include "trim_tobe.hpp"
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;v[pOut]=TRIM[i];for(const KV*q=PR[i].kv;q->p>=0;q++)v[q->p]=q->v;}
inline bool isRig(int k){return k==pInput||k==pTuner;}
