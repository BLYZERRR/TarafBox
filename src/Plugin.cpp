#include "DistrhoPlugin.hpp"
#if defined(__SSE__)
#include <xmmintrin.h>
#endif
#if defined(PROD_JAM)
 #include "jam.hpp"
 typedef tb::Jam Motore;
#elif defined(PROD_TASTI)
 #include "tasti.hpp"
 typedef tb::Tasti Motore;
#elif defined(PROD_TOBE)
 #include "tobe.hpp"
 typedef tb::Tobe Motore;
#elif defined(PROD_VOCE)
 #include "voce.hpp"
 typedef tb::Voce Motore;
#else
 #include "engine.hpp"
 #include "irload.hpp"
 typedef tb::Engine Motore;
#endif
#include <string>
START_NAMESPACE_DISTRHO
class AmpPlugin:public Plugin{
 Motore e;
public:
 AmpPlugin():Plugin(kNumAll,NPR,DISTRHO_PLUGIN_WANT_STATE){e.init((float)getSampleRate());loadProgram(0);lat();}
 void lat(){
#ifdef PROD_VOCE
  setLatency(e.latency());
#endif
 }
protected:
 const char*getLabel()const override{return DISTRHO_PLUGIN_NAME;}
 const char*getDescription()const override{return 
#ifdef PROD_VOCE
  L("Canale voce completo","Canal complet pentru voce")
#elif defined(PROD_JAM)
  L("La band che ti segue","Trupa care te urmează")
#elif defined(PROD_TASTI)
  L("Tastiere e basso digitale","Clape și bas digital")
#elif defined(PROD_TOBE)
  L("Mix completo per batteria","Mix complet pentru tobe")
#else
  L("Ampli, pedali e casse per chitarra","Amplificatoare, pedale și boxe pentru chitară")
#endif
 ;}
 const char*getMaker()const override{return DISTRHO_PLUGIN_NAME;}
 const char*getLicense()const override{return "GPL-3.0";}
 uint32_t getVersion()const override{return d_version(4,1,0);}
 void initParameter(uint32_t i,Parameter&p)override{const PInfo&q=PI[i];p.hints=i>=kNumIn?kParameterIsOutput:kParameterIsAutomatable;p.name=q.name;p.symbol=q.id;p.unit=q.unit;p.ranges.min=q.mn;p.ranges.max=q.mx;p.ranges.def=q.def;
  if(q.opt){p.hints|=kParameterIsInteger;if(q.nopt==2&&q.opt==oOnOff)p.hints|=kParameterIsBoolean;ParameterEnumerationValue*v=new ParameterEnumerationValue[q.nopt];for(int k=0;k<q.nopt;k++){v[k].value=q.mn+k;v[k].label=q.opt[k];}p.enumValues.count=q.nopt;p.enumValues.values=v;p.enumValues.restrictedMode=true;}}
#ifndef PROD_RACK
 // IR dell'utente: si legge fuori dal thread audio e si scambia un puntatore
 std::string irPath;tb::Cab::User irA,irB;bool irFlip=false;
 void initState(uint32_t,State&s)override{s.key="ir";s.label=L("Risposta cassa (WAV)","Răspuns boxă (WAV)");s.hints=kStateIsFilenamePath;s.defaultValue="";}
 String getState(const char*k)const override{return String(strcmp(k,"ir")?"":irPath.c_str());}
 void setState(const char*k,const char*x)override{if(strcmp(k,"ir"))return;irPath=x?x:"";if(irPath.empty()){e.cab.user=nullptr;e.cab.uver++;return;}tb::Cab::User&u=irFlip?irA:irB;if(tb::loadIR(irPath.c_str(),u.h,tb::Cab::N)){irFlip=!irFlip;e.cab.user=&u;e.cab.uver++;e.P_[pCab]=5;}}
#else
 
#endif
 void initProgramName(uint32_t i,String&n)override{n=PR[i].name;}
 float getParameterValue(uint32_t i)const override{return e.P_[i];}
 void setParameterValue(uint32_t i,float v)override{if(i<kNumIn&&v==v)e.P_[i]=PI[i].opt?roundf(tb::clampf(v,PI[i].mn,PI[i].mx)):tb::clampf(v,PI[i].mn,PI[i].mx);}
 void loadProgram(uint32_t i)override{if(i<(uint32_t)NPR)presetValues(i,e.P_);}
 void sampleRateChanged(double s)override{float k[kNumIn];memcpy(k,e.P_,sizeof k);e.init((float)s);memcpy(e.P_,k,sizeof k);e.first=true;lat();}
#if DISTRHO_PLUGIN_WANT_MIDI_INPUT
 void run(const float**,float**out,uint32_t n,const MidiEvent*ev,uint32_t ne)override{
#else
 void run(const float**in,float**out,uint32_t n)override{
#endif
#if defined(__SSE__)
  _mm_setcsr(_mm_getcsr()|0x8040);
#elif defined(__aarch64__)
  {uint64_t f;__asm__ volatile("mrs %0, fpcr":"=r"(f));__asm__ volatile("msr fpcr, %0"::"r"(f|(1ull<<24)));}
#endif
  
#if DISTRHO_PLUGIN_WANT_MIDI_INPUT
  uint32_t t=0;for(uint32_t i=0;i<ne;i++){uint32_t f=std::min(ev[i].frame,n);if(f>t){e.process(out[0]+t,out[1]+t,(int)(f-t));t=f;}if(ev[i].size<=MidiEvent::kDataSize)e.midi(ev[i].data,(int)ev[i].size);}
  if(t<n)e.process(out[0]+t,out[1]+t,(int)(n-t));}
#else
#ifdef PROD_JAM
  {const TimePosition&t=getTimePosition();const bool ok=t.bbt.valid&&t.bbt.ticksPerBeat>0&&t.bbt.beatsPerBar>0;double pq=0;if(ok)pq=((t.bbt.bar-1)*(double)t.bbt.beatsPerBar+(t.bbt.beat-1)+t.bbt.tick/t.bbt.ticksPerBeat)*4./(t.bbt.beatType>0?t.bbt.beatType:4);e.setTransport(t.playing&&ok,pq,ok?t.bbt.beatsPerMinute:0);}
#endif
  e.process(in[0],in[1],out[0],out[1],(int)n);}
#endif
};
Plugin*createPlugin(){return new AmpPlugin();}
END_NAMESPACE_DISTRHO
