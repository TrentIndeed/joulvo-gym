#pragma once
// Independent algorithms, written for this project. They are not copied from another product's firmware
// and make no claim to behave the same. Integration with an actuator remains separately gated.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace kinetiq { namespace advanced {
constexpr float G=9.80665f, MAX_FORCE_N=444.822f;
inline float clamp(float v,float lo,float hi){return std::max(lo,std::min(hi,v));}
enum class Mode:uint8_t { Weight,Band,Damper,Isokinetic,Isometric,Custom,Row,Ski,Sled };
enum class Return:uint8_t { Same,Weight,Speed };
enum class Feel:uint8_t { Normal,Intense };
enum class State:uint8_t { Idle,Waiting,Active,Assisted,Slip,Complete,Fault,Recovery };
inline const char* modeName(Mode m){const char* n[]={"weight","band","damper","isokinetic","isometric","custom","row","ski","sled"};return uint8_t(m)<9?n[uint8_t(m)]:"invalid";}
inline const char* stateName(State s){const char* n[]={"idle","waiting","active","assisted","slip","complete","fault","lane-recovery"};return uint8_t(s)<8?n[uint8_t(s)]:"invalid";}
struct Point {float x=0,y=0;};
struct Profile {
  Mode mode=Mode::Weight;Return returnPolicy=Return::Same;Feel feel=Feel::Normal;
  float forceN=89,travelM=.6f,startM=0,eccentricPercent=0,chainPercent=0,mountainPercent=0;
  bool inverseChain=false,bandLog=false,bandInverse=false,learnRom=false,eccentricHold=false;
  float bandExponent=2.2f,speedMps=.5f,returnForceN=44.5f,returnSpeedMps=.5f,damperNsM=100,minForceN=0;
  Point curve[64]={{0,0},{1,1}};uint8_t curveCount=2;
  float curveMaxN=178,isometricPositionM=.3f,bodyMassKg=75,cardioLevel=3,distanceTargetM=0,sledMassKg=50;
  bool autoLoad=false,slipProtection=true;
  float autoUnloadHoldS=0,assistAfterS=0,accessoryForceN=0,durationS=0;
  uint32_t repTarget=0;
  bool valid() const {
    const float a[]={forceN,travelM,startM,eccentricPercent,chainPercent,mountainPercent,bandExponent,
      speedMps,returnForceN,returnSpeedMps,damperNsM,minForceN,curveMaxN,isometricPositionM,
      bodyMassKg,cardioLevel,distanceTargetM,sledMassKg,autoUnloadHoldS,assistAfterS,accessoryForceN,durationS};
    for(float x:a)if(!std::isfinite(x))return false;
    if(uint8_t(mode)>8||uint8_t(returnPolicy)>2||uint8_t(feel)>1||forceN<0||forceN>MAX_FORCE_N||
      travelM<.05f||travelM>3||startM<0||startM>2.95f||startM+travelM>3.000001f||
      eccentricPercent< -100||eccentricPercent>300||chainPercent<0||chainPercent>300||
      mountainPercent<0||mountainPercent>300||bandExponent<.2f||bandExponent>8||
      speedMps<.05f||speedMps>2||returnSpeedMps<.05f||returnSpeedMps>2||
      returnForceN<0||returnForceN>MAX_FORCE_N||minForceN<0||minForceN>MAX_FORCE_N||
      curveMaxN<0||curveMaxN>MAX_FORCE_N||damperNsM<0||damperNsM>2000||
      isometricPositionM<0||isometricPositionM>3||bodyMassKg<1||bodyMassKg>400||
      cardioLevel<1||cardioLevel>10||distanceTargetM<0||distanceTargetM>100000||
      sledMassKg<0||sledMassKg>500||autoUnloadHoldS<0||autoUnloadHoldS>120||
      assistAfterS<0||assistAfterS>10||accessoryForceN<0||accessoryForceN>30||
      durationS<0||durationS>3600||repTarget>999||curveCount<2||curveCount>64||
      minForceN>curveMaxN||(mode==Mode::Band&&curveMaxN<forceN)||
      (inverseChain&&mountainPercent>0)||std::floor(cardioLevel)!=cardioLevel)return false;
    if(curve[0].x!=0||curve[curveCount-1].x!=1)return false;
    for(uint8_t i=0;i<curveCount;i++)if(!std::isfinite(curve[i].x)||!std::isfinite(curve[i].y)||
      curve[i].x<0||curve[i].x>1||curve[i].y<0||curve[i].y>1||(i&&curve[i].x<=curve[i-1].x))return false;
    return true;
  }
};
inline float interpolate(const Profile& p,float x){
  x=clamp(x,0,1);
  for(uint8_t i=1;i<p.curveCount;i++){
    if(x<=p.curve[i].x){
      const Point& a=p.curve[i-1];const Point& b=p.curve[i];return a.y+(b.y-a.y)*(x-a.x)/(b.x-a.x);
    }
  }
  return p.curve[p.curveCount-1].y;
}
inline float evaluate(const Profile& p,float position,float velocity,bool returning=false,float maxForce=MAX_FORCE_N){
  if(!p.valid()||!std::isfinite(position)||!std::isfinite(velocity)||!std::isfinite(maxForce)||maxForce<=0)return 0;
  float x=clamp((position-p.startM)/p.travelM,0,1),v=std::fabs(velocity),f=0;
  switch(p.mode){
    case Mode::Weight:f=p.forceN*(1+p.chainPercent/100*(p.inverseChain?1-x:x)+p.mountainPercent/100*4*x*(1-x));break;
    case Mode::Band:{float b=p.bandInverse?1-x:x;float shape=p.bandLog?std::log1p(9*b)/std::log(10.f):std::pow(b,p.bandExponent);f=p.forceN+(p.curveMaxN-p.forceN)*shape;break;}
    case Mode::Damper:f=p.minForceN+p.damperNsM*v;break;
    case Mode::Isokinetic:f=p.minForceN+400*std::max(0.f,returning?p.returnSpeedMps-v:v-p.speedMps);break;
    case Mode::Isometric:f=p.forceN+1000*(position-p.isometricPositionM)+80*velocity;break;
    case Mode::Custom:f=p.minForceN+(p.curveMaxN-p.minForceN)*interpolate(p,x);break;
    case Mode::Row:case Mode::Ski:f=returning?p.minForceN:p.minForceN+20*p.cardioLevel*v*v;break;
    case Mode::Sled:f=returning?p.minForceN:p.sledMassKg*G*.3f+10*v;break;
  }
  if(returning){
    if(p.returnPolicy==Return::Weight)f=p.returnForceN;
    else if(p.returnPolicy==Return::Speed)f=p.minForceN+400*std::max(0.f,p.returnSpeedMps-v);
    f*=1+p.eccentricPercent/100;
  }
  // The force command is always a retracting magnitude; negative values never
  // command payout torque. The downstream safety core enforces travel/rate limits.
  return clamp(f,0,std::min(MAX_FORCE_N,maxForce));
}

