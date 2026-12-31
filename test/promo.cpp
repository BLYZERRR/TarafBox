#define main main2
#include "prova.cpp"
#undef main
static int pre(const char*n){for(int i=0;i<NPR;i++)if(!strcmp(PR[i].name,n))return i;printf("manca %s\n",n);exit(1);}
static void go(const char*n,const char*di,const char*out,bool sw=false){V x=rd(std::string("test/di/")+di+".wav");Engine E;E.init(48000);presetValues(pre(n),E.P_);V l(x.size()),r(l);for(size_t i=0;i<x.size();i+=160){int m=std::min<size_t>(160,x.size()-i);if(sw){float t=i/(float)x.size();E.P_[pMic]=roundf(50*(.5f-.5f*cosf(t*12.566f)))/50;}E.process(&x[i],&x[i],&l[i],&r[i],m);}wr(std::string("/tmp/")+out+".wav",l,r);}
int main(){go("Gravità Zero","p0","m0");go("Ballo Lento","p1","m1");go("Texas al Tramonto","p2","m2");go("Lead di Velluto","p3","m3");go("Solista Rubino","p4","m4");go("Vibe Subacqueo","p5","m5");go("Gravità Zero","p6","m6",true);go("Fiducia Cieca","p7","m7");}
