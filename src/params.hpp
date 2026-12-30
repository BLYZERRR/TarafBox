// TarafBox - parametri e preset
#pragma once
enum P { pInput, pWarm, pOut, pGate,
 pCompOn, pComp, pDrvOn, pDrive, pTone, pWahOn, pWah, pModOn, pMod, pRate, pDepth, pDlyOn, pDelay, pTime, pFeedback, pRevOn, pReverb, pSize, pShim,
 pAmp, pGain, pBright, pBass, pMid, pTreble, pMic, pDouble, pCab,
 pInst, pMorph, pExpr, pVib, pSustain, pHarm,
 pJam, pStyle, pBpm, pKey, pMinor, pSync, pDrums, pBassVol, pChords, pSoloVol, pSoloMode, pSoloInst, kNumIn,
 oLevel = kNumIn, oNote, oStep, oSolo, oKey, kNumAll };

struct PInfo { const char *id,*name; float mn,mx,def; const char* const* opt; int nopt; const char* unit; };
static const char* const oAmp[]={"Pulito","Crunch","Lead","Metal"};
static const char* const oMod[]={"Chorus","Phaser","Tremolo","Flanger"};
static const char* const oInst[]={"Chitarra","Sax","Clarinetto","Țambal","Violino","Tromba","Nai","Fisarmonica","Organo","Synth"};
static const char* const oHarm[]={"Off","Ottava giù","Ottava su","Terza","Quinta"};
static const char* const oStyle[]={"Rock","Blues","Funk","Hora","Geampara 7/8","Reggae","Bossa","Metal"};
static const char* const oKeyN[]={"Auto","Do","Do#","Re","Re#","Mi","Fa","Fa#","Sol","Sol#","La","La#","Si"};
static const char* const oMinor[]={"Magg.","Min."};
static const char* const oSoloM[]={"Off","Risponde","Improvvisa"};
static const char* const oCab[]={"1x12","2x12","4x12"};
static const char* const oOnOff[]={"Off","On"};
#define KN(id,n,d) {id,n,0,1,d,0,0,""}
#define SW(id,n,d) {id,n,0,1,d,oOnOff,2,""}
static const PInfo PI[kNumAll]={
 {"input","Ingresso",-12,24,0,0,0,"dB"},KN("warm","Calore",.35f),{"out","Uscita",-24,12,0,0,0,"dB"},KN("gate","Gate",.2f),
 SW("compon","Compressore attivo",0),KN("comp","Compressione",.4f),SW("drvon","Drive attivo",0),KN("drive","Drive",.4f),KN("tone","Tono",.55f),SW("wahon","Auto-wah attivo",0),KN("wah","Auto-wah",.7f),
 SW("modon","Modulazione attiva",0),{"mod","Modulazione",0,3,0,oMod,4,""},KN("rate","Velocità",.3f),KN("depth","Intensità",.4f),
 SW("dlyon","Delay attivo",0),KN("delay","Mix delay",.3f),{"time","Tempo delay",40,900,380,0,0,"ms"},{"feedback","Ripetizioni",0,.9f,.35f,0,0,""},SW("revon","Riverbero attivo",1),KN("reverb","Mix riverbero",.2f),KN("size","Ambiente",.45f),KN("shimmer","Shimmer",0),
 {"amp","Canale",0,3,0,oAmp,4,""},KN("gain","Gain",.4f),SW("bright","Brillante",0),KN("bass","Bassi",.5f),KN("mid","Medi",.5f),KN("treble","Alti",.5f),KN("mic","Microfono",.35f),SW("double","Doppia",0),{"cab","Cassa",0,2,1,oCab,3,""},
 {"inst","Strumento",0,9,0,oInst,10,""},KN("morph","Mix strumento",1),KN("expr","Espressione",.5f),KN("vib","Vibrato",.35f),KN("sustain","Sustain",.5f),{"harm","Seconda voce",0,4,0,oHarm,5,""},
 SW("jam","Band",0),{"style","Stile",0,7,0,oStyle,8,""},{"bpm","Velocità band",50,220,110,0,0,"BPM"},{"key","Tonalità",0,12,0,oKeyN,13,""},{"minor","Modo",0,1,1,oMinor,2,""},SW("sync","Sync DAW",1),
 KN("drums","Batteria",.6f),KN("bassvol","Basso",.6f),KN("chords","Accordi",.5f),KN("solovol","Solista",.6f),{"solomode","Solista: modo",0,2,1,oSoloM,3,""},{"soloinst","Solista: strumento",1,9,1,oInst,10,""},
 {"o_level","Livello",0,1,0,0,0,""},{"o_note","Nota",0,127,0,0,0,""},{"o_step","Passo",-1,63,-1,0,0,""},{"o_solo","Solista attivo",0,1,0,0,0,""},{"o_key","Tonalità rilevata",0,24,0,0,0,""}};

