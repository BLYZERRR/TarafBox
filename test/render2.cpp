#include "../src/engine.hpp"
#include <cstdio>
#include <chrono>
#include <string>
using namespace tb;typedef std::vector<float> V;
static V rd(const std::string&f){FILE*p=fopen(f.c_str(),"rb");if(!p){printf("manca %s\n",f.c_str());exit(1);}fseek(p,0,SEEK_END);long n=ftell(p);std::vector<char>b(n);fseek(p,0,0);fread(b.data(),1,n,p);fclose(p);long i=12;while(memcmp(&b[i],"data",4))i+=8+*(int*)&b[i+4];int m=*(int*)&b[i+4]/4;V o(m);memcpy(o.data(),&b[i+8],m*4);return o;}
static void wr(const std::string&f,const V&l,const V&r){FILE*p=fopen(f.c_str(),"wb");int n=l.size();unsigned h[]={0x46464952,36u+n*8,0x45564157,0x20746d66,16,0x00020003,48000,384000,0x00200008,0x61746164,(unsigned)n*8};fwrite(h,4,11,p);for(int i=0;i<n;i++){fwrite(&l[i],4,1,p);fwrite(&r[i],4,1,p);}fclose(p);}
static double rms(const V&a,const V&b){double s=0;for(size_t i=0;i<a.size();i++)s+=a[i]*a[i]+b[i]*b[i];return 10*log10(s/2/a.size()+1e-12);}
int main(int c,char**v){int fs=c>1?atoi(v[1]):48000;std::string D="test/di/";auto t0=std::chrono::steady_clock::now();Bank::get();printf("caricamento campioni %.2fs\n",std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count());
 V di[]={rd(D+"pulito.wav"),rd(D+"metal.wav"),rd(D+"lead.wav"),rd(D+"melodia.wav"),rd(D+"melodia_alta.wav"),rd(D+"hora.wav"),rd(D+"blues.wav")};
 for(int in=1;in<10;in++){Engine E;E.init(fs);E.P_[pInst]=in;E.P_[pReverb]=0;V x=di[3],l(x.size()),r(l);E.process(&x[0],&x[0],&l[0],&r[0],x.size());float pk=0;for(float q:l)pk=std::max(pk,fabsf(q));printf("%s %.1f/%.2f  ",oInst[in],rms(l,r),pk);}puts("");
 for(int st=0;st<8;st++){printf("%-13s",oStyle[st]);for(int k=0;k<4;k++){Engine E;E.init(fs);E.P_[pJam]=1;E.P_[pStyle]=st;E.P_[pSoloMode]=2;E.P_[pSoloInst]=1+st%9;int w[]={pDrums,pBassVol,pChords,pSoloVol};for(int j=0;j<4;j++)if(j!=k)E.P_[w[j]]=0;V z(fs*16,0.f),l(z),r(z);E.process(&z[0],&z[0],&l[0],&r[0],z.size());printf(" %s %.1f",(const char*[]){"batt","basso","acc","solo"}[k],rms(l,r));}puts("");}
 for(int p=0;p<NPR;p++){float pv[kNumAll];presetValues(p,pv);bool jam=pv[pJam]>.5f;int d=jam?(pv[pStyle]==1||pv[pStyle]==6?6:pv[pStyle]==3||pv[pStyle]==4?5:4):PR[p].cat==3?(pv[pAmp]==2?2:0):PR[p].cat==1?(pv[pInst]==5||pv[pInst]==4||pv[pInst]==1?4:3):pv[pAmp]==3?1:pv[pAmp]==2?2:0;V x=di[d];x.resize(jam?fs*30:x.size()+fs*1.5,0.f);
  Engine E;E.init(fs);memcpy(E.P_,pv,sizeof(float)*kNumIn);V l(x.size()),r(l);auto a=std::chrono::steady_clock::now();int solo=0;for(size_t i=0;i<x.size();i+=128){int n=std::min<size_t>(128,x.size()-i);E.process(&x[i],&x[i],&l[i],&r[i],n);solo+=E.solo.held;}double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count();float pk=0;bool bad=false;for(size_t i=0;i<l.size();i++){pk=std::max(pk,std::max(fabsf(l[i]),fabsf(r[i])));if(!(fabsf(l[i])<4))bad=true;}
  printf("%2d %6.1fdB pk%.2f cpu%4.1f%% solo%2.0f%% %s%s\n",p,rms(l,r),pk,100*el*fs/x.size(),100.*solo*128/x.size(),PR[p].name,bad?" NAN":"");char f[99];snprintf(f,99,"test/out/%02d.wav",p);if(fs==48000)wr(f,l,r);}
}
