// comandi del rack: tastiere
  add(SEL,pWave,cx(0)-A,y1,0,0,.90f);K4(0,pColor,1,L("COLORE","CULOARE"));K4(0,pDet,2,"DETUNE");K4(0,pSub,3,"SUB");
  K4(1,pCut,0,L("TAGLIO","FILTRU"));K4(1,pRes,1,L("RISONANZA","REZONANȚĂ"));K4(1,pEnv,2,L("INVILUPPO","ANVELOPĂ"));K4(1,pTrk,3,L("TOCCO","ATINGERE"));
  K4(2,pAtt,0,L("ATTACCO","ATAC"));K4(2,pDec,1,L("DISCESA","CĂDERE"));K4(2,pSus,2,L("TENUTA","SUSȚINERE"));K4(2,pRel,3,L("RILASCIO","ELIBERARE"));
  K4(3,pLfo,0,L("VELOCITÀ","VITEZĂ"));K4(3,pVib,1,"VIBRATO");K4(3,pWob,2,L("ONDA FILTRO","VAL FILTRU"));K4(3,pGlide,3,L("SCIVOLO","ALUNECARE"));
  K4(4,pDrv,0,"DRIVE");K4(4,pCho,1,"CHORUS");K4(4,pWid,2,L("LARGHEZZA","LĂȚIME"));K4(4,pBit,3,"LO-FI");
  K4(5,pRev,0,"REVERB");K4(5,pSize,1,L("AMBIENTE","MĂRIME"));K4(5,pDly,2,"DELAY");K4(5,pTime,3,L("TEMPO","TIMP"));
  static const int F[]={-1,-1,-1,-1,pFxOn,pSpcOn};
