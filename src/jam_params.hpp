// Jam: la band che ti segue - parametri e preset
#pragma once
#include "testi.hpp"
enum P { pInput, pWarm, pOut, pTuner,
 pListen, pKey, pScale, pProg, pLen,
 pPlay, pStyle, pEnergy, pSwing, pFill,
 pDrOn, pDrVol, pKit, pPunch, pRoomD,
 pBsOn, pBsVol, pBsSnd, pBsMov,
 pKyOn, pKyVol, pKySnd, pKyMov,
 pMxOn, pThru, pFollow, pBpm, pRev, kNumIn,
 oLevel = kNumIn, oNote, oGr, oKeyD, oBeat, oChord, kNumAll };
struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oKey[]={"Do","Do#","Re","Re#","Mi","Fa","Fa#","Sol","Sol#","La","La#","Si"};
static const char* const oScale[]={L("Maggiore","Major"),L("Minore","Minor")};
static const char* const oProg[]={"1-5-6-4","6-4-1-5","1-6-4-5","1-4-5-4","1-7-6-7","1-6-3-7","1-4-6-5","1-1-4-5"};
static const char* const oLen[]={L("1/2 batt.","1/2 măs."),L("1 batt.","1 măs."),L("2 batt.","2 măs.")};
static const char* const oStyle[]={"Pop-Rock",L("Ballata '80","Baladă '80"),"Arena","Trap",L("Trap lenta","Trap lent"),"Indie","Funk",L("Terzinato","Ternar")};
static const char* const oKit[]={L("Studio","Studio"),L("Rock","Rock"),L("Digitale","Digital")};
static const char* const oBsS[]={L("Elettrico","Electric"),L("Digitale","Digital"),"808",L("Analogico","Analogic")};
static const char* const oKyS[]={L("Pianoforte","Pian"),"Rhodes",L("Archi","Corzi"),L("Coro","Cor"),L("Piano FM","Pian FM"),L("Campane","Clopoței")};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input",L("Ingresso","Intrare"),-24,24,0,0,0,"dB"},KN("warm",L("Calore","Căldură"),.2f),{"out",L("Uscita","Ieșire"),-24,12,0,0,0,"dB"},SW("tuner",L("Muto","Mut"),0),
 SW("listen",L("Ascolta la tonalita'","Ascultă tonalitatea"),0),{"key",L("Tonalita'","Tonalitate"),0,11,9,oKey,12,""},{"scale",L("Scala","Gamă"),0,1,1,oScale,2,""},{"prog",L("Accordi","Acorduri"),0,7,0,oProg,8,""},{"len",L("Durata accordo","Durata acordului"),0,2,1,oLen,3,""},
 SW("play",L("Suona anche da fermo","Cântă și pe stop"),0),{"style",L("Stile","Stil"),0,7,0,oStyle,8,""},KN("energy",L("Energia","Energie"),.5f),KN("swing","Swing",0),KN("fill",L("Rullate","Pasaje"),.5f),
 SW("dron",L("Batteria","Tobe"),1),KN("drvol",L("Volume batteria","Volum tobe"),.6f),{"kit","Kit",0,2,0,oKit,3,""},KN("punch","Punch",.5f),KN("roomd",L("Sala batteria","Sală tobe"),.2f),
 SW("bson",L("Basso","Bas"),1),KN("bsvol",L("Volume basso","Volum bas"),.6f),{"bssnd",L("Suono basso","Sunet bas"),0,3,0,oBsS,4,""},KN("bsmov",L("Movimento basso","Mișcare bas"),.4f),
 SW("kyon",L("Tastiere","Clape"),1),KN("kyvol",L("Volume tastiere","Volum clape"),.5f),{"kysnd",L("Suono tastiere","Sunet clape"),0,5,0,oKyS,6,""},KN("kymov",L("Movimento tastiere","Mișcare clape"),.4f),
 SW("mxon",L("Spazio attivo","Spațiu activ"),1),KN("thru",L("Il tuo suono","Sunetul tău"),.7f),KN("follow",L("Segue la tua forza","Urmează forța ta"),.5f),{"bpm",L("Tempo da fermo","Tempo pe stop"),60,180,100,0,0,"BPM"},KN("rev",L("Riverbero","Reverb"),.25f),
 {"o_level",L("Livello","Nivel"),0,1,0,0,0,""},{"o_note",L("Nota","Notă"),0,127,0,0,0,""},{"o_gr","Gr",0,1,0,0,0,""},{"o_keyd",L("Tonalita' trovata","Tonalitate găsită"),-1,23,-1,0,0,""},{"o_beat","Beat",0,64,0,0,0,""},{"o_chord",L("Accordo","Acord"),0,47,0,0,0,""}};
