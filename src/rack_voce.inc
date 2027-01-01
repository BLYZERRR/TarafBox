// comandi del rack: voce
  K4(0,pAmt,0,"CORREZIONE");K4(0,pSpd,1,"VELOCITÀ");add(SEL,pKey,cx(0)-A,y2,0,0,.62f);add(SEL,pScale,cx(0)+A,y2,0,0,.62f);
  K4(1,pGate,0,"GATE");K4(1,pDeess,1,"DE-ESS");add(KB,pLoCut,cx(1),y2,0,"TAGLIO BASSI",.98f);
  K4(2,pBody,0,"CORPO");K4(2,pPres,1,"PRESENZA");add(KB,pAir,cx(2),y2,0,"ARIA",.98f);
  K4(3,pComp,0,"COMPR.");K4(3,pPunch,1,"PUNCH");add(KB,pCmix,cx(3),y2,0,"MIX",.98f);
  K4(4,pDbl,0,"LARGHEZZA");K4(4,pSat,1,"SATURAZ.");add(SEL,pHarm,cx(4),y2,0,0,.68f);
  K4(5,pRev,0,"REVERB");K4(5,pSize,1,"AMBIENTE");K4(5,pDly,2,"DELAY");K4(5,pTime,3,"TEMPO");
  static const int F[]={pTunOn,pClnOn,pEqOn,pCmpOn,pDblOn,pSpcOn};