struct Metrics {
  State state=State::Idle;const char* reason=nullptr;
  float forceN=0,powerW=0,positiveWorkJ=0,negativeWorkJ=0,distanceM=0;
  float elapsedS=0,romM=0,peakVelocityMps=0,peakPowerW=0;
  uint32_t reps=0;bool returning=false,completed=false,measuredForce=false,romLearned=false;
  uint32_t sledLane=0;float laneRecoveryS=0,learnedRomM=0;
  float isometricPeakN=0,isometricImpulseNs=0,isometricRfdNps=0,timeToPeakS=0;
  bool isometricWindowComplete=false;
};
struct Bounds {
  float maxForceN=0,maxPowerW=0,maxSpeedMps=0,maxTravelM=0,rampNPerS=0;
  bool commissioned=false;
  uint16_t modeMask=0; // each mode requires its own physical commissioning evidence
  bool valid(Mode mode)const{return commissioned&&uint8_t(mode)<9&&(modeMask&(1u<<uint8_t(mode)))&&
    std::isfinite(maxForceN)&&maxForceN>0&&maxForceN<=MAX_FORCE_N&&std::isfinite(maxPowerW)&&maxPowerW>0&&
    std::isfinite(maxSpeedMps)&&maxSpeedMps>0&&std::isfinite(maxTravelM)&&maxTravelM>0&&maxTravelM<=3.1f&&
    std::isfinite(rampNPerS)&&rampNPerS>0;}
};

