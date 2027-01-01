// comandi del rack: mix batteria
  K4(0,pLoCut,0,"TAGLIO BASSI");K4(0,pTail,1,"ASCIUGA");
  K4(1,pAtk,0,"ATTACCO");K4(1,pBodyT,1,"CODA");
  K4(2,pLow,0,"CASSA");K4(2,pMud,1,"MEDIO-BASSI");K4(2,pSnap,2,"RULLANTE");K4(2,pAir,3,"PIATTI");
  K4(3,pComp,0,"COMPR.");K4(3,pPunch,1,"PUNCH");add(KB,pCmix,cx(3),y2,0,"MIX",.98f);
  K4(4,pSat,0,"SATURAZ.");K4(4,pClip,1,"SPINTA");add(KB,pLofi,cx(4),y2,0,"LO-FI",.98f);
  K4(5,pRev,0,"REVERB");K4(5,pSize,1,"AMBIENTE");add(SEL,pRType,cx(5),y2,0,0,.68f);
  static const int F[]={pClnOn,pTrOn,pEqOn,pCmpOn,pChOn,pSpcOn};
