// comandi del rack: mix batteria
  K4(0,pLoCut,0,L("TAGLIO BASSI","TAIE JOASE"));K4(0,pTail,1,L("ASCIUGA","USUCĂ"));
  K4(1,pAtk,0,L("ATTACCO","ATAC"));K4(1,pBodyT,1,L("CODA","COADĂ"));
  K4(2,pLow,0,L("CASSA","TOBĂ MARE"));K4(2,pMud,1,L("MEDIO-BASSI","MEDII-JOASE"));K4(2,pSnap,2,L("RULLANTE","PREMIER"));K4(2,pAir,3,L("PIATTI","CINELE"));
  K4(3,pComp,0,L("COMPR.","COMPR."));K4(3,pPunch,1,"PUNCH");add(KB,pCmix,cx(3),y2,0,"MIX",1.34f);
  K4(4,pSat,0,L("SATURAZ.","SATURAȚIE"));K4(4,pClip,1,L("SPINTA","VOLUM"));add(KB,pLofi,cx(4),y2,0,"LO-FI",1.34f);
  K4(5,pRev,0,"REVERB");K4(5,pSize,1,L("AMBIENTE","MĂRIME"));add(SEL,pRType,cx(5),y2,0,0,.90f);
  static const int F[]={pClnOn,pTrOn,pEqOn,pCmpOn,pChOn,pSpcOn};
