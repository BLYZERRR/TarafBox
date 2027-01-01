#include "../src/voce.hpp"
#include <cstdio>
using namespace tb;
// voce sintetica: impulsi glottali, formanti, vibrato, stonata di +35 cent
int main(){for(int fs:{44100,48000,96000}){static Voce E;E.init(fs);for(float cents:{35.f,-40.f,20.f}){presetValues(0,E.P_);E.P_[pAmt]=1;E.P_[pSpd]=1;E.P_[pSpcOn]=E.P_[pDblOn]=E.P_[pCmpOn]=0;E.P_[pScale]=0;E.first=true;std::vector<float>o;double ph=0;Biq f1,f2,f3;f1.bp(700,6,fs);f2.bp(1200,8,fs);f3.bp(2800,9,fs);float f0=440*powf(2,(-9+cents/100)/12);Tracker T;T.init(fs);float mn=1e9,mxd=0,p=0;double acc=0;int c=0;
 for(int i=0;i<fs*2;i++){ph+=f0/fs;float g=0;if(ph>=1){ph-=1;g=1;}float s=(f1.p(g)+.6f*f2.p(g)+.3f*f3.p(g))*1.6f,l,r;E.process(&s,&s,&l,&r,1);if(i>fs/2){mxd=std::max(mxd,fabsf(l-p));if(T.push(l,.1f,.001f)&&T.voiced&&i>fs){acc+=ftom(T.freq);c++;}}p=l;}
 printf("%d Hz  stonata %+.0f cent -> uscita %+.1f cent, salto max %.3f\n",fs,cents,100*(acc/c-60),mxd);}
 Rng r;int bad=0;for(int b=0;b<6000;b++){int n=1+r.i(300);float x[300],l[300],q[300];int k=b/900;for(int i=0;i<n;i++)x[i]=k==0?r.b()*4:k==1?NAN:k==2?1e9f:k==3?0:.4f*sinf(i*.03f);if(b%5==0){int j=r.i(kNumIn);E.P_[j]=PI[j].mn+r.u()*(PI[j].mx-PI[j].mn);if(PI[j].opt)E.P_[j]=roundf(E.P_[j]);}E.process(x,x,l,q,n);for(int i=0;i<n;i++)if(!(fabsf(l[i])<1.2f)||!(fabsf(q[i])<1.2f))bad++;}printf("fuori scala %d\n",bad);}}
