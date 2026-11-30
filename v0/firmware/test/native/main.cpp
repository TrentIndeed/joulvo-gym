#include "control_core.h"
#include "cansimple.h"
#include "wire_protocol.h"
#include <cassert>
#include <cstdio>
#include <limits>
using namespace kinetiq;
int checks=0;
#define CHECK(x) do { checks++; if(!(x)){std::fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;} } while(0)
Limits validLimits(){Limits l;l.testingMaxForceLb=100;/* Test fixture for legacy high-load cases only. */l.commissioned=true;l.radiusM=.02f;l.maxForceLb=10;l.maxTorqueNm=1;
 l.maxTravelM=2;l.maxSpeedMps=2;l.minVoltage=20;l.maxVoltage=52;l.maxMotorC=65;l.maxFetC=75;
 l.payoutSign=1;l.rampLbPerSecond=10;return l;}
void fresh(Controller& c,uint32_t now,uint8_t axis=1){auto& f=c.feedback;
 f.seenHeartbeat=f.seenEncoder=f.seenBus=f.seenTemp=f.seenError=f.versionOk=f.watchdogEnabled=true;
 f.motorThermistorEnabled=true;f.thermistorEnableAt=now;
 f.heartbeatAt=f.encoderAt=f.busAt=f.tempAt=f.errorAt=f.versionAt=f.watchdogEnableAt=f.watchdogTimeoutAt=now;
 f.axisState=axis;f.voltage=48;f.motorC=30;f.fetC=30;f.watchdogSeconds=.25f;}
Controller running(uint32_t now=100){Controller c(validLimits());fresh(c,now);c.markZero();
 Profile p;p.targetLb=10;c.configure(p);c.arm(now,true);fresh(c,now+1,8);c.tick(now+1,.001f,true);return c;}
