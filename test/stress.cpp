// tutte le frequenze, blocchi irregolari, cambi casuali di ogni comando, segnali estremi, IR utente
#include "../src/engine.hpp"
#include "../src/irload.hpp"
#include <cstdio>
#include <chrono>
using namespace tb;
int main(){int bad=0;for(int fs:{44100,48000,88200,96000,192000}){static Engine E;E.init(fs);Rng r;r.s=fs;double worst=0;float pk=0;static Cab::User U;
 for(int b=0;b<5000;b++){int n=1+r.i(512);float x[512],l[512],rr[512];int kind=b/600;for(int i=0;i<n;i++)x[i]=kind==0?0:kind==1?r.b()*4:kind==2?(r.i(900)==0?r.b()*30:0):kind==3?NAN:kind==4?1e9f:kind==5?1e-38f:.3f*sinf(i*.05f);
  if(b%7==0){int k=r.i(kNumIn);E.P_[k]=PI[k].mn+r.u()*(PI[k].mx-PI[k].mn);if(PI[k].opt)E.P_[k]=roundf(E.P_[k]);}if(b%211==0)presetValues(r.i(NPR),E.P_);if(b%501==0&&loadIR("/tmp/ir_prova.wav",U.h,Cab::N)){E.cab.user=&U;E.cab.uver++;E.P_[pCab]=5;}
  auto t=std::chrono::steady_clock::now();E.process(x,x,l,rr,n);double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count();worst=std::max(worst,el);for(int i=0;i<n;i++){if(!(fabsf(l[i])<1.5f)||!(fabsf(rr[i])<1.5f))bad++;pk=std::max(pk,fabsf(l[i]));}}
 printf("%d Hz: fuori scala/NaN %d, picco %.2f, blocco peggiore %.2f ms\n",fs,bad,pk,worst*1e3);}return bad!=0;}
