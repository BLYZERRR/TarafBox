#include <cstdio>
static FILE*KF=nullptr;static long KS=0;
#define TB_TRACE(m) if(KF)fprintf(KF,"%.4f %.2f\n",KS/48000.,m)
#define main main2
#include "render2.cpp"
#undef main
int main(int c,char**v){for(int k=1;k<c;k++){V x=rd(std::string("/tmp/d")+v[k]+".wav");float pk=0;for(float q:x)pk=std::max(pk,fabsf(q));for(float&q:x)q*=.5f/pk;Engine E;E.init(48000);E.P_[pInst]=1;V l(240),r(240);KF=fopen((std::string("/tmp/k")+v[k]).c_str(),"w");FILE*f=fopen((std::string("/tmp/t")+v[k]).c_str(),"w");for(size_t i=0;i+240<=x.size();i+=48){KS=i;E.process(&x[i],&x[i],&l[0],&r[0],48);if(i%240==0)fprintf(f,"%.4f %.2f\n",(i+48)/48000.,E.P_[oNote]);}fclose(f);fclose(KF);}}
