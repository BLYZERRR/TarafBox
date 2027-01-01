// comandi del rack: jam
  add(SEL,pKey,cx(0)-A,y1,0,0,.62f);add(SEL,pScale,cx(0)+A,y1,0,0,.62f);add(SEL,pProg,cx(0)-A,y2,0,0,.62f);add(SEL,pLen,cx(0)+A,y2,0,0,.62f);
  add(SEL,pStyle,cx(1)-A,y1,0,0,.62f);K4(1,pEnergy,1,"ENERGIA");K4(1,pSwing,2,"SWING");K4(1,pFill,3,"RULLATE");
  K4(2,pDrVol,0,"VOLUME");add(SEL,pKit,cx(2)+A,y1,0,0,.62f);K4(2,pPunch,2,"PUNCH");K4(2,pRoomD,3,"SALA");
  K4(3,pBsVol,0,"VOLUME");add(SEL,pBsSnd,cx(3)+A,y1,0,0,.62f);add(KB,pBsMov,cx(3),y2,0,"MOVIMENTO",.98f);
  K4(4,pKyVol,0,"VOLUME");add(SEL,pKySnd,cx(4)+A,y1,0,0,.62f);add(KB,pKyMov,cx(4),y2,0,"MOVIMENTO",.98f);
  K4(5,pThru,0,"TU");K4(5,pFollow,1,"TI SEGUE");K4(5,pBpm,2,"BPM");K4(5,pRev,3,"REVERB");
  static const int F[]={pListen,pPlay,pDrOn,pBsOn,pKyOn,pMxOn};
