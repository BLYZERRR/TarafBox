// comandi del rack: voce
  K4(0,pAmt,0,L("CORREZIONE","CORECȚIE"));K4(0,pSpd,1,L("VELOCITÀ","VITEZĂ"));add(SEL,pKey,cx(0)-A,y2,0,0,.86f);add(SEL,pScale,cx(0)+A,y2,0,0,.86f);
  K4(1,pGate,0,"GATE");K4(1,pDeess,1,"DE-ESS");add(KB,pLoCut,cx(1),y2,0,L("TAGLIO BASSI","TAIE JOASE"),1.34f);
  K4(2,pBody,0,L("CORPO","CORP"));K4(2,pPres,1,L("PRESENZA","PREZENȚĂ"));add(KB,pAir,cx(2),y2,0,L("ARIA","AER"),1.34f);
  K4(3,pComp,0,L("COMPR.","COMPR."));K4(3,pPunch,1,"PUNCH");add(KB,pCmix,cx(3),y2,0,"MIX",1.34f);
  K4(4,pDbl,0,L("LARGHEZZA","LĂȚIME"));K4(4,pSat,1,L("SATURAZ.","SATURAȚIE"));add(SEL,pHarm,cx(4),y2,0,0,.90f);
  K4(5,pRev,0,"REVERB");K4(5,pSize,1,L("AMBIENTE","MĂRIME"));K4(5,pDly,2,"DELAY");K4(5,pTime,3,L("TEMPO","TIMP"));
  static const int F[]={pTunOn,pClnOn,pEqOn,pCmpOn,pDblOn,pSpcOn};
