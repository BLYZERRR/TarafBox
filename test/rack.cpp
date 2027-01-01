#ifdef T_TASTI
 #include "../src/tasti.hpp"
 typedef tb::Tasti M;
#else
 #include "../src/tobe.hpp"
 typedef tb::Tobe M;
#endif
#include <cstdio>
#include <chrono>
#include <string>
using namespace tb;typedef std::vector<float> V;
static void wr(const std::string&f,const V&l,const V&r){FILE*p=fopen(f.c_str(),"wb");int n=l.size();unsigned h[]={0x46464952,36u+n*8,0x45564157,0x20746d66,16,0x00020003,48000,384000,0x00200008,0x61746164,(unsigned)n*8};fwrite(h,4,11,p);for(int i=0;i<n;i++){fwrite(&l[i],4,1,p);fwrite(&r[i],4,1,p);}fclose(p);}
int main(){static M E;const int fs=48000,N=fs*8;V x(N,0.f);
#ifndef T_TASTI
 {Rng r;Biq hb,sb;hb.hp(7000,.7f,fs);sb.bp(1900,.6f,fs);for(int b=0;b<32;b++){int s=b*fs/4;for(int i=0;i<fs/4&&s+i<N;i++){float t=i/(float)fs;x[s+i]+=hb.p(r.b())*expf(-t*40)*.12f;}int k=b%8;if(k==0||k==3||k==6)for(int i=0;i<fs/3&&s+i<N;i++){float t=i/(float)fs;x[s+i]+=.5f*sinf(2*M_PI*(50*t+ 4*(1-expf(-t*30))))*expf(-t*9);}if(k==2||k==6)for(int i=0;i<fs/3&&s+i<N;i++){float t=i/(float)fs;x[s+i]+=(.25f*sinf(2*M_PI*190*t)*expf(-t*16)+sb.p(r.b())*.6f*expf(-t*14));}}}
#endif
 for(int p=0;p<NPR;p++){E.init(fs);presetValues(p,E.P_);V l(N),q(N);auto a=std::chrono::steady_clock::now();
#ifdef T_TASTI
  static const int A[4][4]={{57,60,64,69},{53,57,60,65},{48,55,60,64},{55,59,62,67}};bool bass=PR[p].cat==3;for(int i=0;i+120<=N;i+=120){int c=i/(fs*2)%4,t=i%(fs*2);if(t==0){for(int z=0;z<4;z++){if(c||1)E.noteOff(bass?A[(c+3)%4][0]-24:A[(c+3)%4][z]);}for(int z=0;z<(bass?1:4);z++)E.noteOn(bass?A[c][0]-24:A[c][z],96);}E.process(&l[i],&q[i],120);}
#else
  for(int i=0;i+120<=N;i+=120)E.process(&x[i],&x[i],&l[i],&q[i],120);
#endif
  double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count(),s=0;float pk=0;bool bad=false;for(int i=0;i<N;i++){s+=l[i]*l[i]+q[i]*q[i];pk=std::max(pk,fabsf(l[i]));if(!(fabsf(l[i])<1.2f))bad=true;}printf("%-24s %.1f dB picco %.2f cpu %.1f%% %s\n",PR[p].name,10*log10(s/2/N+1e-12),pk,100*el/8,bad?"ERR":"");char f[99];snprintf(f,99,"test/out_%s/%02d.wav",
#ifdef T_TASTI
  "tasti",
#else
  "tobe",
#endif
  p);wr(f,l,q);}
 int bad=0;for(int f:{44100,96000,192000}){E.init(f);Rng r;for(int b=0;b<5000;b++){int n=1+r.i(300);float a[300],l[300],q[300];int k=b/900;for(int i=0;i<n;i++)a[i]=k==0?r.b()*4:k==1?NAN:k==2?1e9f:k==3?0:.4f*sinf(i*.03f);if(b%5==0){int j=r.i(kNumIn);E.P_[j]=PI[j].mn+r.u()*(PI[j].mx-PI[j].mn);if(PI[j].opt)E.P_[j]=roundf(E.P_[j]);}
#ifdef T_TASTI
  uint8_t d[3]={uint8_t(r.i(4)?0x90:r.i(2)?0xB0:0xE0),uint8_t(r.i(128)),uint8_t(r.i(3)?r.i(128):0)};if(b%3==0)E.midi(d,3);(void)a;E.process(l,q,n);
#else
  E.process(a,a,l,q,n);
#endif
  for(int i=0;i<n;i++)if(!(fabsf(l[i])<1.2f)||!(fabsf(q[i])<1.2f))bad++;}}printf("fuori scala %d\n",bad);}
