// The V0 10 lb bench build: its limits, Find zero by speed, live changes and letting go, on a simple model of V0's drum
// (friction, cogging, the drive's speed loop, 10 ms encoder messages with the jitter measured on V0). A model, not a measurement.
#include "control_core.h"
#include "cansimple.h"
#include "commissioning.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace kinetiq;
int checks=0;
#define CHECK(x) do {checks++;if(!(x)){std::fprintf(stderr,"FAIL bench line %d: %s\n",__LINE__,#x);return 1;}}while(0)
struct Rig {
  Controller c{commissioning::limits()};
  uint32_t t=1000;
  // drum: position as rope out of the exit (m), hard stop at 0
  float out=.3f,v=0,J=5e-4f,coulomb=.18f,stick=.25f,cog=.04f,integral=0,torque=0;
  uint8_t axis=1;bool velocityMode=false,handHolds=false;float handPullsAt=0;Output o;float velCmd=0;
  float peakIn=0,peakForce=0,motorIn=0;bool torqueSignOk=true,weak=false;
  // what the hand feels on the rope, lb: the motor, plus the friction on the way out, less it on the way in
  float hand(){return (motorIn+(v>0?coulomb:-coulomb))/c.limits.radiusM/NEWTONS_PER_LB;}
  float cap(){return c.driveTorqueLimit();}
  void feed(){auto& f=c.feedback;f.seenHeartbeat=f.seenEncoder=f.seenBus=f.seenTemp=f.seenError=f.versionOk=f.watchdogEnabled=true;f.motorThermistorEnabled=false;
    f.heartbeatAt=f.encoderAt=f.busAt=f.tempAt=f.errorAt=f.versionAt=f.watchdogEnableAt=f.watchdogTimeoutAt=f.thermistorEnableAt=t;
    f.axisState=axis;f.voltage=38.2f;f.fetC=32;f.motorC=std::numeric_limits<float>::quiet_NaN();f.watchdogSeconds=.25f;
    f.seenTorque=true;f.torqueAt=t;f.torqueEstimate=(weak?.1f:1.f)*-c.limits.payoutSign*motorIn+.02f*(float(std::rand()%2000)/1000.f-1);
    const float turn=PI2*c.limits.radiusM;f.turns=c.limits.payoutSign*out/turn;
    f.turnsPerSecond=c.limits.payoutSign*v/turn+.045f*(float(std::rand()%2000)/1000.f-1);}
  void ms(){
    const float r=c.limits.radiusM;
    t++;
    if(t%10==0){feed();}
    if(t%200==0)c.heartbeat(t);
    const bool was=c.active();
    Output n=c.tick(t,.001f,false,-1);
    if(!c.active()){axis=1;torque=0;velCmd=0;integral=0;}
    else if(t%10==0){o=n;velocityMode=n.velocity;torque=n.torqueNm;velCmd=n.velTurns;
      if(!n.velocity&&torque*-c.limits.payoutSign<-1e-9f)torqueSignOk=false;}
    if(was&&c.state==State::Arming&&t-armed>60)axis=8;   // limits read back, then the drive enters closed loop
    // motor torque, + = reeling in
    float motor=0;
    if(axis==8){
      if(velocityMode){const float w=c.limits.payoutSign*v/(PI2*r),err=velCmd-w;integral=std::max(-cap(),std::min(cap(),integral+.8f*err*.001f));
        motor=std::max(-cap(),std::min(cap(),.6f*err+integral))*-c.limits.payoutSign;}
      else motor=std::max(-cap(),std::min(cap(),torque))*-c.limits.payoutSign;
    }
    motorIn=motor;
    peakForce=std::max(peakForce,c.forceLb);
    if(handHolds){v=handPullsAt;out+=v*.001f;return;}
    float drive=-motor/1.f-cog*std::sin(84*out/r);                       // + = outwards
    float w=v/r;
    if(std::fabs(w)<.05f&&std::fabs(drive)<stick)w=0;
    else{const float fr=std::fabs(w)>=.05f?(w>0?coulomb:-coulomb):(drive>0?coulomb:-coulomb);float nw=w+(drive-fr)/J*.001f;if(w*nw<0)nw=0;w=nw;}
    v=w*r;out+=v*.001f;
    if(out<0){out=0;if(v<0)v=0;}
    peakIn=std::max(peakIn,-v);
  }
  uint32_t armed=0;
  void run(int n){for(int i=0;i<n;i++)ms();}
  bool home(){feed();c.heartbeat(t);armed=t;return c.beginHome(t,false);}
  bool start(float lb,Mode m=Mode::Standard){Profile p;p.targetLb=lb;p.mode=m;p.travelM=.8f;feed();c.heartbeat(t);armed=t;return c.configure(p)&&c.arm(t,false);}
};
int main(){
  const auto l=commissioning::limits();
  CHECK(l.valid());CHECK(l.maxForceLb==20);CHECK(l.returnPullLb==20);CHECK(l.testingMaxForceLb==20);CHECK(l.payoutSign==-1);CHECK(!l.motorThermistor);CHECK(!l.stopLoop);
  CHECK(odrive_endpoints::torqueMax==319&&odrive_endpoints::torqueMin==318&&odrive_endpoints::watchdogEnable==268);
  // without the sensor and the stop switch, 10 lb is the most the program accepts
  {auto x=l;x.maxForceLb=x.testingMaxForceLb=20.5f;x.maxTorqueNm=2.f;x.returnPullLb=0;CHECK(!x.valid());x.motorThermistor=true;CHECK(!x.valid());x.stopLoop=true;CHECK(x.valid());}
  {auto x=l;CHECK(x.homeForceMaxLb==7);x.homeForceMaxLb=20.5f;CHECK(!x.valid());x.homeForceMaxLb=20;CHECK(x.valid());}
  {auto x=l;x.letGoEndMps=2;CHECK(!x.valid());}
  // advanced modes stay off
  CHECK(!commissioning::advancedBounds().valid(advanced::Mode(0)));
  // Find zero from a foot out: reaches the exit, zero within 2 mm, no fault, never over the speed trip
  for(float from:{.10f,.30f,.60f}){Rig g;g.out=from;CHECK(g.home());g.run(26000);
    if(g.c.fault)std::fprintf(stderr,"home from %.2f: %s at %.3f\n",double(from),g.c.fault,double(g.out));
    CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(g.c.state==State::Disarmed);CHECK(g.out<.002f);CHECK(g.peakIn<.25f);}
  // more friction than the 7 lb can move looks the same as the exit: zero, but it says the rope did not move
  {Rig g;g.coulomb=.60f;g.stick=.65f;CHECK(g.home());g.run(8000);CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(g.c.homeNoTravel);}
  // the friction the old 4 lb could not move (Nov 26 on V0): now it comes in to the exit, from near and from far
  for(float from:{.05f,.30f,.60f}){Rig g;g.coulomb=.40f;g.stick=.45f;g.out=from;CHECK(g.home());g.run(30000);
    if(g.c.fault)std::fprintf(stderr,"home with 0.45 N.m stick from %.2f: %s at %.3f\n",double(from),g.c.fault,double(g.out));
    CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(!g.c.homeNoTravel);CHECK(g.out<.002f);CHECK(g.peakIn<.25f);}
  // the carabiner already at the exit: zero, said so, no friction from it. Then a set works
  {Rig g;g.out=0;CHECK(g.home());g.run(9000);if(g.c.fault)std::fprintf(stderr,"home at exit: %s\n",g.c.fault);CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(g.c.homeNoTravel);CHECK(g.c.state==State::Disarmed);
   CHECK(g.c.frictionLb()==0);CHECK(!g.c.frictionMeasured);CHECK(g.c.giveFriction(2.1f));CHECK(std::fabs(g.c.frictionLb()-2.1f)<.01f);CHECK(!g.c.giveFriction(4.5f));CHECK(!g.c.giveFriction(-1));
   CHECK(g.start(5));g.run(150);CHECK(g.c.state==State::Running);}
  // 2 mm out: it comes in and stops, or is called home; never a fault
  {Rig g;g.out=.002f;CHECK(g.home());g.run(12000);CHECK(!g.c.fault);CHECK(g.c.referenced);}
  // a drum that does not move because the drive is not pulling (torque estimate low) is not a zero
  {Rig g;g.out=0;CHECK(g.home());g.weak=true;g.run(9000);CHECK(g.c.fault&&!strcmp(g.c.fault,"home_no_motion"));CHECK(!g.c.referenced);}
  // a measurement since the boot is kept
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.c.frictionMeasured);CHECK(!g.c.homeNoTravel);const float was=g.c.frictionLb();CHECK(g.c.giveFriction(.5f));CHECK(g.c.frictionLb()==was);}
  // the rope's far end: not set = only the compiled travel; set = a soft wall over the last 10 cm, the limit past it, a fault 10 cm on
  {Rig g;CHECK(!g.c.setRopeEnd(.1f));CHECK(!g.c.setRopeEnd(3.1f));CHECK(!g.c.setRopeEnd(std::numeric_limits<float>::quiet_NaN()));CHECK(g.c.setRopeEnd(0));CHECK(g.c.setRopeEnd(1.0f));
   CHECK(std::fabs(g.c.turnM()-.1097f)<.0003f);CHECK(g.home());CHECK(!g.c.setRopeEnd(1.2f));g.run(26000);CHECK(g.c.referenced);CHECK(!g.c.ropeEndNear());
   CHECK(g.start(4));g.run(150);g.handHolds=true;g.handPullsAt=.4f;while(g.out<.85f&&!g.c.fault)g.ms();g.handPullsAt=0;g.run(1200);CHECK(std::fabs(g.c.forceLb-4)<.02f);CHECK(!g.c.ropeEndNear());
   g.handPullsAt=.2f;while(g.out<.95f&&!g.c.fault)g.ms();g.handPullsAt=0;g.run(600);CHECK(g.c.ropeEndNear());CHECK(std::fabs(g.c.forceLb-12)<.5f);
   g.handPullsAt=.2f;while(g.out<1.05f&&!g.c.fault)g.ms();g.handPullsAt=0;g.run(600);CHECK(!g.c.fault);CHECK(std::fabs(g.c.forceLb-20)<.02f);CHECK(g.peakForce<=20.001f);
   g.handPullsAt=.2f;g.run(600);CHECK(g.c.fault&&!strcmp(g.c.fault,"travel_limit"));}
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(4));g.run(150);g.handHolds=true;g.handPullsAt=.5f;while(g.out<1.55f&&!g.c.fault)g.ms();CHECK(!g.c.fault);while(g.out<2.5f&&!g.c.fault)g.ms();CHECK(g.c.fault&&!strcmp(g.c.fault,"travel_limit"));CHECK(g.out>1.59f&&g.out<1.65f);}
  // with a zero known, Find zero brings in as much rope as is out (after the rope end was set); without one, 0.8 m stays the most
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.c.referenced);g.handHolds=true;g.handPullsAt=.5f;while(g.out<2.05f){g.ms();}g.handPullsAt=0;g.run(200);CHECK(g.c.setRopeEnd(1.7f));g.handHolds=false;g.v=0;
   CHECK(g.home());g.run(70000);if(g.c.fault)std::fprintf(stderr,"home from the end: %s at %.2f\n",g.c.fault,double(g.out));CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(g.out<.003f);CHECK(g.peakIn<.6f);}
  // the whole rope (Nov 26): from 2.5 m with no zero known it comes all the way in; past the 3.0 m travel it is a fault
  {Rig g;g.out=2.5f;CHECK(g.home());g.run(85000);if(g.c.fault)std::fprintf(stderr,"home from 2.5 m: %s at %.2f\n",g.c.fault,double(g.out));CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(g.out<.002f);}
  {Rig g;g.out=3.4f;CHECK(g.home());g.run(90000);CHECK(g.c.fault&&!strcmp(g.c.fault,"home_travel_limit"));CHECK(g.out>.3f);}
  // the two feel numbers
  {Rig g;CHECK(g.c.setRamp(6));CHECK(!g.c.setRamp(.2f));CHECK(!g.c.setRamp(11));CHECK(g.c.setSoftStart(.10f));CHECK(!g.c.setSoftStart(.2f));CHECK(!g.c.setSoftStart(.001f));
   CHECK(g.home());CHECK(!g.c.setRamp(5));g.run(26000);CHECK(g.start(6));g.run(150);g.handHolds=true;g.handPullsAt=.05f;g.run(1000);g.handPullsAt=0;g.run(1000);
   CHECK(g.out>.04f&&g.out<.07f);CHECK(std::fabs(g.c.forceLb-6*g.out/.10f)<.15f);}
  {Controller c(Limits{});CHECK(!c.feelSettable());CHECK(!c.setRamp(2));CHECK(!c.setSoftStart(.05f));CHECK(!c.giveFriction(1));}
  // someone pulls the rope out during Find zero
  {Rig g;CHECK(g.home());g.run(2500);CHECK(g.c.homing);g.handHolds=true;g.handPullsAt=.2f;g.run(1000);CHECK(g.c.fault);CHECK(!g.c.referenced);}
  // a speed fault during Find zero
  {Rig g;CHECK(g.home());g.run(1500);g.handHolds=true;g.handPullsAt=-.35f;g.run(300);CHECK(g.c.fault);CHECK(!g.c.referenced);}
  // Start needs a zero
  {Rig g;CHECK(!g.start(5));CHECK(g.c.fault&&!strcmp(g.c.fault,"reference_required"));}
  // a set at 10 lb: 3 lb a second, never over 10, always reeling in
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.c.referenced);CHECK(g.start(10));g.run(150);CHECK(g.c.state==State::Running);
    g.handHolds=true;g.handPullsAt=.25f;g.run(1200);g.handPullsAt=0;g.run(1000);CHECK(g.c.forceLb<7.f);g.run(1600);
    CHECK(std::fabs(g.c.forceLb-10)<.01f);CHECK(g.peakForce<=10.001f);CHECK(g.torqueSignOk);CHECK(std::fabs(g.torque-10*NEWTONS_PER_LB*l.radiusM)<.02f);CHECK(!g.c.fault);
    // live: 10 -> 4 lb, down the ramp
    Profile p=g.c.profile;p.targetLb=4;CHECK(g.c.adjust(p));g.run(1000);CHECK(g.c.forceLb>6.5f&&g.c.forceLb<7.5f);g.run(1500);CHECK(std::fabs(g.c.forceLb-4)<.01f);
    // live: a curve. Chain +100 % at .3 m of .8
    p.mode=Mode::Chain;p.intensityPercent=100;CHECK(g.c.adjust(p));g.run(2000);CHECK(std::fabs(g.c.forceLb-4*(1+g.out/.8f))<.15f);
    p.targetLb=20.1f;CHECK(!g.c.adjust(p));p.targetLb=4;p.travelM=1;CHECK(!g.c.adjust(p));p.travelM=.8f;p.repTarget=5;CHECK(!g.c.adjust(p));p.repTarget=0;p.targetLb=-1;CHECK(!g.c.adjust(p));
    p.targetLb=std::numeric_limits<float>::quiet_NaN();CHECK(!g.c.adjust(p));CHECK(g.c.profile.targetLb==4);
    // 20 lb chain +100 % is still 20
    p=g.c.profile;p.targetLb=20;CHECK(g.c.adjust(p));g.run(7000);CHECK(g.c.forceLb<=20.001f);
    g.c.stop();CHECK(!g.c.adjust(p));CHECK(g.c.referenced);}
  // letting go at 10 lb with 0.6 m out: it eases off, no speed fault, it comes to rest at the exit or short of it
  for(float friction:{.02f,.10f,.18f}){Rig g;CHECK(g.home());g.run(26000);CHECK(g.c.referenced);CHECK(g.start(10));g.run(150);
    g.coulomb=friction;g.stick=friction+.03f;g.handHolds=true;g.handPullsAt=.3f;g.run(2000);g.handPullsAt=0;g.run(2500);CHECK(g.c.forceLb>9.9f);g.handHolds=false;g.peakIn=0;g.run(3000);
    if(g.c.fault)std::fprintf(stderr,"let go, friction %.2f: %s, peak %.2f m/s\n",double(friction),g.c.fault,double(g.peakIn));
    std::printf("let go at 10 lb, friction %.2f N.m: peak %.2f m/s in, %s, found by %s at %.2f m/s\n",double(friction),double(g.peakIn),g.c.fault?g.c.fault:"no fault",g.c.letGoWhy?g.c.letGoWhy:"nothing",double(g.c.letGoMps));
    CHECK(g.peakIn<l.maxSpeedMps+.6f);}
  // coming home hard: up to 4 cm past the zero is no fault and no pull; more is
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(5));g.run(150);g.handHolds=true;g.handPullsAt=.3f;g.run(1500);g.handPullsAt=-.3f;g.run(1500);g.handPullsAt=-.1f;
   while(g.out>-.03f&&!g.c.fault)g.ms();g.handPullsAt=0;g.run(50);CHECK(!g.c.fault);CHECK(g.c.forceLb==0);CHECK(g.c.state==State::Running);
   g.handPullsAt=-.2f;g.run(300);CHECK(g.c.fault&&!strcmp(g.c.fault,"travel_limit"));}
  // the second rep is at full pull 10 cm out, not a second later; the first one comes up with the setting
  {Rig g;CHECK(g.home());g.run(26000);g.peakForce=0;CHECK(g.start(6));g.run(150);g.handHolds=true;g.handPullsAt=.4f;g.run(1200);g.handPullsAt=0;g.run(1500);CHECK(std::fabs(g.c.forceLb-6)<.01f);
   g.handPullsAt=-.4f;g.run(1200);g.handPullsAt=0;g.run(200);CHECK(g.out<.02f);CHECK(g.c.forceLb<3.f);g.handPullsAt=.4f;g.run(300);CHECK(g.out>.1f);CHECK(std::fabs(g.c.forceLb-6)<.01f);CHECK(g.peakForce<=6.001f);}
  // friction: Find zero measures it, and a set evens out what the hand feels
  for(float fr:{.06f,.12f,.18f}){Rig g;g.coulomb=fr;g.stick=fr+.05f;CHECK(g.home());g.run(26000);CHECK(g.c.referenced);
    const float real=fr/l.radiusM/NEWTONS_PER_LB;
    CHECK(std::fabs(g.c.frictionLb()-real)<.25f*real+.1f);
    CHECK(g.start(6));g.run(150);g.handHolds=true;g.handPullsAt=.1f;g.run(1000);g.handPullsAt=0;g.run(1800);g.handPullsAt=.35f;g.run(1000);const float outLb=g.hand();g.handPullsAt=-.35f;g.run(700);const float inLb=g.hand();
    std::printf("friction %.2f N.m (%.1f lb): measured %.1f lb, 6 lb set feels %.1f out and %.1f in (%.1f and %.1f without)\n",double(fr),double(real),double(g.c.frictionLb()),double(outLb),double(inLb),double(6+real),double(6-real));
    CHECK(std::fabs(outLb-6)<.45f*real+.1f);CHECK(std::fabs(inLb-6)<.45f*real+.1f);CHECK(!g.c.fault);
    // still: nothing added. Off: as before
    g.handPullsAt=0;g.run(400);CHECK(std::fabs(g.torque-6*NEWTONS_PER_LB*l.radiusM)<.03f);
    CHECK(g.c.setFrictionShare(0));g.handPullsAt=.3f;g.run(300);CHECK(std::fabs(g.hand()-(6+real))<.1f);CHECK(!g.c.setFrictionShare(1));CHECK(!g.c.setFrictionShare(-.1f));}
  // a share of the load on top (a lead screw that drags more under load)
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.c.setFriction(.75f,.10f));CHECK(!g.c.setFriction(.75f,.31f));CHECK(!g.c.setFriction(.75f,-.01f));CHECK(g.start(6));g.run(150);
   g.handHolds=true;g.handPullsAt=.1f;g.run(1000);g.handPullsAt=0;g.run(1800);g.handPullsAt=.35f;g.run(800);
   CHECK(std::fabs(g.motorIn/l.radiusM/NEWTONS_PER_LB-(6-.75f*(g.c.frictionLb()+.6f)))<.1f);CHECK(!g.c.fault);}
  // the help is there within 60 ms of the rope starting to creep at 2 cm/s, and is gone again at rest
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(6));g.run(150);g.handHolds=true;g.handPullsAt=.2f;g.run(1500);g.handPullsAt=0;g.run(1500);
   const float still=g.motorIn/l.radiusM/NEWTONS_PER_LB;CHECK(std::fabs(still-6)<.12f);g.handPullsAt=.02f;g.run(60);
   CHECK(g.motorIn/l.radiusM/NEWTONS_PER_LB<6-.6f*g.c.frictionLb());g.handPullsAt=0;g.run(80);CHECK(std::fabs(g.motorIn/l.radiusM/NEWTONS_PER_LB-6)<.12f);}
  // at 10 lb the motor's own pull is 10 or less going out and at rest, 12 or less coming in, and the return feels like the number
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(10));g.run(150);g.handHolds=true;g.handPullsAt=.3f;
   for(int i=0;i<4000;i++){g.ms();CHECK(g.motorIn/l.radiusM/NEWTONS_PER_LB<=10.001f);}g.handPullsAt=-.3f;float most=0;
   for(int i=0;i<2500;i++){g.ms();most=std::max(most,g.motorIn/l.radiusM/NEWTONS_PER_LB);}CHECK(!g.c.fault);CHECK(most<=12.001f);CHECK(most>11.5f);}
  {auto x=l;x.returnPullLb=24.5f;x.maxTorqueNm=2.f;CHECK(!x.valid());x.returnPullLb=19;CHECK(!x.valid());x.returnPullLb=0;CHECK(x.valid());x=l;x.maxTorqueNm=1.5f;CHECK(!x.valid());}
  // with the correction on, nobody holding and only friction in the way, it never starts to move by itself at a small setting
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(1));g.run(150);g.handHolds=true;g.handPullsAt=.3f;g.run(1500);g.handPullsAt=0;g.run(800);g.handHolds=false;const float at=g.out;g.run(3000);CHECK(std::fabs(g.out-at)<.004f);}
  // the drive's torque message: target, estimate
  {Feedback f;uint8_t d[8];putFloat(d,.5f);putFloat(d+4,.31f);CHECK(decode(f,0,0x1c,d,8,false,false,90,268,267,631,319,318));CHECK(f.torqueEstimate==.31f&&f.torqueAt==90&&f.seenTorque);CHECK(!decode(f,0,0x1c,d,4,false,false,91,268,267,631,319,318));}
  // the locked build has no correction at all
  {Limits x;CHECK(x.frictionShare==0);Controller c(x);CHECK(!c.setFrictionShare(.5f));}
  // the fault list still works: voltage, driver heat, stale CAN, host, watchdog
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(5));g.run(150);g.feed();g.c.feedback.voltage=32;g.c.tick(g.t,.001f,false);CHECK(!strcmp(g.c.fault,"bus_voltage"));}
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(5));g.run(150);g.feed();g.c.feedback.fetC=71;g.c.tick(g.t,.001f,false);CHECK(!strcmp(g.c.fault,"temperature"));}
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(5));g.run(150);g.feed();g.c.feedback.watchdogEnabled=false;g.c.tick(g.t,.001f,false);CHECK(!strcmp(g.c.fault,"drive_watchdog"));}
  {Rig g;CHECK(g.home());g.run(26000);CHECK(g.start(5));g.run(150);g.t+=300;g.c.heartbeat(g.t);g.c.tick(g.t,.001f,false);CHECK(!strcmp(g.c.fault,"stale_can"));}
  // the drive's torque limits are read back from the right endpoints
  {Feedback f;uint8_t d[8]={0,uint8_t(319&255),uint8_t(319>>8),0,0,0,0,0};putFloat(d+4,.85f);CHECK(decode(f,0,5,d,8,false,false,77,268,267,631,319,318));CHECK(f.torqueMax==.85f&&f.torqueMaxAt==77&&f.torqueMinAt==0);
   d[1]=uint8_t(318&255);putFloat(d+4,-.85f);CHECK(decode(f,0,5,d,8,false,false,78,268,267,631,319,318));CHECK(f.torqueMin==-.85f);CHECK(!decode(f,0,5,d,6,false,false,79,268,267,631,319,318));}
  {Rig g;CHECK(g.home());CHECK(std::fabs(g.c.driveTorqueLimit()-7*NEWTONS_PER_LB*l.radiusM)<1e-5f);g.c.stop();CHECK(g.c.driveTorqueLimit()==l.maxTorqueNm);
   CHECK(g.c.homeForceLb()==7);CHECK(g.c.retractLb()==4);}
  // the developer setting for Find zero's pull: 1 to 10 lb, only while stopped, and the drive's torque limit follows it
  {Rig g;CHECK(!g.c.setHomeForce(.5f));CHECK(!g.c.setHomeForce(20.5f));CHECK(!g.c.setHomeForce(std::numeric_limits<float>::quiet_NaN()));CHECK(g.c.homeForceLb()==7);
   CHECK(g.c.setHomeForce(10));CHECK(g.c.homeForceLb()==10);CHECK(g.c.retractLb()==4);CHECK(g.home());CHECK(std::fabs(g.c.driveTorqueLimit()-10*NEWTONS_PER_LB*l.radiusM)<1e-5f);
   CHECK(!g.c.setHomeForce(3));g.c.stop();CHECK(g.c.setHomeForce(2));CHECK(g.c.homeForceLb()==2);}
  // friction 10 lb can move but 7 lb cannot: with the setting at 10 it comes in to the exit
  {Rig g;g.coulomb=.60f;g.stick=.65f;CHECK(g.c.setHomeForce(10));CHECK(g.home());g.run(30000);
   if(g.c.fault)std::fprintf(stderr,"home at 10 lb with 0.65 N.m stick: %s at %.3f\n",g.c.fault,double(g.out));
   CHECK(!g.c.fault);CHECK(g.c.referenced);CHECK(!g.c.homeNoTravel);CHECK(g.out<.002f);CHECK(g.peakIn<.25f);}
  std::printf("PASS %d V0 bench firmware assertions\n",checks);return 0;
}
