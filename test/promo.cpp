#define main main2
#include "render2.cpp"
#undef main
static int pre(const char*n){for(int i=0;i<NPR;i++)if(!strcmp(PR[i].name,n))return i;printf("manca %s\n",n);exit(1);}
static void go(const char*n,const char*di,const char*out,std::vector<KV> ex={}){float pv[kNumAll];presetValues(pre(n),pv);for(auto&k:ex)pv[k.p]=k.v;V x=rd(std::string("test/di/")+di+".wav");Engine E;E.init(48000);memcpy(E.P_,pv,4*kNumIn);V l(x.size()),r(l);FILE*f=fopen((std::string("/tmp/")+out+".st").c_str(),"w");for(size_t i=0;i<x.size();i+=160){int m=std::min<size_t>(160,x.size()-i);E.process(&x[i],&x[i],&l[i],&r[i],m);fprintf(f,"%f %f %f %f\n",i/48000.,E.P_[oStep],E.P_[oSolo],E.P_[oNote]);}fclose(f);wr(std::string("/tmp/")+out+".wav",l,r);}
int main(){go("Sogno Texano","vera","g0");go("Valvole in Fiamme","vera","g1");go("Miele Caldo","vera","g2");go("Pioggia Viola","vera","g3");
 go("Sussurro Sax","vera","n1");go("Țambal Lăutăresc","vera","n2");go("Ciocârlia","vera","n3");go("Violino Tzigano","vera","n5");go("Blues Club, 2 di Notte","vera_jam","n4",{{pMinor,1},{pKey,10},{pBpm,93.4f},{pSoloMode,1},{pSoloInst,1}});}
