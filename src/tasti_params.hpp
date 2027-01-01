// Tastiere e basso digitale: parametri e preset
#pragma once
#include "testi.hpp"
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
struct KV{int p;float v;};struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define OS(w,c,d,s) {pWave,w},{pColor,c},{pDet,d},{pSub,s}
#define FL(c,r,e,t) {pCut,c},{pRes,r},{pEnv,e},{pTrk,t}
#define EN(a,d,s,r) {pAtt,a},{pDec,d},{pSus,s},{pRel,r}
#define FX(d,c,w) {pDrv,d},{pCho,c},{pWid,w}
#define RV(r,s) {pRev,r},{pSize,s}
#define DL(d,t) {pDly,d},{pTime,t}
static const char* const catN[]={L("PIANI","PIANE"),L("ARCHI E PAD","CORZI ȘI PAD"),L("LEAD E OTTONI","LEAD ȘI ALĂMURI"),L("BASSI","BAS")};
static const Preset PR[]={
{L("Piano '86","Pian '86"),L("elettrico digitale, ballate","electric digital, balade"),0,{OS(2,.42f,.12f,0),FL(.85f,.05f,.1f,.8f),EN(0,.72f,.12f,.35f),FX(0,.45f,.6f),RV(.26f,.55f),END}},
{L("Vetro e Velluto","Sticlă și Catifea"),L("piano FM piu' pad","pian FM cu pad"),0,{OS(2,.3f,.3f,.15f),FL(.75f,.05f,.1f,.7f),EN(0,.8f,.35f,.5f),FX(0,.6f,.8f),RV(.36f,.7f),END}},
{L("Tasti Scuri","Clape Întunecate"),L("per trap melodica","pentru trap melodic"),0,{OS(2,.18f,.1f,.1f),FL(.45f,.1f,.15f,.6f),EN(0,.62f,.1f,.35f),FX(.1f,.3f,.5f),RV(.34f,.7f),DL(.18f,321),{pWarm,.5f},END}},
{L("Carillon","Cutie Muzicală"),L("campanelli lontani","clopoței de departe"),0,{OS(3,.35f,.08f,0),FL(.8f,0,.1f,.7f),EN(0,.6f,0,.5f),FX(0,.2f,.6f),RV(.42f,.8f),DL(.2f,375),END}},
{L("Campane Trap","Clopote Trap"),L("fredde, con eco","reci, cu ecou"),0,{OS(3,.6f,.05f,0),FL(.65f,.05f,.2f,.6f),EN(0,.48f,0,.4f),FX(0,.15f,.5f),RV(.3f,.6f),DL(.3f,321),{pWarm,.4f},END}},
{L("Organo Caldo","Orgă Caldă"),L("rotante, da chiesetta a rock","de la capelă la rock"),0,{OS(4,.5f,.05f,.2f),FL(.7f,0,0,.2f),EN(.01f,.5f,1,.1f),{pLfo,.62f},{pVib,.14f},FX(.2f,.5f,.7f),RV(.24f,.55f),END}},
{L("Vento Lontano","Vânt Îndepărtat"),L("pad da ballata anni '80","pad de baladă, anii '80"),1,{OS(0,.45f,.45f,.2f),FL(.48f,.05f,.1f,.3f),EN(.45f,.6f,.85f,.6f),FX(0,.7f,.9f),RV(.42f,.85f),END}},
{L("Archi Analogici","Corzi Analogice"),L("orchestra di plastica, bellissima","orchestră de sintetizator"),1,{OS(0,.5f,.55f,0),FL(.62f,.02f,.05f,.3f),EN(.28f,.5f,.9f,.45f),FX(0,.8f,.9f),RV(.34f,.7f),END}},
{L("Coro di Notte","Cor de Noapte"),L("voci finte, emozione vera","voci de sintetizator"),1,{OS(5,.4f,.4f,0),FL(.7f,0,0,.2f),EN(.35f,.5f,.9f,.55f),{pVib,.12f},FX(0,.6f,.9f),RV(.46f,.9f),END}},
{L("Galassia","Galaxie"),L("lento, si apre da solo","lent, se deschide singur"),1,{OS(0,.6f,.6f,.3f),FL(.32f,.25f,.35f,.2f),EN(.6f,.9f,.8f,.75f),{pLfo,.12f},{pWob,.35f},FX(0,.6f,1),RV(.5f,1),END}},
{L("Girasole","Floarea-soarelui"),L("luminoso, aria di mattina","luminos, aer de dimineață"),1,{OS(5,.65f,.45f,.1f),FL(.8f,0,.1f,.3f),EN(.3f,.6f,.85f,.6f),FX(0,.7f,1),RV(.44f,.85f),DL(.12f,500),END}},
{L("Nebbia Viola","Ceață Violet"),L("pad scuro per trap","pad întunecat pentru trap"),1,{OS(6,.3f,.3f,.2f),FL(.3f,.1f,.1f,.2f),EN(.4f,.6f,.85f,.6f),FX(.1f,.5f,.8f),RV(.5f,.95f),{pWarm,.5f},END}},
{L("Ottoni da Arena","Alămuri de Arenă"),L("l'inizio del concerto","începutul concertului"),2,{OS(0,.5f,.35f,0),FL(.42f,.08f,.55f,.5f),EN(.05f,.45f,.75f,.25f),FX(.08f,.4f,.8f),RV(.28f,.6f),END}},
{L("Lead che Canta","Lead Cântător"),L("solista con scivolo","solo cu alunecare"),2,{OS(1,.35f,.15f,0),FL(.6f,.15f,.3f,.4f),EN(.02f,.5f,.8f,.2f),{pLfo,.55f},{pVib,.22f},{pGlide,.35f},FX(.2f,.2f,.3f),RV(.24f,.5f),DL(.28f,375),END}},
{L("Pluck d'Estate","Pluck de Vară"),L("arpeggi pop","arpegii pop"),2,{OS(0,.5f,.35f,0),FL(.32f,.18f,.6f,.5f),EN(0,.3f,0,.25f),FX(0,.4f,.8f),RV(.28f,.6f),DL(.3f,375),END}},
{"Supersaw",L("muro largo per ritornelli","zid larg pentru refren"),2,{OS(0,.7f,.8f,.15f),FL(.88f,.02f,.05f,.3f),EN(.01f,.5f,.9f,.2f),FX(.1f,.3f,1),RV(.26f,.55f),END}},
{L("Flauto di Plastica","Flaut de Plastic"),L("morbido, per melodie trap","moale, pentru melodii trap"),2,{OS(1,.05f,.05f,0),FL(.38f,.05f,.1f,.4f),EN(.06f,.5f,.8f,.2f),{pVib,.15f},{pLfo,.5f},{pGlide,.15f},FX(0,.2f,.4f),RV(.34f,.7f),DL(.2f,428),END}},
{"Rage",L("acido, aggressivo","acid, agresiv"),2,{OS(0,.8f,.5f,0),FL(.7f,.35f,.3f,.3f),EN(0,.4f,.7f,.15f),FX(.6f,.2f,.9f),RV(.16f,.4f),DL(.14f,214),END}},
{L("808 Pulito","808 Curat"),L("lungo, rotondo","lung, rotund"),3,{OS(7,.35f,0,0),FL(.9f,0,0,.2f),EN(0,.85f,0,.2f),{pGlide,.25f},{pVib,0},{pSpcOn,0},FX(.12f,0,0),END}},
{L("808 Distorto","808 Distorsionat"),L("si sente anche dal telefono","se aude și pe telefon"),3,{OS(7,.55f,0,0),FL(1,0,0,.2f),EN(0,.8f,0,.15f),{pGlide,.25f},{pVib,0},{pSpcOn,0},FX(.7f,0,0),END}},
{L("Basso Digitale '85","Bas Digital '85"),L("FM secco, synth-pop","FM uscat, synth-pop"),3,{OS(2,.62f,.03f,.4f),FL(.7f,.05f,.25f,.6f),EN(0,.42f,.25f,.1f),{pVib,0},FX(.15f,.15f,.2f),RV(.05f,.2f),END}},
{L("Basso Analogico","Bas Analogic"),L("grasso, filtro che morde","gras, filtru care mușcă"),3,{OS(0,.5f,.12f,.6f),FL(.30f,.25f,.45f,.5f),EN(0,.42f,.45f,.1f),{pVib,0},FX(.25f,0,.1f),{pSpcOn,0},END}},
{"Reese",L("profondo, si muove","adânc, se mișcă"),3,{OS(6,.5f,.45f,.5f),FL(.36f,.1f,.1f,.2f),EN(.01f,.5f,1,.12f),{pVib,0},{pGlide,.2f},FX(.25f,0,.2f),{pSpcOn,0},END}},
{L("Ottave Rock","Octave Rock"),L("pulsazione dritta anni '80","puls drept, anii '80"),3,{OS(1,.5f,.1f,.5f),FL(.42f,.12f,.35f,.5f),EN(0,.35f,.5f,.08f),{pVib,0},FX(.2f,.15f,.2f),RV(.04f,.2f),END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
#include "trim_tasti.hpp"
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;v[pOut]=TRIM[i];for(const KV*q=PR[i].kv;q->p>=0;q++)v[q->p]=q->v;}
inline bool isRig(int k){return k==pInput||k==pTuner;}