struct KV{int p;float v;};
struct Preset{const char*name,*hint;int cat;KV kv[28];};
static const char* const catN[]={"CHITARRA","TRASFORMA","JAM","ATMOSFERE"};
#define END {-1,0}
static const Preset PR[]={
{"Sogno Texano","pulito caldo al limite, blues moderno da trio",0,{{pAmp,0},{pGain,.55f},{pComp,.35f},{pDrive,.25f},{pTone,.5f},{pBass,.55f},{pMid,.58f},{pTreble,.48f},{pCab,1},{pReverb,.28f},{pSize,.4f},{pOut,-3.9f},END}},
{"Pulito di Partenza","suono base, da qui costruisci il tuo",0,{{pOut,1.8f},END}},
{"Muro Rosa","ispirato all'assolo di Comfortably Numb",0,{{pAmp,2},{pGain,.62f},{pMid,.6f},{pTreble,.5f},{pComp,.4f},{pMod,1},{pRate,.15f},{pDepth,.3f},{pDelay,.32f},{pTime,440},{pFeedback,.38f},{pReverb,.4f},{pSize,.8f},{pCab,2},{pDouble,1},{pOut,2.8f},END}},
{"Strade Infinite","ispirato a Where the Streets Have No Name",0,{{pAmp,1},{pGain,.22f},{pTreble,.65f},{pBass,.4f},{pComp,.5f},{pMod,1},{pRate,.2f},{pDepth,.25f},{pDelay,.62f},{pTime,357},{pFeedback,.45f},{pReverb,.3f},{pSize,.7f},{pBright,1},{pDouble,1},{pOut,-0.9f},END}},
{"Fumo sul Lago","ispirato a Smoke on the Water",0,{{pAmp,1},{pGain,.68f},{pBass,.55f},{pMid,.68f},{pTreble,.52f},{pReverb,.14f},{pSize,.35f},{pCab,2},{pOut,-1.1f},END}},
{"Sott'acqua '91","ispirato a Come As You Are",0,{{pAmp,0},{pGain,.4f},{pBass,.55f},{pMod,1},{pRate,.42f},{pDepth,.85f},{pReverb,.18f},{pSize,.4f},{pCab,1},{pOut,1.6f},END}},
{"Uomo di Sabbia","ispirato a Enter Sandman",0,{{pAmp,3},{pGain,.68f},{pBass,.68f},{pMid,.25f},{pTreble,.6f},{pGate,.5f},{pComp,.1f},{pReverb,.06f},{pSize,.25f},{pCab,2},{pDouble,1},{pMic,.25f},{pOut,3.3f},END}},
{"Bimbo Voodoo","ispirato a Voodoo Child",0,{{pAmp,1},{pGain,.6f},{pMid,.6f},{pWah,.8f},{pReverb,.15f},{pDrive,.45f},{pCab,2},{pOut,-1.8f},END}},
{"Sultano Pulito","ispirato a Sultans of Swing",0,{{pAmp,0},{pGain,.5f},{pBass,.38f},{pMid,.6f},{pTreble,.62f},{pComp,.65f},{pReverb,.2f},{pSize,.4f},{pCab,0},{pBright,1},{pOut,-3.0f},END}},
{"Pioggia Viola","ispirato a Purple Rain",0,{{pAmp,0},{pGain,.45f},{pMod,1},{pRate,.2f},{pDepth,.6f},{pDelay,.2f},{pTime,480},{pReverb,.5f},{pSize,.85f},{pComp,.4f},{pDouble,1},{pOut,-1.7f},END}},
{"Viale Tremolo","ispirato a Boulevard of Broken Dreams",0,{{pAmp,1},{pGain,.35f},{pMod,3},{pRate,.55f},{pDepth,.85f},{pReverb,.25f},{pDelay,.15f},{pTime,360},{pOut,4.7f},END}},
{"Bottiglia in Mare","ispirato a Message in a Bottle",0,{{pAmp,1},{pGain,.2f},{pTreble,.62f},{pMod,4},{pRate,.12f},{pDepth,.55f},{pComp,.55f},{pDelay,.12f},{pTime,300},{pReverb,.18f},{pOut,1.5f},END}},
{"Sussurro Sax","ispirato al sax di Careless Whisper",1,{{pInst,1},{pMorph,1},{pExpr,.55f},{pVib,.5f},{pSustain,.6f},{pDelay,.18f},{pTime,400},{pReverb,.42f},{pSize,.75f},{pOut,0.8f},END}},
{"Clarinetto Blu","ispirato all'apertura di Rhapsody in Blue",1,{{pInst,2},{pMorph,1},{pExpr,.4f},{pVib,.25f},{pSustain,.6f},{pReverb,.32f},{pSize,.6f},{pOut,3.6f},END}},
{"Țambal Lăutăresc","ispirato alle hore dei lăutari",1,{{pInst,3},{pMorph,1},{pExpr,.65f},{pSustain,.5f},{pReverb,.25f},{pSize,.45f},{pOut,0.7f},END}},
{"Violino Tzigano","ispirato alla Csárdás di Monti",1,{{pInst,4},{pMorph,1},{pExpr,.5f},{pVib,.6f},{pSustain,.7f},{pReverb,.38f},{pSize,.65f},{pOut,1.8f},END}},
{"Duello al Sole","ispirato alle trombe dei western di Morricone",1,{{pInst,5},{pMorph,1},{pExpr,.5f},{pVib,.4f},{pSustain,.7f},{pDelay,.2f},{pTime,420},{pReverb,.5f},{pSize,.9f},{pOut,2.2f},END}},
{"Ciocârlia","ispirato al nai di Ciocârlia",1,{{pInst,6},{pMorph,1},{pExpr,.55f},{pVib,.55f},{pSustain,.5f},{pHarm,2},{pReverb,.36f},{pSize,.7f},{pOut,2.0f},END}},
{"Tango Libero","ispirato a Libertango",1,{{pInst,7},{pMorph,1},{pExpr,.5f},{pVib,.15f},{pSustain,.7f},{pReverb,.25f},{pSize,.5f},{pOut,-1.1f},END}},
{"Ombra Pallida","ispirato all'organo di A Whiter Shade of Pale",1,{{pInst,8},{pMorph,1},{pExpr,.4f},{pVib,.4f},{pSustain,.9f},{pReverb,.35f},{pSize,.8f},{pOut,-3.0f},END}},
{"Settimo Esercito","ispirato al riff di Seven Nation Army",1,{{pInst,9},{pMorph,.6f},{pHarm,1},{pAmp,1},{pGain,.55f},{pSustain,.4f},{pVib,0},{pReverb,.08f},{pOut,-1.4f},END}},
{"Chitarra + Sax in Terza","unisono caldo, il sax armonizza in scala",1,{{pInst,1},{pMorph,.5f},{pHarm,3},{pAmp,1},{pGain,.4f},{pReverb,.3f},{pOut,1.9f},END}},
{"Blues Club, 2 di Notte","tu suoni, il sax ti risponde",2,{{pAmp,1},{pGain,.42f},{pMid,.6f},{pReverb,.25f},{pJam,1},{pStyle,1},{pBpm,92},{pMinor,0},{pSoloMode,1},{pSoloInst,1},{pDrive,.35f},{pCab,0},{pOut,-0.2f},END}},
{"Nunta Balcanica","hora con țambal, risponde il clarinetto",2,{{pInst,4},{pMorph,.6f},{pReverb,.25f},{pJam,1},{pStyle,3},{pBpm,128},{pMinor,1},{pSoloMode,1},{pSoloInst,2},{pChords,.7f},{pOut,-0.1f},END}},
{"Geampara di Fuoco","sette ottavi, solista al țambal",2,{{pInst,2},{pMorph,.8f},{pReverb,.22f},{pJam,1},{pStyle,4},{pBpm,140},{pMinor,1},{pSoloMode,1},{pSoloInst,3},{pOut,0.1f},END}},
{"Funk in Cantina","groove secco, risponde la tromba",2,{{pAmp,0},{pGain,.45f},{pComp,.6f},{pWah,.45f},{pJam,1},{pStyle,2},{pBpm,104},{pMinor,1},{pSoloMode,1},{pSoloInst,5},{pOut,-0.3f},END}},
{"Reggae al Tramonto","in levare, organo che improvvisa",2,{{pAmp,0},{pDelay,.28f},{pTime,420},{pReverb,.25f},{pJam,1},{pStyle,5},{pBpm,76},{pMinor,1},{pSoloMode,2},{pSoloInst,8},{pOut,-0.3f},END}},
{"Bossa e Clarinetto","morbido, il clarinetto dialoga con te",2,{{pAmp,0},{pGain,.3f},{pTreble,.4f},{pReverb,.28f},{pJam,1},{pStyle,6},{pBpm,126},{pMinor,0},{pSoloMode,1},{pSoloInst,2},{pOut,-2.0f},END}},
{"Stadio Rock","band rock e violino che improvvisa",2,{{pAmp,2},{pGain,.6f},{pDelay,.2f},{pTime,400},{pReverb,.25f},{pJam,1},{pStyle,0},{pBpm,116},{pMinor,1},{pSoloMode,2},{pSoloInst,4},{pDouble,1},{pCab,2},{pOut,-0.6f},END}},
{"Miele Caldo","jazz vellutato, pickup al manico",3,{{pAmp,0},{pGain,.42f},{pWarm,.8f},{pBass,.55f},{pMid,.58f},{pTreble,.30f},{pMic,.8f},{pCab,0},{pComp,.4f},{pReverb,.22f},{pSize,.35f},{pOut,-1.4f},END}},
{"Cattedrale d'Ambra","shimmer celestiale, accordi che fioriscono",3,{{pAmp,0},{pGain,.35f},{pWarm,.55f},{pComp,.55f},{pTreble,.46f},{pMod,1},{pRate,.12f},{pDepth,.35f},{pDelay,.35f},{pTime,520},{pFeedback,.5f},{pReverb,.62f},{pSize,.95f},{pShim,.55f},{pDouble,1},{pOut,-2.6f},END}},
{"Valvole in Fiamme","drive caldo che canta, dinamica al tocco",3,{{pAmp,1},{pGain,.55f},{pDrive,.35f},{pTone,.42f},{pWarm,.75f},{pMid,.66f},{pTreble,.42f},{pMic,.5f},{pCab,1},{pDelay,.14f},{pTime,340},{pReverb,.22f},{pSize,.45f},{pOut,-2.6f},END}},
{"Nastro Consumato","lo-fi ondeggiante, da vecchia cassetta",3,{{pAmp,0},{pGain,.5f},{pWarm,1},{pTreble,.36f},{pMid,.6f},{pMic,.7f},{pMod,1},{pRate,.34f},{pDepth,.95f},{pDelay,.3f},{pTime,290},{pFeedback,.55f},{pReverb,.25f},{pSize,.4f},{pOut,0.7f},END}},
{"Notte a Tangeri","tremolo ipnotico e riverbero scuro",3,{{pAmp,1},{pGain,.36f},{pWarm,.65f},{pTreble,.4f},{pMod,3},{pRate,.42f},{pDepth,.6f},{pDelay,.28f},{pTime,460},{pFeedback,.42f},{pReverb,.45f},{pSize,.75f},{pShim,.12f},{pOut,2.7f},END}},
{"Oceano di Notte","solista infinito, eco profondo e shimmer",3,{{pAmp,2},{pGain,.5f},{pWarm,.7f},{pComp,.5f},{pMid,.62f},{pTreble,.38f},{pMic,.55f},{pCab,2},{pDelay,.42f},{pTime,480},{pFeedback,.5f},{pReverb,.5f},{pSize,.95f},{pShim,.28f},{pDouble,1},{pOut,1.5f},END}},
};
static const int NPR=sizeof(PR)/sizeof(PR[0]);
inline void presetValues(int i,float*v){for(int k=0;k<kNumIn;k++)v[k]=PI[k].def;for(const KV*q=PR[i].kv;q->p>=0;q++){float x=q->v;switch(q->p){case pMod:v[pModOn]=x>0;x=x>0?x-1:0;break;case pComp:v[pCompOn]=x>.05f;break;case pDrive:v[pDrvOn]=1;break;case pWah:v[pWahOn]=x>.05f;break;case pDelay:v[pDlyOn]=x>.02f;break;case pReverb:v[pRevOn]=x>.02f;break;}v[q->p]=x;}}
