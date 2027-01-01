// microfoni: livello e timbro di ogni tipo/distanza, movimento senza scatti
#include "../src/engine.hpp"
#include <cstdio>
using namespace tb;static Engine E;
static float Ls[48000];
int main(){const float fq[]={100,200,800,2500,4500,8000};
 auto med=[&](float f){double re=0,im=0;int n=0;static float x[64],l[64],r[64];for(int b=0;b<260;b++){for(int i=0;i<64;i++,n++)x[i]=.02f*sinf(2*PIf*f*n/48000);E.process(x,x,l,r,64);if(b>=180)for(int i=0;i<64;i++){double p=2*M_PI*f*(b*64+i)/48000;re+=l[i]*cos(p);im+=l[i]*sin(p);}}return 20*log10(sqrt(re*re+im*im)+1e-9);};
 for(int cab:{1,6})for(int d=0;d<3;d++)for(int t=0;t<4;t++){printf("cab%d dist %.0fcm tipo%d:",cab,d*.45*30+3.*(d==0),t);for(float f:fq){E.init(48000);E.P_[pRevOn]=0;E.P_[pRoom]=0;E.P_[pWarm]=0;E.P_[pCab]=cab;E.P_[pMicT]=t;E.P_[pDist]=d?d*.45f:.1f;E.P_[pGate]=0;printf(" %6.1f",med(f));}puts("");}
 // trascinamento: confronto della seconda differenza con il microfono fermo
 for(int mv=0;mv<3;mv++){E.init(48000);E.P_[pRevOn]=0;E.P_[pRoom]=0;E.P_[pGate]=0;E.P_[pBOn]=1;float x[64],l[64],r[64];int n=0;double mx=0;float a=0,b=0;for(int k=0;k<1500;k++){if(k>300&&mv){float u=.5f+.5f*sinf(k*.05f);E.P_[mv==1?pMic:pDist]=u;E.P_[mv==1?pBMic:pBDist]=1-u;}for(int i=0;i<64;i++,n++)x[i]=.05f*sinf(2*PIf*220*n/48000);E.process(x,x,l,r,64);for(int i=0;i<64;i++){float d2=l[i]-2*a+b;b=a;a=l[i];if(k>280)mx=std::max(mx,(double)fabsf(d2));}}printf("mov%d: salto massimo %.5f\n",mv,mx);}
}