int main(){
 {JsonDocument d;Profile p;
  deserializeJson(d,R"({"v":1,"seq":1,"op":"configure","profile":{"mode":"standard","returnMode":"same","targetLb":10,"intensityPercent":25,"travelM":0.8,"repTarget":12}})");
  CHECK(validEnvelope(d.as<JsonVariantConst>()));CHECK(parseProfile(d["profile"],p));
  d["v"]=true;CHECK(!validEnvelope(d.as<JsonVariantConst>()));d["v"]=1;
  d["seq"]=true;CHECK(!validEnvelope(d.as<JsonVariantConst>()));d["seq"]=-1;CHECK(!validEnvelope(d.as<JsonVariantConst>()));
  d["seq"]=1;d["profile"]["targetLb"]=true;CHECK(!parseProfile(d["profile"],p));
  d["profile"]["targetLb"]="10";CHECK(!parseProfile(d["profile"],p));d["profile"]["targetLb"]=10;
  d["profile"]["repTarget"]=true;CHECK(!parseProfile(d["profile"],p));d["profile"]["repTarget"]=2.5;CHECK(!parseProfile(d["profile"],p));
  d["profile"]["repTarget"]=1;d["profile"]["travelM"]=nullptr;CHECK(!parseProfile(d["profile"],p));
 }
 CHECK(multiplier(Mode::Chain,.5f,false,50)==1.25f);
 CHECK(std::fabs(multiplier(Mode::Band,.5f,false,50)-1.10882f)<.001f);
 CHECK(multiplier(Mode::ReverseChain,1,false,50)==1);
 CHECK(multiplier(Mode::Eccentric,.5f,true,50)==1.5f);
 CHECK(multiplier(Mode::Eccentric,.5f,false,50)==1);
 Controller disabled(Limits{});CHECK(!disabled.arm(100,true));CHECK(disabled.state==State::Fault);
 CHECK(validLimits().valid());
 {auto l=validLimits();l.radiusM=std::numeric_limits<float>::quiet_NaN();CHECK(!l.valid());}
 {auto l=validLimits();l.maxVoltage=58;CHECK(!l.valid());}
 {Controller c(validLimits());fresh(c,100);CHECK(!c.arm(100,true));CHECK(!strcmp(c.fault,"reference_required"));}
 {Controller c(validLimits());fresh(c,100);c.markZero();CHECK(c.referenced);
  CHECK(!c.arm(100,false));CHECK(c.state==State::Fault);CHECK(!c.reset(100,false));CHECK(c.reset(100,true));CHECK(c.state==State::Disarmed);}
 {Controller c(validLimits());fresh(c,100);c.markZero();Profile p;p.targetLb=11;CHECK(!c.configure(p));
  p.targetLb=std::numeric_limits<float>::infinity();CHECK(!c.configure(p));p.targetLb=1;p.travelM=3;CHECK(!c.configure(p));}
 {auto c=running();CHECK(c.state==State::Running);CHECK(!c.configure(Profile{}));
  fresh(c,900,8);c.tick(900,.001f,true);CHECK(!strcmp(c.fault,"host_timeout"));CHECK(c.forceLb==0);
  c.heartbeat(901);fresh(c,901,8);c.tick(901,.001f,true);CHECK(c.state==State::Fault);}
 {auto c=running();c.heartbeat(400);c.tick(400,.001f,true);CHECK(!strcmp(c.fault,"stale_can"));}
 {auto c=running();fresh(c,102,8);c.feedback.seenTemp=false;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"stale_can"));}
 {auto c=running();fresh(c,102,8);c.feedback.watchdogEnabled=false;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"drive_watchdog"));}
 {auto c=running();fresh(c,102,8);c.feedback.motorThermistorEnabled=false;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"motor_thermistor_disabled"));}
 {auto c=running();fresh(c,102,8);c.feedback.watchdogSeconds=.5f;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"drive_watchdog"));}
 {auto c=running();fresh(c,102,8);c.feedback.versionOk=false;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"drive_version"));}
 {auto c=running();fresh(c,102,8);c.feedback.voltage=55;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"bus_voltage"));}
 {auto c=running();fresh(c,102,8);c.feedback.motorC=std::numeric_limits<float>::quiet_NaN();c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"invalid_feedback"));}
 {auto c=running();fresh(c,102,8);c.feedback.motorC=66;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"temperature"));}
 {auto c=running();fresh(c,102,8);c.feedback.turnsPerSecond=20;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"overspeed"));}
 {auto c=running();fresh(c,102,8);c.feedback.turns=1;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"encoder_jump"));}
 {auto c=running();fresh(c,102,8);c.feedback.turns=20;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"travel_limit"));}
 {auto c=running();fresh(c,102,8);c.feedback.axisError=1;c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"drive_fault"));}
 {auto c=running();fresh(c,102,1);c.tick(102,.001f,true);CHECK(!strcmp(c.fault,"drive_disarmed"));}
 {auto c=running();fresh(c,102,8);c.tick(102,.001f,false);CHECK(!strcmp(c.fault,"stop_loop_open"));}
 {auto c=running();c.tick(102,.03f,true);CHECK(!strcmp(c.fault,"control_deadline"));}
 // A full return counts immediately, without demanding another pull. Minor
 // reversals below 50 mm must not count; stop/arm retains, reset clears counts.
 {auto c=running();uint32_t t=102;
  auto move=[&](float position,float velocity){fresh(c,t,8);c.heartbeat(t);c.feedback.turns=position/(PI2*.02f);
   c.feedback.turnsPerSecond=velocity/(PI2*.02f);auto out=c.tick(t,.01f,true);t+=10;return out;};
  for(int i=1;i<=50;i++){auto out=move(i*.01f,1);CHECK(out.torqueNm<=0);CHECK(c.state==State::Running);}
  CHECK(c.forceLb<=5.01f);CHECK(c.reps==0);
  for(int i=49;i>=0;i--)move(i*.01f,-1);
  CHECK(c.reps==1);CHECK(c.forceLb==0);CHECK(c.averageRepM>.45f);
  for(int i=1;i<=3;i++)move(i*.005f,.5f);for(int i=2;i>=0;i--)move(i*.005f,-.5f);
  CHECK(c.reps==1);c.stop();CHECK(c.reps==1);fresh(c,t,1);c.feedback.turnsPerSecond=0;
  CHECK(c.arm(t,true));CHECK(c.reps==1);c.stop();CHECK(c.reset(t,true));CHECK(c.reps==0);
 }
 {auto c=running();c.profile.repTarget=1;uint32_t t=102;
  for(int i=1;i<=60;i++){fresh(c,t,8);c.heartbeat(t);float pos=i<=30?i*.01f:(60-i)*.01f;
   c.feedback.turns=pos/(PI2*.02f);c.feedback.turnsPerSecond=(i<=30?1:-1)/(PI2*.02f);
   c.tick(t,.01f,true);t+=10;}
  CHECK(c.reps==1);CHECK(c.state==State::Disarmed);CHECK(c.forceLb==0);
 }
 // CAN codec: actual endian vectors, wrong-node/short/remote rejection, pinned version.
 {uint8_t d[8]={};putFloat(d,-1.25f);CHECK(d[0]==0&&d[1]==0&&d[2]==0xa0&&d[3]==0xbf);CHECK(readFloat(d)==-1.25f);
  Feedback f;CHECK(canId(3,14)==110);CHECK(!decode(f,3,canId(2,9),d,8,false,false,100,1,2));
  CHECK(!decode(f,3,canId(3,9),d,4,false,false,100,1,2));CHECK(!decode(f,3,canId(3,9),d,8,false,true,100,1,2));
  putFloat(d+4,2.5f);CHECK(decode(f,3,canId(3,9),d,8,false,false,100,1,2));CHECK(f.turns==-1.25f&&f.turnsPerSecond==2.5f);
  uint8_t v[8]={2,0,0,0,0,6,12,0};decode(f,3,canId(3,0),v,8,false,false,100,1,2);CHECK(f.versionOk);
  v[6]=11;decode(f,3,canId(3,0),v,8,false,false,100,1,2);CHECK(!f.versionOk);
  uint8_t s[8]={0,5,0,0,1,0,0,0};CHECK(decode(f,3,canId(3,5),s,5,false,false,100,5,6));CHECK(f.watchdogEnabled);
  s[1]=6;putFloat(s+4,.25f);CHECK(decode(f,3,canId(3,5),s,8,false,false,100,5,6));CHECK(f.watchdogSeconds==.25f);
  s[1]=7;s[4]=1;CHECK(decode(f,3,canId(3,5),s,5,false,false,100,5,6,7));CHECK(f.motorThermistorEnabled);
 }
 {auto c=running();c.stop();c.tick(500,.001f,true);CHECK(!c.referenced);}
 {auto c=running();c.trip("test");CHECK(!c.referenced);}
 // uint32 milliseconds wrap is intentional and must preserve the watchdog.
 {uint32_t t=0xffffff00u;auto c=running(t);fresh(c,100,8);c.heartbeat(100);CHECK(c.tick(100,.001f,true).torqueNm==0);CHECK(c.state==State::Running);}
 // Advanced force requests retain all inherited safety checks and hard bounds.
 {auto c=running();fresh(c,102,8);c.heartbeat(102);c.feedback.turns=.005f/(PI2*.02f);
  c.tick(102,.001f,true,10000);CHECK(c.state==State::Running);CHECK(c.forceLb>0);CHECK(c.forceLb<=c.limits.maxForceLb);
  c.tick(103,.001f,true,0);CHECK(c.forceLb==0);}
 {auto c=running();c.tick(102,.001f,true,std::numeric_limits<float>::quiet_NaN());CHECK(c.state==State::Fault);CHECK(c.forceLb==0);}
 {auto c=running();c.tick(102,.001f,true,-.5f);CHECK(c.state==State::Fault);}
 {auto c=running();c.tick(102,.001f,false,10);CHECK(c.state==State::Fault);CHECK(c.forceLb==0);}
 std::printf("PASS %d native firmware assertions\n",checks);return 0;
}
