// comandi del rack: jam
  add(SEL,pKey,cx(0)-A,y1,0,0,.86f);add(SEL,pScale,cx(0)+A,y1,0,0,.86f);add(SEL,pProg,cx(0)-A,y2,0,0,.86f);add(SEL,pLen,cx(0)+A,y2,0,0,.86f);
  add(SEL,pStyle,cx(1)-A,y1,0,0,.86f);K4(1,pEnergy,1,L("ENERGIA","ENERGIE"));K4(1,pSwing,2,"SWING");K4(1,pFill,3,L("RULLATE","PASAJE"));
  K4(2,pDrVol,0,L("VOLUME","VOLUM"));add(SEL,pKit,cx(2)+A,y1,0,0,.86f);K4(2,pPunch,2,"PUNCH");K4(2,pRoomD,3,L("SALA","SALĂ"));
  K4(3,pBsVol,0,L("VOLUME","VOLUM"));add(SEL,pBsSnd,cx(3)+A,y1,0,0,.86f);add(KB,pBsMov,cx(3),y2,0,L("MOVIMENTO","MIȘCARE"),1.34f);
  K4(4,pKyVol,0,L("VOLUME","VOLUM"));add(SEL,pKySnd,cx(4)+A,y1,0,0,.86f);add(KB,pKyMov,cx(4),y2,0,L("MOVIMENTO","MIȘCARE"),1.34f);
  K4(5,pThru,0,L("TU","TU"));K4(5,pFollow,1,L("TI SEGUE","TE URMEAZĂ"));K4(5,pBpm,2,"BPM");K4(5,pRev,3,"REVERB");
  static const int F[]={pListen,pPlay,pDrOn,pBsOn,pKyOn,pMxOn};
