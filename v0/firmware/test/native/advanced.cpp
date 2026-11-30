#include "advanced_core.h"
#include "advanced_wire.h"
#include "control_core.h"
#include "commissioning.h"
#include <cstdio>
#include <cmath>
#include <limits>
using namespace kinetiq::advanced;
int checks=0;
#define CHECK(x) do{checks++;if(!(x)){std::fprintf(stderr,"FAIL advanced line %d: %s\n",__LINE__,#x);return 1;}}while(0)
bool near(float a,float b,float e=.01f){return std::fabs(a-b)<e;}
Bounds bounds(){Bounds b;b.commissioned=true;b.modeMask=511;b.maxForceN=444.822f;b.maxPowerW=1000;b.maxSpeedMps=3;b.maxTravelM=3;b.rampNPerS=800;return b;}
int main(){
 CHECK(!commissioning::limits().valid());CHECK(!commissioning::ADVANCED_COMMISSIONED);
 CHECK(commissioning::ADVANCED_MODE_MASK==0);CHECK(commissioning::ADVANCED_MAX_POWER_W==0);
 CHECK(!(commissioning::ADVANCED_HARDWARE_MODE_MASK&(1u<<4)));
 Profile p;CHECK(p.valid());CHECK(near(evaluate(p,.3f,.2f),89));
 p.chainPercent=100;CHECK(near(evaluate(p,.3f,.2f),133.5f));
 p.eccentricPercent=100;CHECK(near(evaluate(p,.3f,-.2f,true),267));
 p.inverseChain=true;CHECK(near(evaluate(p,0,.2f),178));p.mountainPercent=1;CHECK(!p.valid());
 p=Profile{};p.mountainPercent=100;CHECK(near(evaluate(p,.3f,.2f),178));
 p=Profile{};p.mode=Mode::Band;p.bandExponent=2;CHECK(near(evaluate(p,.3f,.2f),111.25f));
 p.bandLog=true;CHECK(near(evaluate(p,.3f,.2f),89+89*std::log(5.5f)/std::log(10.f)));
 p.bandInverse=true;CHECK(near(evaluate(p,.6f,.2f),89));
 p=Profile{};p.mode=Mode::Damper;p.minForceN=10;CHECK(near(evaluate(p,.3f,.5f),60));
 p.mode=Mode::Isokinetic;CHECK(near(evaluate(p,.3f,.7f),90));
 CHECK(near(evaluate(p,.3f,-.7f,true),10));CHECK(near(evaluate(p,.3f,-.2f,true),130));
 p.mode=Mode::Weight;p.returnPolicy=Return::Speed;CHECK(evaluate(p,.3f,-.1f,true)>evaluate(p,.3f,-.7f,true));
 p.returnPolicy=Return::Weight;p.returnForceN=17;CHECK(near(evaluate(p,.3f,-.2f,true),17));
 p=Profile{};p.mode=Mode::Custom;p.curve[0]={0,1};p.curve[1]={1,0};CHECK(near(evaluate(p,.3f,.2f),89));
 p.curve[1].x=0;CHECK(!p.valid());CHECK(evaluate(p,.3f,.2f)==0);
 p=Profile{};p.mode=Mode::Row;CHECK(near(evaluate(p,.3f,.5f),15));CHECK(evaluate(p,.3f,-.5f,true)==0);
 p.mode=Mode::Ski;CHECK(near(evaluate(p,.3f,.5f),15));
 p.mode=Mode::Sled;CHECK(near(evaluate(p,.3f,.5f),152.09975f));CHECK(evaluate(p,.3f,-.5f,true)==0);
 p=Profile{};p.mode=Mode::Isometric;CHECK(near(evaluate(p,.3f,0),89));CHECK(evaluate(p,.1f,0)==0);
 for(int mode=0;mode<9;mode++){p=Profile{};p.mode=Mode(mode);for(float v:{-2.f,0.f,2.f})for(float x:{0.f,.3f,.6f}){
   const float f=evaluate(p,x,v,v<0,30);CHECK(std::isfinite(f)&&f>=0&&f<=30);}}
 p=Profile{};p.forceN=std::numeric_limits<float>::quiet_NaN();CHECK(!p.valid());
 CHECK(evaluate(Profile{},.2f,std::numeric_limits<float>::infinity())==0);
 {Engine e;CHECK(e.configure(Profile{}));CHECK(!e.arm());CHECK(e.step(.01f,.2f,.1f).forceN==0);}
 {Bounds b=bounds();b.modeMask=1;Engine e(b);p=Profile{};p.mode=Mode::Sled;CHECK(e.configure(p));CHECK(!e.arm());}
 {Engine e(bounds());CHECK(e.configure(Profile{}));CHECK(e.arm());CHECK(!e.configure(Profile{}));
  CHECK(e.step(.01f,.2f,0).forceN<=4.001f);e.stop();CHECK(e.step(.01f,.2f,0).forceN==0);}
 {Engine e(bounds());p=Profile{};p.feel=Feel::Intense;CHECK(e.configure(p));CHECK(e.arm());CHECK(near(e.step(.01f,.2f,0).forceN,8));}
 {Bounds b=bounds();b.maxPowerW=10;Engine e(b);CHECK(e.configure(Profile{}));CHECK(e.arm());
  for(int i=0;i<30;i++)e.step(.01f,.2f,0);
  const auto& m=e.step(.01f,.21f,1);CHECK(m.forceN<=10);e.step(.01f,0,0);CHECK(e.data.state==State::Fault);CHECK(e.data.forceN==0);}
 {Engine e(bounds());CHECK(e.configure(Profile{}));CHECK(e.arm());e.step(.01f,.2f,0);
  e.step(.03f,2,0);CHECK(e.data.state==State::Fault);CHECK(e.data.forceN==0);CHECK(!e.active());}
 {Engine e(bounds());CHECK(e.configure(Profile{}));CHECK(e.arm());e.step(.2f,.2f,0);CHECK(e.data.state==State::Fault);}
 {Engine e(bounds());CHECK(e.configure(Profile{}));CHECK(e.arm());e.step(.01f,.2f,4);CHECK(e.data.state==State::Fault);}
 {Engine e(bounds());p=Profile{};p.autoLoad=true;CHECK(e.configure(p));CHECK(e.arm());
  for(int i=0;i<290;i++)e.step(.01f,.2f,0);CHECK(e.data.state==State::Waiting);CHECK(e.data.forceN==0);
  for(int i=0;i<15;i++)e.step(.01f,.2f,0);CHECK(e.data.state==State::Active);CHECK(e.data.forceN>0);}
 {Engine e(bounds());p=Profile{};p.learnRom=true;p.repTarget=1;CHECK(e.configure(p));CHECK(e.arm());
  for(int i=0;i<=40;i++)e.step(.01f,i*.01f,1);
  for(int i=39;i>=0&&!e.data.completed;i--)e.step(.01f,i*.01f,-1);
  CHECK(e.data.reps==1);CHECK(e.data.completed);CHECK(e.data.romLearned);CHECK(near(e.data.learnedRomM,.4f));CHECK(near(e.profile.travelM,.6f));CHECK(e.data.forceN==0);}
 {Engine e(bounds());p=Profile{};p.assistAfterS=.1f;CHECK(e.configure(p));CHECK(e.arm());
  for(int i=0;i<250;i++)e.step(.01f,.2f,0);CHECK(e.data.state==State::Assisted);CHECK(e.data.forceN<=18);
  e.step(.01f,.201f,.1f);CHECK(e.data.state==State::Active);}
 {Engine e(bounds());p=Profile{};p.forceN=200;CHECK(e.configure(p));CHECK(e.arm());
  for(int i=0;i<60;i++)e.step(.01f,.3f,0);CHECK(e.data.forceN>133.446f);
  e.step(.01f,.28f,-2);CHECK(e.data.state==State::Slip);CHECK(e.data.forceN==0);
  e.step(.01f,.28f,0);CHECK(e.data.state==State::Slip);CHECK(e.data.forceN==0);
  e.stop();CHECK(e.data.state==State::Slip);CHECK(!e.arm());e.reset();CHECK(e.arm());}
 {Engine e(bounds());p=Profile{};p.durationS=.05f;CHECK(e.configure(p));CHECK(e.arm());
  for(int i=0;i<6;i++)e.step(.01f,.2f,0);CHECK(e.data.completed);CHECK(!e.active());}
 {Engine e(bounds());p=Profile{};p.mode=Mode::Sled;p.slipProtection=false;CHECK(e.configure(p));CHECK(e.arm());
  for(int cycle=0;cycle<30&&e.data.state!=State::Recovery;cycle++){
    for(int i=0;i<=60&&e.data.state!=State::Recovery;i++)e.step(.01f,i*.01f,1);
    for(int i=59;i>=0&&e.data.state!=State::Recovery;i--)e.step(.01f,i*.01f,-1);
  }
  CHECK(e.data.state==State::Recovery);CHECK(e.data.sledLane==1);CHECK(e.data.forceN==0);
  const float distance=e.data.distanceM;for(int i=0;i<200;i++)e.step(.01f,.5f,0);
  CHECK(e.data.distanceM==distance);CHECK(e.data.laneRecoveryS>0);CHECK(e.data.forceN==0);}
 {Engine e(bounds());p=Profile{};p.autoUnloadHoldS=.1f;CHECK(e.configure(p));CHECK(e.arm());
  for(int i=0;i<20;i++)e.step(.01f,.2f,0);CHECK(!e.data.completed);
  for(int i=1;i<8;i++)e.step(.01f,.2f+i*.01f,1);
  for(int i=0;i<12;i++)e.step(.01f,.27f,0);CHECK(e.data.completed);}
 {Engine e(bounds());p=Profile{};p.mode=Mode::Isometric;CHECK(e.configure(p));CHECK(e.arm());
  e.step(.01f,.3f,0);CHECK(!e.data.measuredForce);CHECK(e.data.isometricPeakN==0);
  e.step(.01f,.3f,0,30,true);e.step(.01f,.3f,0,40,true);CHECK(e.data.measuredForce);CHECK(e.data.isometricPeakN==40);
  CHECK(e.data.isometricImpulseNs>0);CHECK(!e.data.isometricWindowComplete);
  for(int i=0;i<11;i++)e.step(.01f,.3f,0,40,true);
  CHECK(e.data.isometricWindowComplete);CHECK(near(e.data.isometricRfdNps,100));CHECK(near(e.data.isometricImpulseNs,3.95f));}
 {JsonDocument d;deserializeJson(d,R"({"schemaVersion":2,"mode":"isokinetic","speedMps":0.8,"returnPolicy":"speed"})");
  CHECK(parse(d.as<JsonVariantConst>(),p));CHECK(p.mode==Mode::Isokinetic);CHECK(near(p.speedMps,.8f));
  d["speedMps"]=true;CHECK(!parse(d.as<JsonVariantConst>(),p));d["speedMps"]=".8";CHECK(!parse(d.as<JsonVariantConst>(),p));
  d["speedMps"]=.8;d["commissioned"]=true;CHECK(!parse(d.as<JsonVariantConst>(),p));d.remove("commissioned");
  d["schemaVersion"]=true;CHECK(!parse(d.as<JsonVariantConst>(),p));}
 {Bounds b=bounds();b.maxForceN=10;Engine e(b);p=Profile{};p.forceN=400;p.chainPercent=300;
  CHECK(e.configure(p));CHECK(e.arm());for(int i=0;i<100;i++)e.step(.01f,.3f,0);CHECK(e.data.forceN<=10);}
 std::printf("%d advanced controller assertions passed\n",checks);return 0;
}
