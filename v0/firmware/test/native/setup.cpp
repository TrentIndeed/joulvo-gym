#include "control_core.h"
#include "commissioning.h"
#include <cstdio>
#include <limits>
using namespace kinetiq;
int checks=0;
#define CHECK(x) do {checks++;if(!(x)){std::fprintf(stderr,"FAIL setup line %d: %s\n",__LINE__,#x);return 1;}}while(0)
Limits limits(){Limits l;l.commissioned=true;l.homingEnabled=true;l.radiusM=.02f;l.maxForceLb=30;l.maxTorqueNm=1;
 l.maxTravelM=2;l.maxSpeedMps=1;l.minVoltage=20;l.maxVoltage=52;l.maxMotorC=65;l.maxFetC=75;l.payoutSign=1;l.rampLbPerSecond=1;return l;}
void fresh(Controller& c,uint32_t t,uint8_t axis=8){auto& f=c.feedback;
 f.seenHeartbeat=f.seenEncoder=f.seenBus=f.seenTemp=f.seenError=f.versionOk=f.watchdogEnabled=f.motorThermistorEnabled=true;
 f.heartbeatAt=f.encoderAt=f.busAt=f.tempAt=f.errorAt=f.versionAt=f.watchdogEnableAt=f.watchdogTimeoutAt=f.thermistorEnableAt=t;
 f.axisState=axis;f.voltage=48;f.motorC=f.fetC=30;f.watchdogSeconds=.25f;c.heartbeat(t);}
// Find zero has no button: begin at t=100 (idle, still), closed loop reported at t=110.
Controller home(Limits l=limits()){Controller c(l);fresh(c,100,1);c.beginHome(100,true);fresh(c,110);c.tick(110,.01f,true);return c;}
// Synthetic cable: reel in at v m/s (positive = inward) for up to n 10 ms ticks while homing.
void reel(Controller& c,uint32_t& t,float& inM,float v,int n){
 for(int i=0;i<n&&c.homing;i++){t+=10;inM+=v*.01f;fresh(c,t);c.feedback.turns=-inM/(PI2*.02f);c.feedback.turnsPerSecond=-v/(PI2*.02f);c.tick(t,.01f,true);}}
