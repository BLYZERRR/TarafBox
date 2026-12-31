#include "DistrhoPlugin.hpp"
#if defined(__SSE__)
#include <xmmintrin.h>
#endif
#include "engine.hpp"
START_NAMESPACE_DISTRHO
class TarafBox:public Plugin{
 tb::Engine e;
public:
 TarafBox():Plugin(kNumAll,NPR,0){e.init((float)getSampleRate());loadProgram(0);}
protected:
 const char*getLabel()const override{return "TarafBox";}
 const char*getDescription()const override{return "Chitarra che diventa un'intera taraf: ampli, effetti, strumenti e jam";}
 const char*getMaker()const override{return "TarafBox";}
 const char*getLicense()const override{return "GPL-3.0";}
 uint32_t getVersion()const override{return d_version(2,1,0);}
 void initParameter(uint32_t i,Parameter&p)override{const PInfo&q=PI[i];p.hints=i>=kNumIn?kParameterIsOutput:kParameterIsAutomatable;p.name=q.name;p.symbol=q.id;p.unit=q.unit;p.ranges.min=q.mn;p.ranges.max=q.mx;p.ranges.def=q.def;
  if(q.opt){p.hints|=kParameterIsInteger;if(q.nopt==2&&q.opt==oOnOff)p.hints|=kParameterIsBoolean;ParameterEnumerationValue*v=new ParameterEnumerationValue[q.nopt];for(int k=0;k<q.nopt;k++){v[k].value=q.mn+k;v[k].label=q.opt[(int)q.mn+k>=10&&q.opt==oInst?9:(q.opt==oInst?(int)q.mn+k:k)];}p.enumValues.count=q.opt==oInst&&q.mn>0?q.nopt-1:q.nopt;p.enumValues.values=v;p.enumValues.restrictedMode=true;}}
 void initProgramName(uint32_t i,String&n)override{n=PR[i].name;}
 float getParameterValue(uint32_t i)const override{return e.P_[i];}
 void setParameterValue(uint32_t i,float v)override{if(i<kNumIn&&v==v)e.P_[i]=PI[i].opt?roundf(tb::clampf(v,PI[i].mn,PI[i].mx)):tb::clampf(v,PI[i].mn,PI[i].mx);}
 void loadProgram(uint32_t i)override{if(i<(uint32_t)NPR)presetValues(i,e.P_);}
 void sampleRateChanged(double s)override{float k[kNumIn];memcpy(k,e.P_,sizeof k);e.init((float)s);memcpy(e.P_,k,sizeof k);}
 void run(const float**in,float**out,uint32_t n)override{
#if defined(__SSE__)
  _mm_setcsr(_mm_getcsr()|0x8040);
#elif defined(__aarch64__)
  {uint64_t f;__asm__ volatile("mrs %0, fpcr":"=r"(f));__asm__ volatile("msr fpcr, %0"::"r"(f|(1ull<<24)));}
#endif
  const TimePosition&t=getTimePosition();e.hostPlay=t.playing&&t.bbt.valid;if(e.hostPlay){e.hostBpm=(float)t.bbt.beatsPerMinute;e.hostBeat=(t.bbt.bar-1)*(double)t.bbt.beatsPerBar+(t.bbt.beat-1)+t.bbt.tick/t.bbt.ticksPerBeat;}
  e.process(in[0],in[1],out[0],out[1],(int)n);}
};
Plugin*createPlugin(){return new TarafBox();}
END_NAMESPACE_DISTRHO
