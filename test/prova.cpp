#include "../src/engine.hpp"
#include <cstdio>
#include <chrono>
#include <string>
using namespace tb;typedef std::vector<float> V;
static V rd(const std::string&f){FILE*p=fopen(f.c_str(),"rb");if(!p){printf("manca %s\n",f.c_str());exit(1);}fseek(p,0,SEEK_END);long n=ftell(p);std::vector<char>b(n);fseek(p,0,0);if(!fread(b.data(),1,n,p))exit(1);fclose(p);long i=12;while(memcmp(&b[i],"data",4))i+=8+*(int*)&b[i+4];int m=*(int*)&b[i+4]/4;V o(m);memcpy(o.data(),&b[i+8],m*4);return o;}
static void wr(const std::string&f,const V&l,const V&r){FILE*p=fopen(f.c_str(),"wb");int n=l.size();unsigned h[]={0x46464952,36u+n*8,0x45564157,0x20746d66,16,0x00020003,48000,384000,0x00200008,0x61746164,(unsigned)n*8};fwrite(h,4,11,p);for(int i=0;i<n;i++){fwrite(&l[i],4,1,p);fwrite(&r[i],4,1,p);}fclose(p);}
int main(int c,char**v){int fs=c>1?atoi(v[1]):48000;V di[4]={rd("test/di/c0.wav"),rd("test/di/c1.wav"),rd("test/di/c2.wav"),rd("test/di/c3.wav")};
 
 static const int CM[]={0,1,2,2,3,3};const char*OD="test/out_herta";
 for(int p=0;p<NPR;p++){V x=di[CM[PR[p].cat]];x.resize(x.size()+fs,0.f);Engine E;E.init(fs);presetValues(p,E.P_);V l(x.size()),r(l);auto a=std::chrono::steady_clock::now();for(size_t i=0;i<x.size();i+=128){int n=std::min<size_t>(128,x.size()-i);E.process(&x[i],&x[i],&l[i],&r[i],n);}double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count();double s=0;float pk=0;bool bad=false;for(size_t i=0;i<l.size();i++){s+=l[i]*l[i]+r[i]*r[i];pk=std::max(pk,std::max(fabsf(l[i]),fabsf(r[i])));if(!(fabsf(l[i])<4))bad=true;}
  printf("%d|%.1f|%.2f|%.1f|%s|%s\n",p,10*log10(s/2/l.size()+1e-12),pk,100*el*fs/x.size(),PR[p].name,bad?"NAN":"");if(fs==48000){char f[99];snprintf(f,99,"%s/%02d.wav",OD,p);wr(f,l,r);}}}