int main(){
 CHECK(commissioning::limits().testingMaxForceLb==3);CHECK(!commissioning::limits().valid());CHECK(!commissioning::limits().homingEnabled);
 // Homing force is at or below the testing ceiling, in the shipped limits and the named constant.
 CHECK(homing::FORCE_LB<=3);CHECK(Controller(commissioning::limits()).homeForceLb()<=commissioning::limits().testingMaxForceLb);
 {Controller c(limits());CHECK(c.forceLimitLb()==3);CHECK(c.homeForceLb()==homing::FORCE_LB);Profile p;p.targetLb=4;CHECK(!c.configure(p));p.targetLb=3;CHECK(c.configure(p));}
 {auto l=limits();l.forceCalibrationScale=std::numeric_limits<float>::quiet_NaN();CHECK(!l.valid());l.forceCalibrationScale=2;CHECK(!l.valid());}
 // Starting Find zero: no button input exists; it needs commissioning, idle, still, fresh, stop loop closed.
 {Controller c(limits());fresh(c,100,1);CHECK(!c.beginHome(100,false));
  c.feedback.turnsPerSecond=.01f/(PI2*.02f);CHECK(!c.beginHome(100,true));c.feedback.turnsPerSecond=0;
  c.feedback.axisState=8;CHECK(!c.beginHome(100,true));c.feedback.axisState=1;
  CHECK(!c.beginHome(400,true));c.limits.homingEnabled=false;CHECK(!c.beginHome(100,true));c.limits.homingEnabled=true;
  c.markZero();CHECK(c.referenced);CHECK(c.beginHome(100,true));CHECK(c.homing);CHECK(!c.referenced);CHECK(c.state==State::Arming);
  CHECK(!c.beginHome(100,true));}
 // Arm is refused until a zero exists.
 {Controller c(limits());fresh(c,100,1);Profile p;p.targetLb=2;CHECK(c.configure(p));CHECK(!c.arm(100,true));
  CHECK(c.fault&&!strcmp(c.fault,"reference_required"));CHECK(c.state==State::Fault);CHECK(!c.referenced);}
 // The owner's method: reel in, the knot and carabiner stall at the exit, that stall is the zero.
 {auto c=home();uint32_t t=110;float in=0;CHECK(c.homing);CHECK(c.state==State::Running);
  reel(c,t,in,.01f,100);CHECK(c.homing);CHECK(!c.referenced);CHECK(c.forceLb<=.5f);CHECK(c.forceLb>.49f);
  {t+=10;in+=.0001f;fresh(c,t);c.feedback.turns=-in/(PI2*.02f);c.feedback.turnsPerSecond=-.01f/(PI2*.02f);
   auto out=c.tick(t,.01f,true);CHECK(std::fabs(out.torqueNm+.5f*NEWTONS_PER_LB*.02f)<1e-5f);CHECK(!out.requestIdle);}
  const float stallTurns=c.feedback.turns;
  reel(c,t,in,0,25);CHECK(c.homing);CHECK(!c.referenced); // 0.25 s still: not yet
  Output out{.5f,true,false};
  for(int i=0;i<10&&c.homing;i++){t+=10;fresh(c,t);c.feedback.turns=stallTurns;c.feedback.turnsPerSecond=0;out=c.tick(t,.01f,true);}
  CHECK(!c.homing);CHECK(c.referenced);CHECK(c.state==State::Disarmed);CHECK(!c.fault);
  CHECK(c.forceLb==0);CHECK(c.positionM==0);CHECK(c.reps==0);CHECK(c.zeroTurns==stallTurns);
  CHECK(out.torqueNm==0);CHECK(out.requestIdle);CHECK(!out.requestClosedLoop); // zero torque, idle
  t+=10;fresh(c,t,1);c.feedback.turns=stallTurns+.1f/(PI2*.02f);c.feedback.turnsPerSecond=0;c.tick(t,.01f,true);
  CHECK(std::fabs(c.positionM-.1f)<1e-4f);CHECK(c.referenced);
  Profile p;p.targetLb=2;CHECK(c.configure(p));CHECK(c.arm(t,true));CHECK(c.state==State::Arming);
  c.stop();CHECK(c.referenced); // a normal stop keeps the zero
  c.trip("test");CHECK(!c.referenced); // a fault clears it
 }
 // Losing feedback after a zero clears it (a drive reboot can move its encoder origin).
 {auto c=home();uint32_t t=110;float in=0;reel(c,t,in,.01f,100);reel(c,t,in,0,40);CHECK(c.referenced);
  c.tick(t+300,.01f,true);CHECK(!c.referenced);}
 // The stall must hold at the full homing force: a stall while the force is still rising is not the zero.
 {auto c=home();uint32_t t=110;float in=0;
  reel(c,t,in,.03f,40);CHECK(c.homing);CHECK(c.forceLb==0); // eased off above 0.02 m/s inward
  reel(c,t,in,0,70);CHECK(c.homing);CHECK(!c.referenced);CHECK(c.forceLb<.5f); // 0.7 s still at 0.35 lb
  reel(c,t,in,0,100);CHECK(!c.homing);CHECK(c.referenced);CHECK(!c.fault);}
 // A cable that cannot reel in at all (jam at the start, or already seated) faults; it is never a zero.
 {auto c=home();uint32_t t=110;float in=0;reel(c,t,in,0,400);
  CHECK(c.fault&&!strcmp(c.fault,"home_no_motion"));CHECK(!c.referenced);CHECK(!c.homing);CHECK(c.forceLb==0);}
 // Time limit: still creeping in after 30 s faults.
 {auto c=home();uint32_t t=110;float in=0;reel(c,t,in,.01f,3200);
  CHECK(c.fault&&!strcmp(c.fault,"home_timeout"));CHECK(!c.referenced);CHECK(c.forceLb==0);CHECK(in<.5f);}
 // Maximum homing travel: 0.5 m, or the commissioned travel when shorter.
 {auto c=home();uint32_t t=110;float in=0;reel(c,t,in,.04f,2000);
  CHECK(c.fault&&!strcmp(c.fault,"home_travel_limit"));CHECK(!c.referenced);CHECK(c.homeTravelM>.5f);CHECK(c.homeTravelM<.51f);}
 {auto l=limits();l.maxTravelM=.2f;auto c=home(l);uint32_t t=110;float in=0;reel(c,t,in,.04f,2000);
  CHECK(c.fault&&!strcmp(c.fault,"home_travel_limit"));CHECK(!c.referenced);CHECK(c.homeTravelM<.21f);}
 // Stop loop, stale feedback, drive faults, speed cap and direction all fault, never zero.
 {auto c=home();fresh(c,120);c.tick(120,.01f,false);CHECK(c.fault&&!strcmp(c.fault,"stop_loop_open"));CHECK(!c.referenced);CHECK(!c.homing);}
 {auto c=home();c.heartbeat(400);c.tick(400,.01f,true);CHECK(c.fault&&!strcmp(c.fault,"stale_can"));CHECK(!c.referenced);CHECK(!c.homing);}
 {auto c=home();fresh(c,120);c.feedback.axisError=1;c.tick(120,.01f,true);CHECK(c.fault&&!strcmp(c.fault,"drive_fault"));CHECK(!c.referenced);}
 {auto c=home();fresh(c,120,1);c.tick(120,.01f,true);CHECK(c.fault&&!strcmp(c.fault,"drive_disarmed"));CHECK(!c.referenced);}
 {auto c=home();fresh(c,120);c.feedback.turnsPerSecond=-.06f/(PI2*.02f);c.tick(120,.01f,true);CHECK(c.fault&&!strcmp(c.fault,"home_overspeed"));CHECK(!c.referenced);}
 {auto c=home();fresh(c,120);c.feedback.turns=.006f/(PI2*.02f);c.tick(120,.01f,true);CHECK(c.fault&&!strcmp(c.fault,"home_wrong_direction"));}
 // A zero set short (a snag that held like the exit): if the cable later goes 10 mm
 // inside it during a set, travel_limit faults and the zero is cleared.
 {auto c=home();uint32_t t=110;float in=0;reel(c,t,in,.01f,100);reel(c,t,in,0,40);CHECK(c.referenced);
  t+=10;fresh(c,t,1);Profile p;p.targetLb=2;CHECK(c.configure(p));CHECK(c.arm(t,true));
  t+=10;fresh(c,t);c.tick(t,.01f,true);CHECK(c.state==State::Running);
  for(int i=1;i<=20&&c.state==State::Running;i++){t+=10;fresh(c,t);c.feedback.turns=-(in+i*.001f)/(PI2*.02f);
   c.feedback.turnsPerSecond=-.1f/(PI2*.02f);c.tick(t,.01f,true);}
  CHECK(c.fault&&!strcmp(c.fault,"travel_limit"));CHECK(!c.referenced);}
 // Above 0.02 m/s inward the homing torque eases to zero.
 {auto c=home();fresh(c,120);c.feedback.turnsPerSecond=-.025f/(PI2*.02f);CHECK(c.tick(120,.01f,true).torqueNm==0);}
 // A lower testing ceiling lowers the homing force too; the stall still sets the zero.
 {auto l=limits();l.testingMaxForceLb=.3f;auto c=home(l);uint32_t t=110;float in=0;CHECK(c.homeForceLb()==.3f);
  reel(c,t,in,.01f,100);CHECK(c.forceLb<=.3f);CHECK(c.forceLb>.29f);reel(c,t,in,0,40);CHECK(c.referenced);}
 // A user stop ends Find zero without a zero and without a fault.
 {auto c=home();c.stop();CHECK(!c.homing);CHECK(!c.referenced);CHECK(c.state==State::Disarmed);CHECK(!c.fault);}
 {Controller c(limits());fresh(c,100,1);c.markZero();Profile p;p.targetLb=3;CHECK(c.configure(p));CHECK(c.arm(100,true));
  for(uint32_t t=110;t<4110;t+=10){fresh(c,t);c.feedback.turns=std::min(.1f,float(t-110)*.00001f)/(PI2*.02f);c.tick(t,.01f,true,1000);CHECK(c.forceLb<=3);}
  CHECK(c.forceLb>2.9f);CHECK(c.state==State::Running);
 }
 std::printf("PASS %d setup firmware assertions\n",checks);return 0;
}
