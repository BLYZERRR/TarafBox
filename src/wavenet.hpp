// Catture NAM "standard" (WaveNet 16/8, kernel 3, dilatazioni 1..512): esecuzione campione per campione, zero latenza
#pragma once
#include <cstring>
#include <vector>
#include <cstdint>
namespace tb{
typedef float v4 __attribute__((vector_size(16)));typedef float v4u __attribute__((vector_size(16),aligned(4)));
inline v4 tanh4(v4 x){const v4 hi={4.97f,4.97f,4.97f,4.97f};x=x>hi?hi:x;x=x<-hi?-hi:x;v4 q=x*x;return x*(135135.f+q*(17325.f+q*(378.f+q)))/(135135.f+q*(62370.f+q*(3150.f+q*28.f)));}
// matrice R x C per colonne, R multiplo di 4
template<int R,int C> inline void mac(v4*y,const float*W,const float*x){for(int j=0;j<C;j+=4){const v4u*a=(const v4u*)(W+j*R),*b=a+R/4,*c=b+R/4,*d=c+R/4;const float x0=x[j],x1=x[j+1],x2=x[j+2],x3=x[j+3];for(int i=0;i<R/4;i++)y[i]+=a[i]*x0+b[i]*x1+c[i]*x2+d[i]*x3;}}
template<int C,int IN,int HO> struct NArr{
 struct alignas(16) Lay{float w[3][C*C],b[C],mx[C],p[C*C],pb[C];int d,m,off;};
 alignas(16) float re[C*((IN+3)/4*4)];Lay L[10];alignas(16) float hw[((HO+3)/4*4)*C],hb[((HO+3)/4*4)];std::vector<float>st;float*buf=0;uint32_t t=0;bool hbias=false;
 const float* load(const float*w,bool hb_){hbias=hb_;memset(re,0,sizeof re);memset(hw,0,sizeof hw);memset(hb,0,sizeof hb);
  for(int o=0;o<C;o++)for(int i=0;i<IN;i++)re[i*C+o]=*w++;int tot=0;
  for(int l=0;l<10;l++){Lay&q=L[l];q.d=1<<l;q.m=q.d*2;q.m=q.m*2-1;q.off=tot;tot+=(q.m+1)*C;for(int o=0;o<C;o++)for(int i=0;i<C;i++)for(int k=0;k<3;k++)q.w[k][i*C+o]=*w++;for(int o=0;o<C;o++)q.b[o]=*w++;for(int o=0;o<C;o++)q.mx[o]=*w++;for(int o=0;o<C;o++)for(int i=0;i<C;i++)q.p[i*C+o]=*w++;for(int o=0;o<C;o++)q.pb[o]=*w++;}
  const int H=(HO+3)/4*4;for(int o=0;o<HO;o++)for(int i=0;i<C;i++)hw[i*H+o]=*w++;if(hbias)for(int o=0;o<HO;o++)hb[o]=*w++;
  if((int)st.size()!=tot+4){st.assign(tot+4,0);}buf=(float*)(((uintptr_t)st.data()+15)&~(uintptr_t)15);t=0;return w;}
 // fill=true: riempie la memoria col valore di riposo (nessun transitorio al cambio ampli)
 template<bool FILL> inline void run(const float*in,float cond,const float*hin,float*out,float*hout){
  v4 x[C/4];memset(x,0,sizeof x);if(IN==1){const v4*r=(const v4*)re;for(int i=0;i<C/4;i++)x[i]=r[i]*in[0];}else mac<C,(IN+3)/4*4>(x,re,in);
  v4 h[C/4];for(int i=0;i<C/4;i++)h[i]=hin?((const v4*)hin)[i]:v4{0,0,0,0};
  for(int l=0;l<10;l++){Lay&q=L[l];float*B=buf+q.off;v4*c=(v4*)(B+(t&q.m)*C);if(FILL)for(int k=0;k<=q.m;k++)memcpy(B+k*C,x,sizeof x);else for(int i=0;i<C/4;i++)c[i]=x[i];
   v4 z[C/4];for(int i=0;i<C/4;i++)z[i]=((v4*)q.b)[i]+((v4*)q.mx)[i]*cond;mac<C,C>(z,q.w[2],(float*)c);mac<C,C>(z,q.w[1],B+((t-q.d)&q.m)*C);mac<C,C>(z,q.w[0],B+((t-2*q.d)&q.m)*C);
   for(int i=0;i<C/4;i++){z[i]=tanh4(z[i]);h[i]+=z[i];x[i]+=((v4*)q.pb)[i];}mac<C,C>(x,q.p,(float*)z);}
  t++;memcpy(out,x,sizeof x);const int H=(HO+3)/4;v4 o[H];for(int i=0;i<H;i++)o[i]=((v4*)hb)[i];mac<H*4,C>(o,hw,(float*)h);memcpy(hout,o,sizeof o);}
};
struct Wavenet{NArr<16,1,8>a;NArr<8,16,1>b;float sc=1;static const int NW=13802;
 void load(const float*w){w=b.load(a.load(w,false),true);sc=*w;step<true>(0);}
 template<bool F> float step(float x){alignas(16) float o1[16],h1[8],o2[8],h2[4];a.run<F>(&x,x,0,o1,h1);b.run<F>(o1,x,h1,o2,h2);return h2[0]*sc;}
 float run(float x){return step<false>(x);}};
}