struct KV{int p;float v;};struct Preset{const char*name,*hint;int cat;KV kv[32];};
#define END {-1,0}
#define ST(s,e,sw,f) {pStyle,s},{pEnergy,e},{pSwing,sw},{pFill,f}
#define AR(p,l) {pProg,p},{pLen,l}
#define DR(v,k,p,r) {pDrVol,v},{pKit,k},{pPunch,p},{pRoomD,r}
#define BS(v,s,m) {pBsVol,v},{pBsSnd,s},{pBsMov,m}
#define KY(v,s,m) {pKyVol,v},{pKySnd,s},{pKyMov,m}
static const char* const catN[]={"POP-ROCK",L("ANNI '80","ANII '80"),"TRAP","LIVE"};
static const Preset PR[]={
{L("Strofa e Ritornello","Strofă și Refren"),L("batteria vera, basso, piano","tobe reale, bas, pian"),0,{ST(0,.5f,0,.5f),AR(0,1),DR(.6f,0,.55f,.2f),BS(.6f,0,.4f),KY(.45f,0,.4f),{pBpm,104},END}},
{L("Chitarra e Voce","Chitară și Voce"),L("leggera, lascia spazio","ușor, lasă loc"),0,{ST(5,.3f,.1f,.3f),AR(2,1),DR(.5f,0,.4f,.25f),BS(.55f,0,.25f),KY(.4f,1,.3f),{pBpm,92},END}},
{L("Pop-Rock Solare","Pop-Rock Solar"),L("diretta, da ritornello","direct, de refren"),0,{ST(0,.75f,0,.6f),AR(0,1),DR(.65f,1,.65f,.25f),BS(.62f,0,.6f),KY(.42f,0,.6f),{pBpm,120},END}},
{"Funk",L("basso che cammina","bas care se plimbă"),0,{ST(6,.6f,.15f,.5f),AR(7,1),DR(.6f,0,.65f,.12f),BS(.65f,0,.8f),KY(.42f,1,.7f),{pBpm,106},END}},
{L("Ballata da Stadio","Baladă de Stadion"),L("lenta, archi e sala grande","lent, corzi și sală mare"),1,{ST(1,.45f,0,.6f),AR(2,1),DR(.6f,1,.6f,.6f),BS(.58f,1,.2f),KY(.5f,2,.2f),{pRev,.45f},{pBpm,74},END}},
{L("Arena","Arenă"),L("cassa dritta, coro dietro","tobă dreaptă, cor în spate"),1,{ST(2,.8f,0,.7f),AR(4,1),DR(.66f,1,.7f,.5f),BS(.62f,3,.6f),KY(.44f,3,.2f),{pRev,.35f},{pBpm,122},END}},
{"Synth Pop",L("tutto elettronico e lucido","totul electronic și lucios"),1,{ST(2,.6f,0,.4f),AR(1,1),DR(.6f,2,.6f,.35f),BS(.62f,1,.8f),KY(.46f,2,.3f),{pBpm,112},END}},
{L("Vento del Cambio","Vânt Nou"),L("piano digitale, entra piano","pian digital, intră încet"),1,{ST(1,.3f,0,.4f),AR(3,1),DR(.52f,1,.5f,.5f),BS(.55f,0,.2f),KY(.5f,4,.4f),{pRev,.45f},{pBpm,76},END}},
{L("Trap Melodica","Trap Melodic"),L("808, campane, hi-hat fitti","808, clopoței, hi-hat des"),2,{ST(3,.55f,0,.5f),AR(5,1),DR(.6f,2,.6f,.05f),BS(.68f,2,.4f),KY(.44f,5,.5f),{pBpm,142},END}},
{L("Trap Scura","Trap Întunecat"),L("lenta, piano minore","lent, pian minor"),2,{ST(4,.4f,0,.4f),AR(5,2),DR(.58f,2,.55f,.1f),BS(.7f,2,.2f),KY(.46f,0,.35f),{pRev,.35f},{pBpm,130},END}},
{L("Emo Trap","Emo Trap"),L("chitarra davanti, 808 sotto","chitara în față, 808 dedesubt"),2,{ST(3,.45f,0,.4f),AR(1,1),DR(.6f,2,.6f,.08f),BS(.68f,2,.3f),KY(.3f,2,.1f),{pBpm,150},END}},
{L("Jam Blues","Jam Blues"),L("terzinata, ti segue","ternar, te urmează"),3,{ST(7,.45f,0,.5f),AR(7,2),DR(.58f,0,.5f,.25f),BS(.62f,0,.7f),KY(.4f,1,.5f),{pFollow,.8f},{pBpm,84},END}},
{L("Power Trio","Power Trio"),L("solo basso e batteria","doar bas și tobe"),3,{ST(0,.8f,0,.8f),AR(3,1),DR(.66f,1,.7f,.3f),BS(.68f,0,.6f),KY(0,0,0),{pKyOn,0},{pFollow,.8f},{pBpm,126},END}},
{L("Tappeto","Covor"),L("solo accordi, per provare melodie","doar acorduri, pentru melodii"),3,{ST(5,.3f,0,0),AR(0,2),{pDrOn,0},{pBsOn,0},KY(.6f,2,.1f),{pRev,.45f},{pBpm,90},END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]),NCAT=sizeof(catN)/sizeof(catN[0]);
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++)v[q->p]=q->v;}
inline bool isRig(int k){return k==pInput||k==pTuner||k==pKey||k==pScale||k==pPlay||k==pListen||k==pThru;}