class Engine {
public:
  Profile profile;Metrics data;Bounds bounds;
  explicit Engine(Bounds b=Bounds{}):bounds(b){}
  bool configure(const Profile& p){if(armed||!p.valid())return false;profile=p;reset();return true;}
  void reset(){armed=false;data=Metrics{};lastPos=low=high=stableTime=stillTime=effortTime=isoTime=lastMeasured=activeElapsed=positionSpan=onsetForce=0;
    excursion=false;returnSeen=false;isoStarted=false;first=true;hasMoved=false;}
  bool arm(){if(armed||data.state==State::Slip||data.state==State::Fault||data.state==State::Complete||!profile.valid()||!bounds.valid(profile.mode))return false;
    if(profile.startM+profile.travelM>bounds.maxTravelM)return false;
    stableTime=stillTime=effortTime=positionSpan=0;first=true;
    armed=true;data.state=data.laneRecoveryS>0?State::Recovery:profile.autoLoad?State::Waiting:State::Active;return true;}
  void stop(){armed=false;data.forceN=data.powerW=0;if(data.state!=State::Fault&&data.state!=State::Complete&&data.state!=State::Slip)data.state=State::Idle;}
  bool active()const{return armed;}
  void fault(const char* reason){armed=false;data.state=State::Fault;data.reason=reason;data.forceN=data.powerW=0;}
  const Metrics& step(float dt,float position,float velocity,float measuredForce=0,bool calibratedForce=false){
    if(!armed){data.forceN=data.powerW=0;return data;}
    if(!bounds.valid(profile.mode)||!std::isfinite(dt)||dt<=0||dt>.1f||!std::isfinite(position)||!std::isfinite(velocity)||
      (calibratedForce&&(!std::isfinite(measuredForce)||measuredForce<0))){fault("invalid_input");return data;}
    if(position<-.01f||position>bounds.maxTravelM||std::fabs(velocity)>bounds.maxSpeedMps){fault("motion_limit");return data;}
    if(first){lastPos=low=high=position;first=false;}
    float delta=position-lastPos;lastPos=position;
    // A reference discontinuity is not a repetition or virtual distance.
    // Encoder samples arrive more slowly than this loop; account for repeated
    // samples. The outer CAN wrapper also checks sender timestamp continuity.
    positionSpan=std::min(.25f,positionSpan+dt);
    if(std::fabs(delta)>bounds.maxSpeedMps*positionSpan+.02f){fault("position_jump");return data;}
    if(delta!=0)positionSpan=0;
    data.elapsedS+=dt;data.measuredForce=calibratedForce;
    if(data.state==State::Recovery){
      data.laneRecoveryS=std::max(0.f,data.laneRecoveryS-dt);data.forceN=data.powerW=0;
      low=high=position;excursion=returnSeen=false;
      if(data.laneRecoveryS<=0)data.state=State::Active;
      return data;
    }
    data.peakVelocityMps=std::max(data.peakVelocityMps,std::fabs(velocity));
    if(velocity>.015f)data.returning=false;else if(velocity<-.015f)data.returning=true;
    bool moving=std::fabs(velocity)>.02f;
    stillTime=moving?0:stillTime+dt;
    if(data.state==State::Waiting){
      stableTime=(!moving&&position>profile.startM+.05f)?stableTime+dt:0;
      if(stableTime<3){low=high=position;data.forceN=0;return data;}
      data.state=State::Active;stillTime=0;
    }
    activeElapsed+=dt;
    high=std::max(high,position);low=std::min(low,position);data.romM=std::max(data.romM,high-low);
    if(high-low>=.05f){excursion=true;hasMoved=true;}
    if(excursion&&velocity<-.015f)returnSeen=true;
    if(profile.mode!=Mode::Isometric&&excursion&&returnSeen&&position<=profile.startM+.02f){
      data.reps++;if(profile.learnRom&&!data.romLearned){data.learnedRomM=clamp(high-low,.05f,3-profile.startM);data.romLearned=true;}
      high=low=position;excursion=returnSeen=false;
    }
    Profile effective=profile;if(data.romLearned)effective.travelM=data.learnedRomM;
    float desired=evaluate(effective,position,velocity,data.returning,bounds.maxForceN);
    if(profile.slipProtection&&velocity< -1.5f&&data.forceN>133.446f){
      // A detected fast return reduces inward torque. This is NOT a brake or a
      // validated handle catcher, and cannot support a falling external weight.
      desired=0;data.state=State::Slip;data.reason="slip_stop";
    }else if(data.state==State::Slip){
      data.forceN=data.powerW=0;return data;
    }else{
      effortTime=(!moving&&position>profile.startM+.05f)?effortTime+dt:0;
      if(profile.assistAfterS>0&&effortTime>=profile.assistAfterS){desired*=1-.8f*clamp((effortTime-profile.assistAfterS)/2,0,1);data.state=State::Assisted;}
      else data.state=State::Active;
    }
    if(profile.mode==Mode::Isokinetic&&data.returning&&!moving&&profile.eccentricHold)desired=profile.returnForceN;
    if(profile.mode!=Mode::Isometric)desired*=clamp((position-profile.startM)/.04f,0,1);
    desired=std::max(desired,std::min(profile.accessoryForceN,bounds.maxForceN));
    if(std::fabs(velocity)>.01f)desired=std::min(desired,bounds.maxPowerW/std::fabs(velocity));
    if(data.state==State::Slip)data.forceN=0;
    else {const float rate=std::min(bounds.rampNPerS,profile.feel==Feel::Intense?800.f:400.f);
      data.forceN+=clamp(desired-data.forceN,-rate*dt,rate*dt);}
    data.forceN=clamp(data.forceN,0,bounds.maxForceN);
    if(std::fabs(velocity)>.01f)data.forceN=std::min(data.forceN,bounds.maxPowerW/std::fabs(velocity));
    if(position<=0)data.forceN=0;
    float sampleForce=calibratedForce?measuredForce:data.forceN;
    data.powerW=sampleForce*velocity;data.positiveWorkJ+=std::max(0.f,data.powerW)*dt;
    data.negativeWorkJ+=std::max(0.f,-data.powerW)*dt;data.peakPowerW=std::max(data.peakPowerW,std::max(0.f,data.powerW));
    // Virtual cardio distance is deliberately equal to positive cable travel in
    // this independent model, not an undocumented commercial flywheel model.
    data.distanceM+=std::max(0.f,delta);
    if(profile.mode==Mode::Sled&&uint32_t(data.distanceM/12.5f)>data.sledLane&&
        !(profile.distanceTargetM>0&&data.distanceM>=profile.distanceTargetM)){
      data.sledLane=uint32_t(data.distanceM/12.5f);data.laneRecoveryS=3;
      data.state=State::Recovery;data.forceN=data.powerW=0;
    }
    if(profile.mode==Mode::Isometric&&calibratedForce){
      bool onset=false;
      if(measuredForce>=20&&!isoStarted){isoStarted=true;onset=true;isoTime=0;lastMeasured=onsetForce=measuredForce;}
      if(isoStarted){
        const float previousTime=isoTime;if(!onset)isoTime+=dt;
        if(!onset&&previousTime<.1f){
          const float end=std::min(.1f,isoTime);
          const float endForce=lastMeasured+(measuredForce-lastMeasured)*(end-previousTime)/dt;
          data.isometricImpulseNs+=.5f*(lastMeasured+endForce)*(end-previousTime);
          if(isoTime>=.1f){data.isometricRfdNps=(endForce-onsetForce)/.1f;data.isometricWindowComplete=true;}
        }
        if(measuredForce>data.isometricPeakN){data.isometricPeakN=measuredForce;data.timeToPeakS=isoTime;}
        lastMeasured=measuredForce;
      }
    }
    if(profile.repTarget&&data.reps>=profile.repTarget)complete("reps");
    else if(profile.durationS>0&&activeElapsed>=profile.durationS)complete("duration");
    else if(profile.distanceTargetM>0&&data.distanceM>=profile.distanceTargetM)complete("distance");
    else if(hasMoved&&profile.autoUnloadHoldS>0&&stillTime>=profile.autoUnloadHoldS)complete("hold");
    return data;
  }
private:
  bool armed=false,first=true,excursion=false,returnSeen=false,isoStarted=false,hasMoved=false;
  float lastPos=0,low=0,high=0,stableTime=0,stillTime=0,effortTime=0,isoTime=0,lastMeasured=0,activeElapsed=0,positionSpan=0,onsetForce=0;
  void complete(const char* reason){data.completed=true;data.reason=reason;data.state=State::Complete;armed=false;data.forceN=data.powerW=0;}
};
} }
