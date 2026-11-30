#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>

namespace kinetiq {
constexpr float NEWTONS_PER_LB = 4.4482216153f;
constexpr float PI2 = 6.28318530718f;
enum class Mode { Standard, Eccentric, Chain, Band, ReverseChain };
enum class State { Disarmed, Arming, Running, Fault };
inline const char* stateName(State s) {
  return s==State::Running?"running":s==State::Arming?"arming":s==State::Fault?"fault":"disarmed";
}
inline bool parseMode(const char* name, Mode& m) {
  if (!name) return false;
  const char* names[]={"standard","eccentric","chain","band","reverse-chain"};
  for (int i=0;i<5;i++) if (!strcmp(name,names[i])) {m=static_cast<Mode>(i); return true;}
  return false;
}
struct Profile {
  Mode mode=Mode::Standard, returnMode=Mode::Standard;
  bool sameReturn=true;
  float targetLb=0, intensityPercent=25, travelM=.8f;
  uint32_t repTarget=0;
};
inline float multiplier(Mode mode,float x,bool returning,float percent) {
  x=std::max(0.f,std::min(1.f,x)); const float i=percent/100.f;
  switch(mode) {
    case Mode::Eccentric:return returning?1+i:1;
    case Mode::Chain:return 1+x*i;
    case Mode::Band:return 1+std::pow(x,2.2f)*i;
    case Mode::ReverseChain:return 1+i-x*i;
    default:return 1;
  }
}
struct Limits {
  bool commissioned=false;
  bool homingEnabled=false;
  float testingMaxForceLb=3, forceCalibrationScale=1;
  float radiusM=0, maxForceLb=0, maxTorqueNm=0, maxTravelM=0;
  float maxSpeedMps=0, minVoltage=0, maxVoltage=0, maxMotorC=0, maxFetC=0;
  float rampLbPerSecond=0;
  int payoutSign=0;
  uint32_t hostTimeoutMs=750, feedbackTimeoutMs=250;
  // Owner, November 24, 2026: V0 has no motor temperature sensor and no stop switch. A build may say so,
  // and then valid() holds it to UNFITTED_MAX_LB. The other checks are the same.
  bool motorThermistor=true, stopLoop=true;
  // 20 since November 26, 2026 (owner: "all software limits up to 20 lb and find zero should allow full reel in"); was 10.
  static constexpr float UNFITTED_MAX_LB=20;
  // Find zero by the drive's own speed control instead of a fixed pull (the fixed 0.5 lb is below V0's friction).
  bool homeByVelocity=false;
  float homeForceMaxLb=.5f, homeSpeedMps=.02f, homeStartStillMps=.005f;
  // While reeling in, the pull eases off from letGoStartMps and is zero at letGoEndMps. 0 = off.
  float letGoStartMps=0, letGoEndMps=0;
  // Let go (owner, November 25, 2026): the drum, the rope and the handle as one mass at the rope, kg. A rope that comes in as fast as this mass would
  // with nobody holding it was let go: the set's pull is cut for good and the rope comes in lightly. 0 = off. See namespace letgo.
  float letGoMassKg=0;
  // How far inside the zero the rope may go: a carabiner coming home fast goes past where the gentle Find zero left it (V0: 11 mm at 0.33 m/s).
  float insideZeroM=.01f;
  // 0: the pull itself moves at the ramp, so it starts from nothing at every rep. Above 0: the setting moves at the ramp and the pull follows the
  // curve and the rope's position at this rate.
  float quickLbPerSecond=0;
  float softStartM=.04f;                    // the pull comes in over this much rope from the exit
  // The far end of the rope (owner, November 24, 2026: keep 2 or 3 dead wraps). The app measures it and sends the usable length; 0 = not set, then only
  // maxTravelM holds. Over the last endWallM the pull rises to the force limit; endPastM beyond the end is a fault.
  static constexpr float END_WALL_M=.10f, END_PAST_M=.10f;
  float travelUncalibratedM=0;                // the most while the end is not set; 0 = maxTravelM
  // Share of the friction measured by Find zero that a set takes off on the way out and adds on the way in (0 = off). The motor's own pull still never
  // passes the force limit, except while the rope comes in, where it may reach returnPullLb (0 = the force limit). Owner, November 24, 2026: 12 lb.
  float frictionShare=0, returnPullLb=0;
  static constexpr float UNFITTED_RETURN_LB=24;   // 1.2 x UNFITTED_MAX_LB (was 12 with 10)
  bool valid() const {
    const float values[]={radiusM,maxForceLb,maxTorqueNm,maxTravelM,maxSpeedMps,
      minVoltage,maxVoltage,maxMotorC,maxFetC,rampLbPerSecond,testingMaxForceLb,forceCalibrationScale};
    for (float v:values) if (!std::isfinite(v)||v<=0) return false;
    return commissioned && (payoutSign==1||payoutSign==-1) && radiusM<.2f &&
      maxForceLb<=100 && maxTravelM<=3.1f && minVoltage<maxVoltage && maxVoltage<58 &&
      hostTimeoutMs<=750 && hostTimeoutMs>=100 && feedbackTimeoutMs<=250 &&
      ((motorThermistor&&stopLoop)||std::min(maxForceLb,testingMaxForceLb)<=UNFITTED_MAX_LB) &&
      homeForceMaxLb>0 && homeForceMaxLb<=UNFITTED_MAX_LB && homeSpeedMps>0 && homeSpeedMps<=.06f &&   // Find zero's pull: UNFITTED_MAX_LB at most (was 5 until Nov 26), and never over the force limit (homeForceLb)
      homeStartStillMps>0 && homeStartStillMps<=.02f && letGoStartMps>=0 &&
      softStartM>=.01f && softStartM<=.15f && travelUncalibratedM>=0 && travelUncalibratedM<=maxTravelM && insideZeroM>0 && insideZeroM<=.06f && quickLbPerSecond>=0 && quickLbPerSecond<=60 &&
      frictionShare>=0 && frictionShare<=.9f && (returnPullLb==0||(returnPullLb>=std::min(maxForceLb,testingMaxForceLb)&&
        returnPullLb<=1.2f*std::min(maxForceLb,testingMaxForceLb)+1e-3f&&((motorThermistor&&stopLoop)||returnPullLb<=UNFITTED_RETURN_LB)&&
        returnPullLb*NEWTONS_PER_LB*radiusM*forceCalibrationScale<=maxTorqueNm)) &&
      (letGoEndMps==0||(letGoStartMps>0&&letGoEndMps>letGoStartMps&&letGoEndMps<=maxSpeedMps)) &&
      (letGoMassKg==0||(letGoMassKg>=.5f&&letGoMassKg<=8&&quickLbPerSecond>0)) &&
      feedbackTimeoutMs>=10 && testingMaxForceLb<=100 && forceCalibrationScale>=.5f && forceCalibrationScale<=1.5f &&
      std::min(maxForceLb,testingMaxForceLb)*NEWTONS_PER_LB*radiusM*forceCalibrationScale<=maxTorqueNm;
  }
};
struct Feedback {
  bool seenHeartbeat=false,seenEncoder=false,seenBus=false,seenTemp=false,seenError=false;
  bool versionOk=false,watchdogEnabled=false,motorThermistorEnabled=false;
  uint32_t heartbeatAt=0,encoderAt=0,busAt=0,tempAt=0,errorAt=0,versionAt=0;
  uint32_t watchdogEnableAt=0,watchdogTimeoutAt=0,thermistorEnableAt=0;
  uint32_t axisError=0,activeErrors=0,disarmReason=0;
  uint8_t axisState=0;
  uint8_t hwProductLine=0,hwVersion=0,hwVariant=0;
  float turns=0,turnsPerSecond=0,voltage=0,motorC=0,fetC=0,watchdogSeconds=0;
  float torqueMax=0,torqueMin=0;                   // the drive's torque limits, read back
  uint32_t torqueMaxAt=0,torqueMinAt=0;
  float torqueEstimate=0;uint32_t torqueAt=0;bool seenTorque=false;   // the drive's own estimate of the motor's torque
};
// velocity: Find zero on a build with homeByVelocity; the drive then holds velTurns itself, inside the read-back torque limits.
struct Output { float torqueNm=0; bool requestClosedLoop=false,requestIdle=true; bool velocity=false; float velTurns=0; };
// Find zero (homing) limits, kept in one place. Owner's decision, November 10, 2026:
// no reference button. The cable reels in at a low capped force and speed; when the
// knot and carabiner stop against the fairlead exit, the drum stalls and that stall
// marks the zero. These are the November 2 homing values, except that the stall must
// now hold at the full homing force. The force is also capped by forceLimitLb() (the
// 3 lb testing ceiling) and commissioned travel caps MAX_TRAVEL_M when shorter.
namespace homing {
constexpr float FORCE_LB=.5f;            // reel-in force
constexpr float RISE_LB_PER_S=.5f;       // force ramp
constexpr float EASE_OFF_MPS=.02f;       // inward speed at which the force drops to zero
constexpr float MAX_SPEED_MPS=.05f;      // speed cap: faster is a fault
constexpr float MAX_TRAVEL_M=.5f;        // maximum reel-in travel: more is a fault
constexpr uint32_t TIME_LIMIT_MS=30000;  // whole move: longer is a fault
constexpr uint32_t FIRST_MOTION_MS=3000; // must have reeled in MIN_TRAVEL_M by then
constexpr float MIN_TRAVEL_M=.005f;      // a stall before this much travel is not the exit
constexpr float WRONG_WAY_M=.005f;       // paying out this far is a fault
constexpr float START_STILL_MPS=.005f;   // the cable must be still to begin
constexpr float STALL_SPEED_MPS=.002f;   // drum speed "near zero"
constexpr float STALL_TIME_S=.3f;        // stall held this long at full homing force = zero
// Find zero by speed (homeByVelocity). The drive's speed reading jitters by 5 mm/s at rest on V0, so "stopped" is read from the position.
namespace speed {
constexpr float MAX_SPEED_MPS=.25f;      // it can jump when it breaks loose; faster than this is a fault
// The whole rope (owner, Nov 26, 2026: "find zero should allow full reel in"): up to the build's maxTravelM, at 4 cm/s 3 m is 75 s. Were 0.8 m and 45 s.
constexpr float MAX_TRAVEL_M=3.1f;
constexpr uint32_t TIME_LIMIT_MS=90000, FIRST_MOTION_MS=6000, RAMP_MS=600;
constexpr float WRONG_WAY_M=.015f;
constexpr float STILL_M=.001f;           // less rope than this in STALL_TIME_S = stopped
constexpr float STALL_TIME_S=1.5f;       // long enough for the drive to have built up to its torque limit
// Friction is the average torque between these, while the drum turns steadily: past the start, over enough rope and enough readings.
constexpr float FRICTION_FROM_M=.015f,FRICTION_MOVING_S=.15f,FRICTION_MAX_NM=.30f;
constexpr uint32_t FRICTION_READINGS=25;
// The carabiner normally sits at the exit at power-on, so the rope cannot move in. That is the zero too, if the drive really pulled: its own torque
// estimate at PUSHED of the limit or more for STALL_TIME_S, with less than STILL_M of rope. The screen then says the rope did not move.
constexpr float PUSHED=.85f;
// With a zero already known: up to this much past the exit's place, and FAR_MPS until NEAR_M from it. Same torque limit and stop rule.
constexpr float KNOWN_EXTRA_M=.20f, FAR_MPS=.08f, NEAR_M=.30f;
}
}
// Let go. Nothing measures the hand, so its absence is read from the motion. Free is how much faster the rope would come in over a reading with nobody on
// it: (the motor's own pull, less the friction while it comes in, more while it still goes out) / letGoMassKg, and never less than floorMps2, so that a
// light weight and a quick arm are not mistaken for it. What the rope gains beyond `share` of that is added up; what it gains less is taken off again.
// One reading counts for no more than MOST_SHARE of free: a spike, or a hand that throws the handle in, is not a free rope. At gainMps of free running it
// is let go, when two readings in a row say so. Two late signs stay behind it: faster than fastMps for FAST_S (there the pull is gone anyway), and reaching the
// exit faster than homeMps. Then the set's pull is gone for good: a light pull of no more than Find zero's (and no more than RETRACT_MAX_LB), no faster
// than RETRACT_MPS, until the rope is home, then unloaded. LOAD is needed again.
namespace letgo {
struct Level { float share,gainMps,fastMps,homeMps,floorMps2; };
constexpr Level LEVELS[3]={{.75f,.45f,1.10f,.70f,11.5f},{.62f,.33f,1.00f,.55f,10.f},{.50f,.25f,.90f,.45f,9.f}};    // low, medium, high
constexpr int DEFAULT_LEVEL=2;
constexpr float MOST_SHARE=1.3f, LEAST_IN_MPS=.12f, LEAST_OUT_M=.03f, LEAST_PULL_LB=.5f, FAST_S=.04f, UNKNOWN_FRICTION_LB=.5f;
constexpr float RETRACT_MPS=.20f, RETRACT_UP_LB_PER_S=8, HOME_M=.012f, STILL_M=.002f, STILL_S=1.2f, PULLED_OUT_M=.05f;
// The pull home after a let go stays at 4 lb, Find zero's pull before November 26, when only Find zero's was raised (to 7 lb on V0).
constexpr float RETRACT_MAX_LB=4;
// While the rope still comes in faster than RETRACT_MPS+BRAKE_FROM_MPS the drum is held back: at most BRAKE_LB, and never once it is slower, so it can
// slow the drum but never turn it outward. The handle may then fly on to the exit by itself: it is light; the drum is not.
constexpr float BRAKE_FROM_MPS=.05f, BRAKE_FULL_MPS=.20f, BRAKE_LB=4;
constexpr uint32_t RETRACT_MS=30000;
}
// The direction the rope moves, from its position over the last readings (good to about 1 mm/s on V0; the drive's speed reading is only good to 5).
namespace friction { constexpr float DEADBAND_MPS=.0025f, FULL_MPS=.015f; constexpr uint32_t LOOK_BACK_MS=30; constexpr int KEEP=8; }

class Controller {
public:
  Limits limits; Profile profile; Feedback feedback;
  State state=State::Disarmed;
  const char* fault=nullptr;
  bool referenced=false;
  bool homing=false;
  float homeStartTurns=0,homeTravelM=0,homeStillS=0,homeStillTurns=0;
  uint32_t homeStartedAt=0,homeRunningAt=0;
  float homeKnownM=0;                              // how far out the rope was when Find zero began, if a zero was known
  bool homeNoTravel=false;                         // the last zero was set without the rope moving
  float rampLb=0,softStartM=.04f;                  // the two feel numbers the app may change, inside setFeel's bounds
  float frictionNm=0,frictionShare=0;              // measured by the last Find zero; 0 = not known yet
  float frictionPerLb=0;                           // and what grows with the pull (the lead screw under the rope's side load): lb per lb, set by hand
  float zeroTurns=0,positionM=0,velocityMps=0,forceLb=0,peakVelocityMps=0,averageRepM=0;
  uint32_t reps=0;
  explicit Controller(Limits l):limits(l),rampLb(l.rampLbPerSecond),softStartM(l.softStartM),frictionShare(l.frictionShare) {}
  bool feelSettable() const {return limits.valid()&&limits.quickLbPerSecond>0;}
  bool setRamp(float x){if(!feelSettable()||homing||!std::isfinite(x)||x<.5f||x>10)return false;rampLb=x;return true;}
  bool setSoftStart(float x){if(!feelSettable()||homing||!std::isfinite(x)||x<.01f||x>.15f)return false;softStartM=x;return true;}
  // After a boot the app gives back the friction it last saw measured; a measurement since the boot is never overwritten.
  bool giveFriction(float lb){
    if(limits.frictionShare<=0||homing||!std::isfinite(lb)||lb<0||lb>4)return false;
    if(!frictionMeasured)frictionNm=std::min(homing::speed::FRICTION_MAX_NM,lb*limits.radiusM*NEWTONS_PER_LB);
    return true;
  }
  bool frictionMeasured=false;
  // let go: how readily (1 low, 2 medium, 3 high), whether it happens now, how often since the start, and what it looked like
  int letGoLevel=letgo::DEFAULT_LEVEL;
  bool letGo=false;
  uint32_t letGoCount=0;
  const char* letGoWhy=nullptr;
  float letGoMps=0,letGoAtM=0,letGoLb=0,letGoSum=0,letGoMost=0,brakeLb=0;      // letGoMost: the highest share of the way to let go that a held rope reached
  bool letGoSettable() const {return limits.valid()&&limits.letGoMassKg>0;}
  bool setLetGo(int level){if(!letGoSettable()||homing||letGo||level<1||level>3)return false;letGoLevel=level;letGoSum=0;return true;}
  float ropeEndM=0;
  bool setRopeEnd(float m){
    if(!limits.valid()||homing||!std::isfinite(m)||(m!=0&&(m<.2f||m>limits.maxTravelM)))return false;
    ropeEndM=m;return true;
  }
  bool ropeEndNear() const {return referenced&&ropeEndM>0&&positionM>ropeEndM-Limits::END_WALL_M;}
  float turnM() const {return PI2*limits.radiusM;}
  float frictionLb() const {return limits.radiusM>0?frictionNm/(limits.radiusM*NEWTONS_PER_LB):0;}
  bool setFriction(float share,float perLb){
    if(!std::isfinite(share)||share<0||share>.9f||!std::isfinite(perLb)||perLb<0||perLb>.3f||limits.frictionShare<=0||homing)return false;
    frictionShare=share;frictionPerLb=perLb;return true;
  }
  bool setFrictionShare(float x){return setFriction(x,frictionPerLb);}
  bool active() const { return state==State::Arming||state==State::Running; }
  float forceLimitLb() const {return std::min(limits.maxForceLb,limits.testingMaxForceLb);}
  float homeForceLb() const {return std::min(limits.homeByVelocity?(homeForceSetLb>0?homeForceSetLb:limits.homeForceMaxLb):homing::FORCE_LB,forceLimitLb());}
  // Developer setting (owner, November 26, 2026: "Give me a developer setting where I can change the resistance the find zero uses"): Find zero's
  // pull, 1 lb up to the force limit (20 lb on V0), never over the drive's torque limit, only while stopped. Not kept: every boot starts at homeForceMaxLb.
  float homeForceSetLb=0;
  bool setHomeForce(float lb){
    if(active()||!limits.homeByVelocity||!std::isfinite(lb)||lb<1||lb>forceLimitLb()||
       lb*NEWTONS_PER_LB*limits.radiusM*limits.forceCalibrationScale>limits.maxTorqueNm)return false;
    homeForceSetLb=lb;return true;
  }
  float retractLb() const {return std::min(homeForceLb(),letgo::RETRACT_MAX_LB);}   // the pull home after a let go
  // The drive's torque limit this build expects to read back before it lets the drive run. A little over the pull, so friction in the numbers does not trip it.
  float driveTorqueLimit() const {return homing?std::min(limits.maxTorqueNm,homeForceLb()*NEWTONS_PER_LB*limits.radiusM*limits.forceCalibrationScale):limits.maxTorqueNm;}
  void trip(const char* why) { if(state!=State::Fault)fault=why; state=State::Fault; forceLb=brakeLb=0;referenced=false;homing=letGo=false; }
  void heartbeat(uint32_t now) { lastHost=now; hostSeen=true; }
  void stop() { forceLb=brakeLb=0; homing=letGo=false; if(state!=State::Fault)state=State::Disarmed; }
  bool configure(const Profile& p) {
    if(state!=State::Disarmed||!std::isfinite(p.targetLb)||p.targetLb<0||p.targetLb>100||
      !std::isfinite(p.intensityPercent)||p.intensityPercent<0||p.intensityPercent>100||
      !std::isfinite(p.travelM)||p.travelM<.05f||p.travelM>3||p.repTarget>100) return false;
    if(limits.valid()&&(p.targetLb>forceLimitLb()||p.travelM>limits.maxTravelM))return false;
    profile=p; return true;
  }
  // A new resistance or curve during a set (owner, November 24, 2026). Same checks as configure; travel and rep target stay, and the pull moves there at the ramp.
  bool adjust(const Profile& p) {
    if(state!=State::Running||homing||letGo||!std::isfinite(p.targetLb)||p.targetLb<0||p.targetLb>forceLimitLb()||
      !std::isfinite(p.intensityPercent)||p.intensityPercent<0||p.intensityPercent>100||
      p.travelM!=profile.travelM||p.repTarget!=profile.repTarget) return false;
    profile=p; return true;
  }
  const char* preflight(uint32_t now,bool stopClosed,bool checkTravel=true) const {
    if(!limits.valid())return "not_commissioned";
    if(limits.stopLoop&&!stopClosed)return "stop_loop_open";
    if(!feedback.versionOk||now-feedback.versionAt>2000)return "drive_version";
    if(limits.motorThermistor&&(!feedback.motorThermistorEnabled||now-feedback.thermistorEnableAt>2000))return "motor_thermistor_disabled";
    if(!feedback.watchdogEnabled||!std::isfinite(feedback.watchdogSeconds)||
      feedback.watchdogSeconds<.05f||feedback.watchdogSeconds>.3f||
      now-feedback.watchdogEnableAt>2000||now-feedback.watchdogTimeoutAt>2000)return "drive_watchdog";
    if(!feedback.seenHeartbeat||!feedback.seenEncoder||!feedback.seenBus||!feedback.seenTemp||
      !feedback.seenError||now-feedback.heartbeatAt>limits.feedbackTimeoutMs||
      now-feedback.encoderAt>limits.feedbackTimeoutMs||now-feedback.busAt>limits.feedbackTimeoutMs||
      now-feedback.tempAt>limits.feedbackTimeoutMs||now-feedback.errorAt>limits.feedbackTimeoutMs)return "stale_can";
    if(feedback.axisError||feedback.activeErrors||feedback.disarmReason)return "drive_fault";
    const float vals[]={feedback.turns,feedback.turnsPerSecond,feedback.voltage,limits.motorThermistor?feedback.motorC:0.f,feedback.fetC};
    for(float v:vals)if(!std::isfinite(v))return "invalid_feedback";
    if(feedback.voltage<limits.minVoltage||feedback.voltage>limits.maxVoltage)return "bus_voltage";
    if(feedback.fetC< -20||feedback.fetC>limits.maxFetC)return "temperature";
    if(limits.motorThermistor&&(feedback.motorC< -20||feedback.motorC>limits.maxMotorC))return "temperature";
    const float speed=feedback.turnsPerSecond*PI2*limits.radiusM;
    if(std::fabs(speed)>limits.maxSpeedMps)return "overspeed";
    if(referenced&&checkTravel) {
      float pos=(feedback.turns-zeroTurns)*PI2*limits.radiusM*limits.payoutSign;
      if(pos<-limits.insideZeroM||pos>(ropeEndM>0?ropeEndM+Limits::END_PAST_M:limits.travelUncalibratedM>0?limits.travelUncalibratedM:limits.maxTravelM))return "travel_limit";
    }
    return nullptr;
  }
  // The zero is set only by the Find zero stall in tick(). There is no manual zero and
  // no reference button (pin 3 is unused). Native tests also call this directly to set
  // up a zeroed controller; no serial command reaches it.
  void markZero(){zeroTurns=feedback.turns;referenced=true;positionM=0;resetCounters();}
  // Find zero, the owner's method: reel in at low force until the knot and carabiner
  // stall against the exit; that stall is the zero. A snag part-way that holds against
  // the homing force looks the same as the exit. What limits it: the low force, a new
  // Find zero after every boot or fault (the zero is never kept), the reel-in travel
  // and time limits, and travel_limit if the cable later goes 10 mm inside the zero.
  bool beginHome(uint32_t now,bool stopClosed) {
    if(state!=State::Disarmed||!limits.homingEnabled||preflight(now,stopClosed,false)||
       feedback.axisState!=1||std::fabs(feedback.turnsPerSecond*PI2*limits.radiusM)>(limits.homeByVelocity?limits.homeStartStillMps:homing::START_STILL_MPS))return false;
    const float knownOut=referenced?(feedback.turns-zeroTurns)*PI2*limits.radiusM*limits.payoutSign:-1;
    homeKnownM=knownOut>0?knownOut:0;
    referenced=false;homing=true;homeStartTurns=homeStillTurns=feedback.turns;homeRunningAt=0;
    homeNoTravel=false;pushedS=0;frictionSum=0;frictionCount=0;frictionSeenAt=feedback.torqueAt;frictionWindowTurns=feedback.turns;frictionWindowS=0;frictionSteady=false;
    homeTravelM=homeStillS=0;homeStartedAt=armedAt=now;heartbeat(now);
    lastEncoderAt=feedback.encoderAt;lastTurns=feedback.turns;forceLb=0;state=State::Arming;return true;
  }
  bool arm(uint32_t now,bool stopClosed) {
    if(state!=State::Disarmed)return false;
    const char* why=preflight(now,stopClosed);
    if(why){trip(why);return false;}
    if(!referenced){trip("reference_required");return false;}
    if(feedback.axisState!=1){trip("drive_not_idle");return false;}
    if(!configure(profile)){trip("profile_limits");return false;}
    // Reject start while cable is moving; never capture an arbitrary new zero here.
    if(std::fabs(feedback.turnsPerSecond*PI2*limits.radiusM)>.02f){trip("moving_at_arm");return false;}
    heartbeat(now); armedAt=now; state=State::Arming;forceLb=0;levelLb=0;seenCount=0;
    letGo=false;letGoSum=letGoFree=letGoFastS=letGoMost=0;letGoIn=0;letGoOver=0;letGoSeenAt=feedback.encoderAt;motorLb=0;letGoBefore=0;
    lastEncoderAt=feedback.encoderAt;lastTurns=feedback.turns;return true;
  }
  bool reset(uint32_t now,bool stopClosed) {
    if(active())return false;
    // Disabled builds may clear UI-only faults, but remain incapable of arming.
    if(limits.valid()&&(preflight(now,stopClosed)||feedback.axisState!=1))return false;
    if(limits.stopLoop&&!stopClosed)return false;
    state=State::Disarmed;fault=nullptr;forceLb=0;resetCounters();return true;
  }
  Output tick(uint32_t now,float dt,bool stopClosed,float externalForceN=-1) {
    positionM=(feedback.turns-zeroTurns)*PI2*limits.radiusM*limits.payoutSign;
    velocityMps=feedback.turnsPerSecond*PI2*limits.radiusM*limits.payoutSign;
    if(!active()){
      // A controller reboot/disconnect can reset its relative encoder origin.
      // Do not silently reuse the cable reference across loss of feedback.
      if(now-feedback.encoderAt>limits.feedbackTimeoutMs||now-feedback.heartbeatAt>limits.feedbackTimeoutMs)
        referenced=false;
      return {};
    }
    if(!std::isfinite(dt)||dt<=0||dt>.02f){trip("control_deadline");return {};}
    if(!std::isfinite(externalForceN)||(externalForceN<0&&externalForceN!=-1)){trip("invalid_external_force");return {};}
    if(!hostSeen||now-lastHost>limits.hostTimeoutMs){trip("host_timeout");return {};}
    if(const char* why=preflight(now,stopClosed)){trip(why);return {};}
    if(feedback.encoderAt!=lastEncoderAt) {
      float span=std::fabs(feedback.turns-lastTurns)*PI2*limits.radiusM;
      float possible=limits.maxSpeedMps*float(feedback.encoderAt-lastEncoderAt)/1000.f+.01f;
      if(span>possible){trip("encoder_jump");return {};}
      lastEncoderAt=feedback.encoderAt;lastTurns=feedback.turns;
    }
    remember();
    if(state==State::Arming) {
      if(now-armedAt>500){trip("arm_timeout");return {};}
      if(feedback.axisState==8) {state=State::Running;low=high=positionM;returning=false;}
      else if(feedback.axisState!=1){trip("unexpected_axis_state");return {};}
      else return {0,true,false};
    }
    if(feedback.axisState!=8){trip("drive_disarmed");return {};}
    if(homing){
      // Inherited checks above already fault on stop loop, stale feedback, drive faults,
      // host heartbeat, voltage, temperature, encoder jumps and the commissioned speed.
      const float travel=-(feedback.turns-homeStartTurns)*PI2*limits.radiusM*limits.payoutSign;
      homeTravelM=std::max(homeTravelM,travel);
      if(limits.homeByVelocity){
        // The drive reels in at homeSpeedMps and holds that speed against the friction itself, with no more than the read-back torque limit.
        if(!homeRunningAt)homeRunningAt=now;
        const uint32_t ran=now-homeRunningAt;
        const float mostM=std::max(std::min(homing::speed::MAX_TRAVEL_M,limits.maxTravelM),homeKnownM>0?homeKnownM+homing::speed::KNOWN_EXTRA_M:0.f);
        const uint32_t mostMs=homing::speed::TIME_LIMIT_MS+uint32_t(homeKnownM/homing::speed::FAR_MPS*1500.f);
        if(ran>mostMs){trip("home_timeout");return {};}
        if(homeTravelM>mostM){trip("home_travel_limit");return {};}
        if(travel<-homing::speed::WRONG_WAY_M){trip("home_wrong_direction");return {};}
        if(std::fabs(velocityMps)>homing::speed::MAX_SPEED_MPS){trip("home_overspeed");return {};}
        if(ran>homing::speed::FIRST_MOTION_MS&&homeTravelM<homing::MIN_TRAVEL_M){trip("home_no_motion");return {};}
        if(std::fabs(feedback.turns-homeStillTurns)*PI2*limits.radiusM>homing::speed::STILL_M){homeStillTurns=feedback.turns;homeStillS=0;}
        else homeStillS+=dt;
        // Steady = the last 0.15 s went at about the asked speed (read from position, the speed reading jitters).
        frictionWindowS+=dt;
        if(frictionWindowS>=homing::speed::FRICTION_MOVING_S){
          const float went=-(feedback.turns-frictionWindowTurns)*PI2*limits.radiusM*limits.payoutSign/frictionWindowS;
          frictionSteady=went>.6f*limits.homeSpeedMps&&went<1.5f*limits.homeSpeedMps;
          frictionWindowTurns=feedback.turns;frictionWindowS=0;
        }
        if(frictionSteady&&homeTravelM>homing::speed::FRICTION_FROM_M&&feedback.seenTorque&&feedback.torqueAt!=frictionSeenAt&&std::isfinite(feedback.torqueEstimate)){
          frictionSeenAt=feedback.torqueAt;frictionSum+=-limits.payoutSign*feedback.torqueEstimate;frictionCount++;
        }
        if(homeTravelM>=homing::MIN_TRAVEL_M&&homeStillS>=homing::speed::STALL_TIME_S){
          if(frictionCount>=homing::speed::FRICTION_READINGS){
            const float mean=frictionSum/float(frictionCount);
            if(mean>0&&mean<=homing::speed::FRICTION_MAX_NM){frictionNm=mean;frictionMeasured=true;}
          }
          markZero();stop();return {};
        }
        const bool pushed=feedback.seenTorque&&now-feedback.torqueAt<=100&&std::isfinite(feedback.torqueEstimate)&&
          -limits.payoutSign*feedback.torqueEstimate>=homing::speed::PUSHED*driveTorqueLimit();
        pushedS=pushed&&homeStillS>0?pushedS+dt:0;
        if(homeTravelM<homing::MIN_TRAVEL_M&&pushedS>=homing::speed::STALL_TIME_S){markZero();homeNoTravel=true;stop();return {};}
        forceLb=homeForceLb();       // the most it can be, not a reading
        Output o;o.requestIdle=false;o.velocity=true;
        const bool far=homeKnownM-travel>homing::speed::NEAR_M;
        o.velTurns=-limits.payoutSign*(far?homing::speed::FAR_MPS:limits.homeSpeedMps)/(PI2*limits.radiusM)*std::min(1.f,float(ran)/homing::speed::RAMP_MS);
        return o;
      }
      if(now-homeStartedAt>homing::TIME_LIMIT_MS){trip("home_timeout");return {};}
      if(homeTravelM>std::min(homing::MAX_TRAVEL_M,limits.maxTravelM)){trip("home_travel_limit");return {};}
      if(travel<-homing::WRONG_WAY_M){trip("home_wrong_direction");return {};}
      if(std::fabs(velocityMps)>homing::MAX_SPEED_MPS){trip("home_overspeed");return {};}
      // A stall counts only after real inward travel (a jam at the start is not the
      // exit) and only while the full homing force is applied.
      const bool stalled=homeTravelM>=homing::MIN_TRAVEL_M&&std::fabs(velocityMps)<homing::STALL_SPEED_MPS&&
        forceLb>=homeForceLb()-1e-4f;
      homeStillS=stalled?homeStillS+dt:0;
      if(homeStillS>=homing::STALL_TIME_S){
        // The knot and carabiner are against the exit: this position is the zero.
        // Then zero torque and idle (stop(); the caller sends torque 0 and IDLE).
        markZero();stop();return {};
      }
      if(now-homeStartedAt>homing::FIRST_MOTION_MS&&homeTravelM<homing::MIN_TRAVEL_M){trip("home_no_motion");return {};}
      const float target=velocityMps<=-homing::EASE_OFF_MPS?0.f:homeForceLb();
      forceLb=std::min(target,forceLb+homing::RISE_LB_PER_S*dt);
      const float torque=-limits.payoutSign*forceLb*NEWTONS_PER_LB*limits.radiusM*limits.forceCalibrationScale;
      if(!std::isfinite(torque)||std::fabs(torque)>limits.maxTorqueNm){trip("torque_limit");return {};}
      return {torque,false,false};
    }
    if(letGo)return retract(now,dt);
    if(externalForceN<0&&limits.letGoMassKg>0&&handGone(dt)){beginRetract(now);return retract(now,dt);}
    const bool reverse=velocityMps<-.005f?true:velocityMps>.005f?false:returning;
    low=std::min(low,positionM);high=std::max(high,positionM);
    if(velocityMps>.02f && !reverse) pulled=true;
    if(reverse&&pulled&&high-low>=.05f&&positionM<=low+.02f){
      reps++; const float span=high-low; ranges[rangeIndex++%5]=span; rangeCount=std::min(uint32_t(5),rangeCount+1);
      averageRepM=0;for(uint32_t i=0;i<rangeCount;i++)averageRepM+=ranges[i];averageRepM/=rangeCount;
      low=high=positionM;pulled=false;
    }
    returning=reverse;peakVelocityMps=std::max(peakVelocityMps,std::fabs(velocityMps));
    if(profile.repTarget&&reps>=profile.repTarget){stop();return {};}
    Mode m=returning&&!profile.sameReturn?profile.returnMode:profile.mode;
    float desired=externalForceN>=0?externalForceN/NEWTONS_PER_LB:
      profile.targetLb*multiplier(m,positionM/profile.travelM,returning,profile.intensityPercent);
    const bool quick=externalForceN<0&&limits.quickLbPerSecond>0;
    if(quick){
      const float step=rampLb*dt;
      levelLb+=std::max(-step,std::min(step,profile.targetLb-levelLb));
      desired=levelLb*multiplier(m,positionM/profile.travelM,returning,profile.intensityPercent);
    }
    desired=std::min(forceLimitLb(),desired);
    // Passive resistance still reels inward. Unload at the physical retracted end.
    if(externalForceN<0)desired*=std::max(0.f,std::min(1.f,positionM/(quick?softStartM:.04f)));
    // Near the rope's end the pull rises to the limit, a soft wall; the kept wraps are behind it.
    if(externalForceN<0&&ropeEndNear()){
      const float into=std::max(0.f,std::min(1.f,(positionM-(ropeEndM-Limits::END_WALL_M))/Limits::END_WALL_M));
      desired=std::max(desired,desired+(forceLimitLb()-desired)*into);
    }
    // Reeling in fast means nobody is holding it back: ease off, at once.
    if(externalForceN<0&&limits.letGoEndMps>0&&-velocityMps>limits.letGoStartMps){
      desired*=std::max(0.f,(limits.letGoEndMps+velocityMps)/(limits.letGoEndMps-limits.letGoStartMps));
      forceLb=std::min(forceLb,desired);
    }
    float change=(quick?limits.quickLbPerSecond:limits.rampLbPerSecond)*dt;
    forceLb+=std::max(-change,std::min(change,desired-forceLb));
    // External control may demand an immediate reduction for a hard bound or
    // release; the inner wrapper must not delay it with a second ramp-down.
    if(externalForceN>=0)forceLb=std::min(forceLb,desired);
    if(positionM<=0)forceLb=0; // Ramp-down must never keep pulling against the stop.
    motorLb=pullLb(externalForceN<0);
    float torque=-limits.payoutSign*motorLb*NEWTONS_PER_LB*limits.radiusM*limits.forceCalibrationScale;
    if(!std::isfinite(torque)||std::fabs(torque)>limits.maxTorqueNm){trip("torque_limit");return {};}
    return {torque,false,false};
  }
private:
  // One look at the rope: true when nobody can be holding it.
  bool handGone(float dt){
    const letgo::Level& l=letgo::LEVELS[letGoLevel-1];
    const float rub=frictionLb()>0?frictionLb():letgo::UNKNOWN_FRICTION_LB,in=-velocityMps;
    const bool pulls=motorLb>letgo::LEAST_PULL_LB;
    letGoFree+=std::max(l.floorMps2,(motorLb+(in>0?-rub:rub))*NEWTONS_PER_LB/limits.letGoMassKg)*dt;
    letGoFastS=levelLb>letgo::LEAST_PULL_LB&&in>=l.fastMps?letGoFastS+dt:0;
    const float before=letGoBefore;letGoBefore=positionM;
    const char* why=nullptr;
    if(feedback.encoderAt!=letGoSeenAt){
      letGoSeenAt=feedback.encoderAt;
      letGoSum=pulls?std::max(0.f,letGoSum+std::min(in-letGoIn,letgo::MOST_SHARE*letGoFree)-l.share*letGoFree):0;
      letGoIn=in;letGoFree=0;
      const float full=(1-l.share)*l.gainMps;
      letGoOver=letGoSum>=full&&in>=letgo::LEAST_IN_MPS&&positionM>letgo::LEAST_OUT_M?letGoOver+1:0;
      if(letGoOver>=2)why="hand";
      else if(in>0)letGoMost=std::max(letGoMost,std::min(1.f,letGoSum/full));
    }
    if(!why&&letGoFastS>=letgo::FAST_S)why="speed";
    if(!why&&levelLb>letgo::LEAST_PULL_LB&&before>letgo::HOME_M&&positionM<=letgo::HOME_M&&in>=l.homeMps)why="home";
    if(why){letGoWhy=why;letGoMps=in;letGoAtM=positionM;letGoLb=motorLb;}
    return why!=nullptr;
  }
  void beginRetract(uint32_t now){
    letGo=true;letGoCount++;forceLb=motorLb=levelLb=brakeLb=0;letGoSum=letGoFree=letGoFastS=0;letGoOver=0;retractAt=now;retractLow=retractStillM=positionM;retractStillS=0;
  }
  // The rope comes in lightly: no more than retractLb(), nothing above RETRACT_MPS, and held back above it (BRAKE_LB). Ends home, standing still
  // against something, when somebody pulls it out again, or after RETRACT_MS.
  Output retract(uint32_t now,float dt){
    retractLow=std::min(retractLow,positionM);
    if(std::fabs(positionM-retractStillM)>letgo::STILL_M){retractStillM=positionM;retractStillS=0;}
    else if(forceLb>=.95f*retractLb())retractStillS+=dt;
    if(positionM<=letgo::HOME_M||retractStillS>=letgo::STILL_S||positionM>retractLow+letgo::PULLED_OUT_M||now-retractAt>letgo::RETRACT_MS){stop();return {};}
    const float in=-velocityMps,want=retractLb()*std::max(0.f,std::min(1.f,(letgo::RETRACT_MPS-in)/(.5f*letgo::RETRACT_MPS)));
    forceLb=std::min(want,forceLb+letgo::RETRACT_UP_LB_PER_S*dt);
    brakeLb=std::min(letgo::BRAKE_LB,forceLimitLb())*std::max(0.f,std::min(1.f,(in-letgo::RETRACT_MPS-letgo::BRAKE_FROM_MPS)/letgo::BRAKE_FULL_MPS));
    if(brakeLb>0)forceLb=0;
    const float torque=-limits.payoutSign*(forceLb-brakeLb)*NEWTONS_PER_LB*limits.radiusM*limits.forceCalibrationScale;
    if(!std::isfinite(torque)||std::fabs(torque)>limits.maxTorqueNm){trip("torque_limit");return {};}
    Output o;o.torqueNm=torque;o.requestIdle=false;return o;
  }
  float letGoFree=0,letGoIn=0,letGoFastS=0,letGoBefore=0,motorLb=0,retractLow=0,retractStillM=0,retractStillS=0;uint32_t letGoSeenAt=0,retractAt=0,letGoOver=0;
  // What the motor pulls so the hand feels forceLb: less while the rope goes out, more while it comes in, by a share of the measured friction.
  // Nothing at rest, at the exit or while it eases off; never below 0 or above the force limit.
  float pullLb(bool apply){
    if(!apply||frictionShare<=0||forceLb<=0||(frictionNm<=0&&frictionPerLb<=0))return forceLb;
    const float velocityLow=ropeSpeed(),speed=std::fabs(velocityLow);
    float help=std::max(0.f,std::min(1.f,(speed-friction::DEADBAND_MPS)/(friction::FULL_MPS-friction::DEADBAND_MPS)));
    help*=std::max(0.f,std::min(1.f,positionM/softStartM));
    if(velocityMps<0&&limits.letGoEndMps>0&&-velocityMps>limits.letGoStartMps)
      help*=std::max(0.f,(limits.letGoEndMps+velocityMps)/(limits.letGoEndMps-limits.letGoStartMps));
    const float change=(velocityLow>0?-1.f:1.f)*help*frictionShare*(frictionLb()+frictionPerLb*forceLb);
    return std::max(0.f,std::min(velocityLow<0&&limits.returnPullLb>0?limits.returnPullLb:forceLimitLb(),forceLb+change));
  }
  // rope speed from the positions of about the last 30 ms; 0 until there are enough
  void remember(){
    if(seenCount&&feedback.encoderAt==seenAt[(seenNext+friction::KEEP-1)%friction::KEEP])return;
    seenAt[seenNext]=feedback.encoderAt;seenTurns[seenNext]=feedback.turns;seenNext=(seenNext+1)%friction::KEEP;seenCount=std::min(seenCount+1,friction::KEEP);
  }
  float ropeSpeed() const {
    if(seenCount<3)return 0;
    const int last=(seenNext+friction::KEEP-1)%friction::KEEP;
    for(int back=2;back<seenCount;back++){
      const int i=(seenNext+2*friction::KEEP-1-back)%friction::KEEP;
      const uint32_t ms=seenAt[last]-seenAt[i];
      if(ms>=friction::LOOK_BACK_MS||back==seenCount-1)
        return ms>0&&ms<200?(seenTurns[last]-seenTurns[i])*PI2*limits.radiusM*limits.payoutSign*1000.f/float(ms):0;
    }
    return 0;
  }
  uint32_t seenAt[friction::KEEP]={};float seenTurns[friction::KEEP]={};int seenNext=0,seenCount=0;
  float pushedS=0,frictionSum=0,frictionWindowTurns=0,frictionWindowS=0;uint32_t frictionCount=0,frictionSeenAt=0;bool frictionSteady=false;
  uint32_t lastHost=0,armedAt=0,rangeIndex=0,rangeCount=0,lastEncoderAt=0;
  bool hostSeen=false,returning=false,pulled=false;
  float low=0,high=0,ranges[5]={},lastTurns=0,levelLb=0;
  void resetCounters(){reps=rangeIndex=rangeCount=0;averageRepM=peakVelocityMps=0;low=high=positionM;returning=pulled=false;}
};
} // namespace kinetiq
