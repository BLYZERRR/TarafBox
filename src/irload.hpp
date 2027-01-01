// Lettura di una risposta all'impulso WAV: 16/24/32 bit interi e 32/64 virgola mobile, qualunque frequenza
#pragma once
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <vector>
#if defined(_WIN32)
 #include <windows.h>
#endif
namespace tb{
inline FILE* openU8(const char*f){
#if defined(_WIN32)
 wchar_t w[2048];if(!MultiByteToWideChar(CP_UTF8,0,f,-1,w,2048))return nullptr;return _wfopen(w,L"rb");
#else
 return fopen(f,"rb");
#endif
}
inline bool loadIR(const char*path,float*out,int N){
 FILE*p=openU8(path);if(!p)return false;std::vector<uint8_t>b;{uint8_t t[65536];size_t n;while((n=fread(t,1,sizeof t,p))>0&&b.size()<(64u<<20))b.insert(b.end(),t,t+n);}fclose(p);
 if(b.size()<44||memcmp(&b[0],"RIFF",4)||memcmp(&b[8],"WAVE",4))return false;
 auto u16=[&](size_t i){return uint32_t(b[i]|b[i+1]<<8);};auto u32=[&](size_t i){return uint32_t(b[i])|uint32_t(b[i+1])<<8|uint32_t(b[i+2])<<16|uint32_t(b[i+3])<<24;};
 int fmt=0,ch=0,bits=0;double sr=0;size_t d0=0,dn=0;
 for(size_t i=12;i+8<=b.size();){size_t n=u32(i+4),q=i+8;if(!memcmp(&b[i],"fmt ",4)&&n>=16&&q+16<=b.size()){fmt=u16(q);ch=u16(q+2);sr=u32(q+4);bits=u16(q+14);if(fmt==0xFFFE&&n>=26&&q+26<=b.size())fmt=u16(q+24);}else if(!memcmp(&b[i],"data",4)){d0=q;dn=n<b.size()-q?n:b.size()-q;break;}i=q+n+(n&1);}
 const int by=bits/8;if(!d0||ch<1||ch>16||sr<8000||sr>400000||by<2||by>8||(fmt!=1&&fmt!=3))return false;
 size_t fr=dn/(by*ch);if(fr<8)return false;if(fr>(size_t)(sr*2))fr=(size_t)(sr*2);std::vector<float>x(fr);
 for(size_t i=0;i<fr;i++){const uint8_t*s=&b[d0+i*by*ch];double y=0;if(fmt==3&&by==4){float f;memcpy(&f,s,4);y=f;}else if(fmt==3&&by==8)memcpy(&y,s,8);else if(by==2)y=int16_t(s[0]|s[1]<<8)/32768.;else if(by==3)y=int32_t(uint32_t(s[0])<<8|uint32_t(s[1])<<16|uint32_t(s[2])<<24)/2147483648.;else if(by==4)y=int32_t(uint32_t(s[0])|uint32_t(s[1])<<8|uint32_t(s[2])<<16|uint32_t(s[3])<<24)/2147483648.;if(!(fabs(y)<1e3))y=0;x[i]=(float)y;}
 float pk=0;for(float v:x)pk=fabsf(v)>pk?fabsf(v):pk;if(pk<1e-7f)return false;
 size_t st=0;while(st<fr&&fabsf(x[st])<pk*.01f)st++;st=st>2?st-2:0; // via il silenzio iniziale: niente ritardo
 const double r=sr/48000.;const int H=16;const double fc=r>1?1/r:1;
 for(int i=0;i<N;i++){double c=st+i*r,s=0;int k0=(int)floor(c)-int(H*(r>1?r:1)),k1=(int)floor(c)+1+int(H*(r>1?r:1));for(int k=k0;k<=k1;k++){if(k<(int)st||k>=(int)fr)continue;double t=(c-k)*fc,w=t/H;if(fabs(w)>=1)continue;s+=x[k]*(fabs(t)<1e-9?1:sin(M_PI*t)/(M_PI*t))*(.5+.5*cos(M_PI*w))*fc;}out[i]=(float)s;}
 const int F=N/4;for(int i=0;i<F;i++)out[N-F+i]*=.5f+.5f*cosf((float)M_PI*i/F);
 // stesso volume delle casse interne: energia pesata su rumore da chitarra (passa basso 2 kHz, passa alto 120 Hz)
 double e=0;float l=0,h=0;const float al=1-expf(-2*(float)M_PI*2000/48000),ah=1-expf(-2*(float)M_PI*120/48000);for(int i=0;i<N;i++){l+=al*(out[i]-l);h+=ah*(l-h);e+=(l-h)*(l-h);}
 if(e<1e-20)return false;const float g=(float)(IRREF/sqrt(e));for(int i=0;i<N;i++)out[i]*=g;return true;}
}
