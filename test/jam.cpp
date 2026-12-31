#define main main2
#include "render2.cpp"
#undef main
// stampa note utente e risposta con accordi, piu' statistiche
int main(int c,char**v){V x=rd(v[1]);int st=atoi(v[2]);float bpm=atof(v[3]);int kk=atoi(v[4]);int mode=c>5?atoi(v[5]):1,inst=c>6?atoi(v[6]):1;Engine E;E.init(48000);E.P_[pJam]=1;E.P_[pStyle]=st;E.P_[pBpm]=bpm;E.P_[pKey]=kk;E.P_[pMinor]=1;E.P_[pSoloMode]=mode;E.P_[pSoloInst]=inst;const Style&S=ST[st];V l(64),r(64);int li=0;double lt=-1;int tot=0,ch=0,sc=0,st_=0,stc=0,leap=0,prev=-1;double off=0;double lu=-1;
 for(size_t i=0;i+64<=x.size();i+=64){E.process(&x[i],&x[i],&l[0],&r[0],64);if(E.nun>0&&E.un[E.nun-1].t>lu+1e-6){lu=E.un[E.nun-1].t;printf("tu %.2f:%d  ",lu,E.un[E.nun-1].m);}
  if(E.replying&&E.nrp&&E.rp[0].t!=lt){lt=E.rp[0].t;printf("\n-> a %.2f risposta (%d note): ",E.pos,E.nrp);for(int k=0;k<E.nrp;k++){auto&e=E.rp[k];int C=E.chordMask(e.t+.01,S),M=E.scaleMask(e.t+.01,S);bool on=fabs(e.t-round(e.t))<.05;printf("%.2f:%d%s(%.2f) ",e.t,e.m,E.inM(e.m,C)?"*":E.inM(e.m,M)?"":"!",e.d);if(e.d<.2)continue;tot++;ch+=E.inM(e.m,C);sc+=E.inM(e.m,M);if(on){st_++;stc+=E.inM(e.m,C);}off+=fabs(e.t*S.spb-round(e.t*S.spb));if(prev>0&&abs(prev-e.m)>7)leap++;prev=e.m;}puts("");}}
 if(tot)printf("\nTOT %d note | in accordo %d%% | in scala %d%% | tempi forti in accordo %d%% | salti>quinta %d | fuori griglia %.3f | key %d\n",tot,100*ch/tot,100*sc/tot,st_?100*stc/st_:0,leap,off/tot,E.key);}
