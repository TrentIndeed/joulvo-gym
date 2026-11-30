// Let go: the real control core (bench build) with a rope that only pulls between the drum and a handle, a hand on the handle, friction, cogging and the
// 10 ms readings of the drive with their jitter. A model of V0, not a measurement: the masses and the friction are ranges.
//   letgo_tests                      the pass / fail tests
//   letgo_tests table                every release and every held return, as lines of numbers (tools/check_letgo.py reads them)
//   letgo_tests trace FILE LB LEVEL  a recorded rope (seconds, metres, m/s, one reading a line): does it trip, and how near did it come
#include "control_core.h"
#include "commissioning.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <limits>
#include <vector>
using namespace kinetiq;
int checks=0;
#define CHECK(x) do {checks++;if(!(x)){std::fprintf(stderr,"FAIL letgo line %d: %s\n",__LINE__,#x);return 1;}}while(0)
struct Hand {bool on=false;float x=0,v=0;};                  // where the hand wants the handle, and how fast
struct World {
  Controller c;
  float drumKg=1.64f,handleKg=.45f,rub=.18f,cog=.04f;         // rub: friction at the drum, N.m
  float xd=0,vd=0,xh=0,vh=0,tension=0,motor=0,torque=0,peakIn=0,handN=0;
  uint32_t t=1000;uint8_t axis=8;Hand hand;float handMost=400;
  explicit World(const Limits& l):c(l){}
  World():c(commissioning::limits()){}
  void feed(){auto& f=c.feedback;f.seenHeartbeat=f.seenEncoder=f.seenBus=f.seenTemp=f.seenError=f.versionOk=f.watchdogEnabled=true;f.motorThermistorEnabled=false;
    f.heartbeatAt=f.encoderAt=f.busAt=f.tempAt=f.errorAt=f.versionAt=f.watchdogEnableAt=f.watchdogTimeoutAt=f.thermistorEnableAt=t;
    f.axisState=axis;f.voltage=38.2f;f.fetC=32;f.motorC=std::numeric_limits<float>::quiet_NaN();f.watchdogSeconds=.25f;
    f.seenTorque=true;f.torqueAt=t;f.torqueEstimate=-c.limits.payoutSign*motor;
    const float turn=PI2*c.limits.radiusM;f.turns=c.limits.payoutSign*xd/turn;
    f.turnsPerSecond=c.limits.payoutSign*vd/turn+.045f*(float(std::rand()%2000)/1000.f-1);}
  // zero at the exit, a friction as Find zero would have measured it, loaded at lb
  bool load(float lb,float from,float knownRubLb,Mode m=Mode::Standard){
    xd=vd=0;axis=1;feed();c.markZero();if(knownRubLb>0)c.giveFriction(knownRubLb);
    xd=xh=from;vh=0;feed();Profile p;p.targetLb=lb;p.mode=m;p.travelM=.8f;c.heartbeat(t);
    if(!c.configure(p)||!c.arm(t,false))return false;
    axis=8;hand.on=true;hand.x=from;hand.v=0;return true;
  }
  void ms(const std::function<void(float)>& move){
    const float r=c.limits.radiusM;t++;
    if(move)move(float(t-1000)*.001f);
    if(t%10==0)feed();
    if(t%200==0)c.heartbeat(t);
    Output n=c.tick(t,.001f,false,-1);
    if(!c.active()){axis=1;torque=0;}else if(t%10==0)torque=n.torqueNm;
    motor=axis==8?torque*-c.limits.payoutSign:0;                                  // inward
    for(int i=0;i<10;i++){                                                         // rope and hand: 0.1 ms
      const float dt=1e-4f,gap=xh-xd;
      tension=gap>0?std::max(0.f,12000*gap+60*(vh-vd)):0;
      handN=hand.on?std::max(-handMost,std::min(handMost,9000*(hand.x-xh)+220*(hand.v-vh))):0;
      // a hand that is only as fast as a hand: it cannot throw the handle with more than 60 N
      if(handN<-60)handN=-60;
      const float drive=tension-motor/r-cog*std::sin(84*xd/r)/r,fr=rub/r;
      float nv=vd+drive/drumKg*dt;
      const float stop=fr/drumKg*dt;
      if(std::fabs(nv)<=stop)nv=0;else nv-=nv>0?stop:-stop;
      vd=nv;xd+=vd*dt;
      if(xd<0){xd=0;if(vd<0)vd=0;}
      vh+=(handN-tension)/handleKg*dt;xh+=vh*dt;
      if(xh<0){xh=0;if(vh<0)vh=0;}
    }
    peakIn=std::max(peakIn,-vd);
  }
  void run(int n,const std::function<void(float)>& move=nullptr){for(int i=0;i<n;i++)ms(move);}
};
// smooth from a to b with at most v and a chosen acceleration (a trapezoid of speed); returns position, writes speed
struct Move {
  float from,to,v,a;
  float seconds() const {const float d=std::fabs(to-from),vm=std::min(v,std::sqrt(a*d));return d/vm+vm/a;}
  float at(float t,float& speed) const {
    const float d=std::fabs(to-from),s=to>from?1.f:-1.f,vm=std::min(v,std::sqrt(a*d)),ta=vm/a,tc=d/vm-ta;
    if(t<=0){speed=0;return from;}
    if(t<ta){speed=s*a*t;return from+s*.5f*a*t*t;}
    if(t<ta+tc){speed=s*vm;return from+s*(.5f*vm*ta+vm*(t-ta));}
    if(t<2*ta+tc){const float u=2*ta+tc-t;speed=s*a*u;return to-s*.5f*a*u*u;}
    speed=0;return to;
  }
};
struct Held {bool letGo;const char* why;float most,peak;const char* fault;};
// out to `top`, then back with speed v and acceleration a, held all the way
Held held(float lb,int level,float v,float a,float rub,float known,float drumKg=1.64f,Mode mode=Mode::Standard,float top=.7f,float bottom=.08f){
  World w;w.rub=rub;w.drumKg=drumKg;w.c.setLetGo(level);
  if(!w.load(lb,.05f,known,mode))return {true,"load",1,0,w.c.fault};
  const Move out{.05f,top,.45f,2.f},in{top,bottom,v,a};
  float t0=1.f;
  const float warm=std::max(3.2f,lb/3+.6f);
  w.run(int(warm*1000),[&](float t){w.hand.x=.05f;w.hand.v=0;(void)t;});
  t0=float(w.t-1000)*.001f;
  w.run(int((out.seconds()+.1f)*1000),[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
  w.c.letGoMost=0;w.peakIn=0;t0=float(w.t-1000)*.001f;
  w.run(int((in.seconds()+.4f)*1000),[&](float t){w.hand.x=in.at(t-t0,w.hand.v);});
  return {w.c.letGoCount>0,w.c.letGoWhy,w.c.letGoMost,w.peakIn,w.c.fault};
}
struct Gone {bool letGo;const char* why;float ms,movedM,peak,arrive,endM;const char* fault;State state;float before;};
// phase: 0 held still, 1 while pulling out at .5 m/s, 2 while going back at .4 m/s
Gone gone(float lb,int level,float at,int phase,float rub,float known,float drumKg=1.64f,float handleKg=.45f,bool detector=true,Mode mode=Mode::Standard){
  Limits l=commissioning::limits();if(!detector)l.letGoMassKg=0;
  World w(l);w.rub=rub;w.drumKg=drumKg;w.handleKg=handleKg;if(detector)w.c.setLetGo(level);
  Gone g{};g.arrive=0;
  if(!w.load(lb,.05f,known,mode)){g.fault="load";return g;}
  w.run(int(std::max(3.2f,lb/3+.6f)*1000),[&](float){w.hand.x=.05f;w.hand.v=0;});
  const Move out{.05f,phase==1?at+.25f:phase==2?at+.2f:at,.5f,2.f};
  float t0=float(w.t-1000)*.001f;
  if(phase==1){while(w.xh<at&&!w.c.fault)w.ms([&](float t){w.hand.x=out.at(t-t0,w.hand.v);});}
  else{
    w.run(int((out.seconds()+.3f)*1000),[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
    if(phase==2){const Move in{at+.2f,.1f,.4f,2.f};t0=float(w.t-1000)*.001f;while(w.xh>at&&!w.c.fault)w.ms([&](float t){w.hand.x=in.at(t-t0,w.hand.v);});}
  }
  if(w.c.letGoCount){g.fault="early";return g;}
  w.hand.on=false;w.peakIn=0;const uint32_t from=w.t;const float was=w.xd;uint32_t seen=0;bool arrived=false;
  for(int i=0;i<40000&&!w.c.fault;i++){
    const float v=-w.vd;w.ms(nullptr);
    if(!seen&&w.c.letGoCount){seen=w.t;g.movedM=was-w.xd;}
    if(!arrived&&w.xd<=.002f){arrived=true;g.arrive=std::max(v,-w.vd);}
    if(i>2500&&std::fabs(w.vd)<1e-4f&&(w.c.state==State::Disarmed||!detector)&&i>6000)break;
  }
  g.letGo=w.c.letGoCount>0;g.why=w.c.letGoWhy;g.ms=seen?float(seen-from):0;g.peak=w.peakIn;g.endM=w.xd;g.fault=w.c.fault;g.state=w.c.state;
  return g;
}
int table(){
  // held: lb level v a rub known drum -> letgo most peak
  for(int level=1;level<=3;level++)for(float lb:{1.f,2.f,3.f,5.f,8.f,10.f})for(float v:{.3f,.5f,.7f,.9f,1.0f})for(float a:{2.f,3.f,4.f,5.f,6.f,8.f,12.f})for(float rub:{.10f,.18f}){
    const Held h=held(lb,level,v,a,rub,rub/.01746f/NEWTONS_PER_LB);
    std::printf("held %d %.0f %.1f %.0f %.2f %d %s %.3f %.2f %s\n",level,double(lb),double(v),double(a),double(rub),int(h.letGo),h.why&&h.letGo?h.why:"-",double(h.most),double(h.peak),h.fault?h.fault:"-");
  }
  for(int level=1;level<=3;level++)for(float lb:{1.f,2.f,3.f,5.f,8.f,10.f})for(int phase:{0,1,2})for(float at:{.15f,.35f,.6f})for(float rub:{.02f,.10f,.18f})for(float drum:{1.2f,1.64f,2.4f}){
    const Gone g=gone(lb,level,at,phase,rub,rub/.01746f/NEWTONS_PER_LB,drum);
    std::printf("gone %d %.0f %d %.2f %.2f %.2f %d %s %.0f %.3f %.2f %.2f %.3f %s %s\n",level,double(lb),phase,double(at),double(rub),double(drum),int(g.letGo),g.why?g.why:"-",double(g.ms),double(g.movedM),double(g.peak),double(g.arrive),double(g.endM),g.fault?g.fault:"-",stateName(g.state));
  }
  for(float lb:{1.f,2.f,3.f,5.f,8.f,10.f})for(int phase:{0,1,2})for(float at:{.15f,.35f,.6f})for(float rub:{.02f,.10f,.18f}){
    const Gone g=gone(lb,2,at,phase,rub,rub/.01746f/NEWTONS_PER_LB,1.64f,.45f,false);
    std::printf("before 0 %.0f %d %.2f %.2f %.2f %d - 0 0 %.2f %.2f %.3f %s %s\n",double(lb),phase,double(at),double(rub),1.64,int(g.letGo),double(g.peak),double(g.arrive),double(g.endM),g.fault?g.fault:"-",stateName(g.state));
  }
  return 0;
}
int trace(const char* file,float lb,int level){
  std::ifstream in(file);std::vector<float> ts,xs,vs;float a,b,e;while(in>>a>>b>>e){ts.push_back(a);xs.push_back(b);vs.push_back(e);}
  Controller c(commissioning::limits());c.setLetGo(level);
  auto& f=c.feedback;uint32_t t=1000;uint8_t axis=1;
  auto feed=[&](float x,float v){f.seenHeartbeat=f.seenEncoder=f.seenBus=f.seenTemp=f.seenError=f.versionOk=f.watchdogEnabled=true;
    f.heartbeatAt=f.encoderAt=f.busAt=f.tempAt=f.errorAt=f.versionAt=f.watchdogEnableAt=f.watchdogTimeoutAt=f.thermistorEnableAt=t;f.axisState=axis;f.voltage=38;f.fetC=30;f.watchdogSeconds=.25f;
    const float turn=PI2*c.limits.radiusM;f.turns=c.limits.payoutSign*x/turn;f.turnsPerSecond=c.limits.payoutSign*v/turn+.045f*(float(std::rand()%2000)/1000.f-1);};
  feed(0,0);c.markZero();c.giveFriction(2.0f);Profile p;p.targetLb=lb;p.travelM=.8f;c.heartbeat(t);
  if(!c.configure(p)||!c.arm(t,false)){std::printf("load %s\n",c.fault?c.fault:"-");return 1;}
  axis=8;size_t k=0;float most=0,mostAt=0;
  for(float s=0;s<ts.back();s+=.001f){
    t++;while(k+2<ts.size()&&ts[k+1]<=s)k++;
    const float u=(s-ts[k])/(ts[k+1]-ts[k]),x=xs[k]+(xs[k+1]-xs[k])*u,v=vs[k]+(vs[k+1]-vs[k])*u;
    if(t%10==0)feed(x,v);if(t%200==0)c.heartbeat(t);
    c.tick(t,.001f,false,-1);
    if(c.letGoMost>most){most=c.letGoMost;mostAt=s;}
    if(c.letGoCount||c.fault)break;
  }
  std::printf("trace %d lb %.1f letgo %d %s most %.3f at %.2f fault %s\n",level,double(lb),int(c.letGoCount),c.letGoWhy?c.letGoWhy:"-",double(most),double(mostAt),c.fault?c.fault:"-");
  return 0;
}
int main(int argc,char** argv){
  std::srand(7);
  if(argc>1&&!std::strcmp(argv[1],"table"))return table();
  if(argc>4&&!std::strcmp(argv[1],"trace"))return trace(argv[2],float(std::atof(argv[3])),std::atoi(argv[4]));
  const auto l=commissioning::limits();
  CHECK(l.valid());CHECK(l.letGoMassKg>0);
  {auto x=l;x.letGoMassKg=.2f;CHECK(!x.valid());x.letGoMassKg=9;CHECK(!x.valid());x.letGoMassKg=0;CHECK(x.valid());x.letGoMassKg=2;x.quickLbPerSecond=0;CHECK(!x.valid());}
  // the choice: 1 to 3, never off, not in the locked build
  {Controller c(l);CHECK(c.letGoSettable());CHECK(c.letGoLevel==2);CHECK(c.setLetGo(1));CHECK(c.setLetGo(3));CHECK(!c.setLetGo(0));CHECK(!c.setLetGo(4));CHECK(!c.setLetGo(-1));CHECK(c.letGoLevel==3);
   Controller d{Limits{}};CHECK(!d.letGoSettable());CHECK(!d.setLetGo(2));}
  // held and fast: never, at medium up to 0.9 m/s and 4 m/s2 at any weight; at low up to 6 m/s2
  for(float lb:{1.f,2.f,3.f,5.f,8.f,10.f})for(float v:{.3f,.5f,.7f,.9f})for(float a:{2.f,3.f,4.f})for(float rub:{.06f,.18f}){
    const Held h=held(lb,2,v,a,rub,rub/.01746f/NEWTONS_PER_LB);
    if(h.letGo||h.fault)std::fprintf(stderr,"held %.0f lb %.1f m/s %.0f m/s2 rub %.2f: %s %s\n",double(lb),double(v),double(a),double(rub),h.why?h.why:"-",h.fault?h.fault:"-");
    CHECK(!h.letGo);CHECK(!h.fault);}
  for(float lb:{2.f,5.f,10.f})for(float a:{4.f,6.f}){const Held h=held(lb,1,.9f,a,.18f,2.3f);CHECK(!h.letGo);CHECK(!h.fault);}
  // heavier on the way back, chain and band, held
  for(Mode m:{Mode::Eccentric,Mode::Chain,Mode::Band,Mode::ReverseChain}){const Held h=held(7,2,.7f,4,.18f,2.3f,1.64f,m);CHECK(!h.letGo);CHECK(!h.fault);}
  // let go at 3 lb and more: found, or home no faster than the level's exit speed (then found there). Found at 5 lb and more at medium and high, and at
  // every level when let go still or while pulling. The pull cut, home lightly, unloaded, the zero kept
  for(int level:{1,2,3})for(float lb:{3.f,5.f,10.f})for(int phase:{0,1,2})for(float rub:{.04f,.10f,.18f}){
    const Gone g=gone(lb,level,.5f,phase,rub,rub/.01746f/NEWTONS_PER_LB);
    const bool must=lb>4&&(level>1||phase<2);
    if((must&&!g.letGo)||g.fault)std::fprintf(stderr,"gone level %d %.0f lb phase %d rub %.2f: %s %s\n",level,double(lb),phase,double(rub),g.why?g.why:"not found",g.fault?g.fault:"-");
    CHECK(!g.fault);CHECK(g.letGo||(!must&&g.arrive<letgo::LEVELS[level-1].homeMps+.02f));
    if(g.letGo){CHECK(g.state==State::Disarmed);CHECK(g.endM<.06f);CHECK(g.peak<.95f);}}
  // afterwards: nothing pulls, the zero is there, LOAD works again
  {World w;CHECK(w.load(5,.05f,2.3f));w.run(3300,[&](float){w.hand.x=.05f;});Move out{.05f,.6f,.5f,2};float t0=float(w.t-1000)*.001f;w.run(2500,[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
   w.hand.on=false;w.run(60);CHECK(!w.c.letGo);w.run(400);CHECK(w.c.letGo);CHECK(w.c.state==State::Running);Profile p=w.c.profile;p.targetLb=3;CHECK(!w.c.adjust(p));CHECK(!w.c.setLetGo(1));
   float most=0;for(int i=0;i<9000&&w.c.letGo;i++){const float in=-w.vd;w.ms(nullptr);most=std::max(most,w.motor/w.c.limits.radiusM/NEWTONS_PER_LB);
     CHECK(w.motor>=-1e-6f||in>letgo::RETRACT_MPS+letgo::BRAKE_FROM_MPS-.03f);CHECK(-w.motor/w.c.limits.radiusM/NEWTONS_PER_LB<=letgo::BRAKE_LB+.01f);CHECK(w.vd<=.01f||w.motor>=-1e-6f);}
   CHECK(most<=w.c.retractLb()+.01f);CHECK(w.c.retractLb()<=letgo::RETRACT_MAX_LB);CHECK(!w.c.letGo);CHECK(w.c.state==State::Disarmed);CHECK(w.c.referenced);CHECK(w.motor==0||w.t%10);w.run(20);CHECK(w.motor==0);
   CHECK(!strcmp(w.c.letGoWhy,"hand"));CHECK(w.c.letGoCount==1);CHECK(w.c.letGoAtM>.4f);w.run(300);w.axis=1;w.feed();w.c.heartbeat(w.t);CHECK(w.c.arm(w.t,false));CHECK(!w.c.letGo);}
  // caught while it comes in and pulled out again: unloaded at once
  {World w;CHECK(w.load(5,.05f,2.3f));w.run(3300,[&](float){w.hand.x=.05f;});Move out{.05f,.6f,.5f,2};float t0=float(w.t-1000)*.001f;w.run(2500,[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
   w.hand.on=false;w.run(600);CHECK(w.c.letGo);w.hand.on=true;w.hand.x=w.xh;w.hand.v=0;Move again{w.xh,w.xh+.3f,.5f,2};t0=float(w.t-1000)*.001f;w.run(900,[&](float t){w.hand.x=again.at(t-t0,w.hand.v);});
   CHECK(!w.c.letGo);CHECK(w.c.state==State::Disarmed);CHECK(!w.c.fault);}
  // it stands against something on the way in: unloaded, not pulling for ever
  {World w;CHECK(w.load(5,.05f,2.3f));w.run(3300,[&](float){w.hand.x=.05f;});Move out{.05f,.6f,.5f,2};float t0=float(w.t-1000)*.001f;w.run(2500,[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
   w.hand.on=false;w.run(600);CHECK(w.c.letGo);w.hand.on=true;w.hand.x=w.xh;w.hand.v=0;w.run(4000,[&](float){w.hand.v=0;});CHECK(!w.c.letGo);CHECK(w.c.state==State::Disarmed);}
  // the host is gone while it comes in: the old cut still holds
  {World w;CHECK(w.load(5,.05f,2.3f));w.run(3300,[&](float){w.hand.x=.05f;});Move out{.05f,.6f,.5f,2};float t0=float(w.t-1000)*.001f;w.run(2500,[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
   w.hand.on=false;w.run(500);CHECK(w.c.letGo);w.t+=800;w.feed();w.c.tick(w.t,.001f,false);CHECK(w.c.fault&&!strcmp(w.c.fault,"host_timeout"));CHECK(!w.c.letGo);}
  // a single wild speed reading is not a let go
  {World w;CHECK(w.load(6,.05f,2.3f));w.run(3300,[&](float){w.hand.x=.05f;});Move out{.05f,.6f,.5f,2};float t0=float(w.t-1000)*.001f;w.run(2500,[&](float t){w.hand.x=out.at(t-t0,w.hand.v);});
   for(int k=0;k<20;k++){w.run(37,[&](float){w.hand.v=0;});w.c.feedback.turnsPerSecond=w.c.limits.payoutSign*-.6f/(PI2*w.c.limits.radiusM);w.c.feedback.encoderAt=w.t;w.c.tick(w.t,.001f,false);w.t++;}
   CHECK(!w.c.letGo);CHECK(!w.c.fault);}
  // reps are not counted while it comes in by itself, and the advanced modes (their own force) are not judged here
  std::printf("PASS %d let go firmware assertions\n",checks);return 0;
}
