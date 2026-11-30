#include <Arduino.h>
#include <ArduinoJson.h>
#if defined(ARDUINO_ARCH_ESP32)
#include "hw_esp32c3.h" // stand-in Seeed XIAO ESP32-C3 (November 26, 2026): TWAI CAN, USB Serial/JTAG, pins. Hardware only
#else
#include <FlexCAN_T4.h>
#endif
#include "control_core.h"
#include "commissioning.h"
#include "cansimple.h"
#include "wire_protocol.h"
#include "advanced_wire.h"

using namespace kinetiq;
#if defined(ARDUINO_ARCH_ESP32)
hw::TwaiCan can;                              // the same calls, with the same meaning, as FlexCAN_T4 below
constexpr uint8_t STOP_PIN=hw::STOP_LOOP_PIN;  // D1 (GPIO3)
#else
FlexCAN_T4<CAN1,RX_SIZE_256,TX_SIZE_16> can;
constexpr uint8_t STOP_PIN=commissioning::STOP_LOOP_PIN;
#endif
Controller controller(commissioning::limits());
advanced::Engine advancedEngine(commissioning::advancedBounds());
bool advancedSelected=false;
char lineBuffer[4097];size_t lineLength=0;bool discardLine=false;
uint32_t lastSeq=0,lastTick=0,lastTorque=0,lastTelemetry=0,lastRequest=0,lastSlowRequest=0;
bool haveSeq=false,helloSeen=false;
bool closedRequested=false;float expectedTorque=0;uint32_t startAt=0,lastLimitRead=0; // the start of a set or of Find zero: closed loop only after the drive's torque limits read back
bool resetPending=false;uint32_t resetSeq=0,resetAt=0;

bool hardwareEnabled(){return controller.limits.valid()&&commissioning::WATCHDOG_ENABLE_ENDPOINT&&
  commissioning::WATCHDOG_TIMEOUT_ENDPOINT&&odrive_endpoints::motorThermistorEnable&&
  odrive_endpoints::hwProductLine&&odrive_endpoints::torqueMax&&odrive_endpoints::torqueMin&&commissioning::NODE_ID<63;}
bool stopClosed(){return !controller.limits.stopLoop||digitalRead(STOP_PIN)==LOW;}

bool sendCan(uint8_t command,const uint8_t* bytes,uint8_t len,bool remote=false){
  CAN_message_t msg;msg.id=canId(commissioning::NODE_ID,command);msg.len=len;
  msg.flags.remote=remote;msg.flags.extended=false;
  memset(msg.buf,0,sizeof(msg.buf));if(bytes&&len)memcpy(msg.buf,bytes,len);
  return can.write(msg)==1; // -1 = no free mailbox: it went into a queue this program never sends (its drain can repeat old messages)
}
bool torque(float nm){uint8_t d[4];putFloat(d,nm);return sendCan(0x0e,d,4);}
bool axisState(uint32_t s){uint8_t d[4];putU32(d,s);return sendCan(0x07,d,4);}
bool velocity(float turnsPerSecond){uint8_t d[8];putFloat(d,turnsPerSecond);putFloat(d+4,0);return sendCan(0x0d,d,8);}
void idle(){torque(0);axisState(1);}
void readEndpoint(uint16_t endpoint){
  if(!endpoint)return;
  uint8_t d[8]={0,uint8_t(endpoint),uint8_t(endpoint>>8),0,0,0,0,0};sendCan(0x04,d,8);
}
bool writeEndpoint(uint16_t endpoint,float value){
  if(!endpoint)return false;
  uint8_t d[8]={1,uint8_t(endpoint),uint8_t(endpoint>>8),0,0,0,0,0};putFloat(d+4,value);return sendCan(0x04,d,8);
}
bool limitsReadBack(){
  const auto& f=controller.feedback;
  // Reads go out from 20 ms after the writes: an answer before that could be the writes' own echo.
  return int32_t(f.torqueMaxAt-startAt)>=20&&int32_t(f.torqueMinAt-startAt)>=20&&
    std::fabs(f.torqueMax-expectedTorque)<1e-4f&&std::fabs(f.torqueMin+expectedTorque)<1e-4f;
}
void receiveCan(){
  CAN_message_t msg;
  // Bound work so a flooded bus cannot starve the control/stop loop.
  for(int i=0;i<32&&can.read(msg);i++) {
    bool decoded=decode(controller.feedback,commissioning::NODE_ID,msg.id,msg.buf,msg.len,
      msg.flags.extended,msg.flags.remote,millis(),commissioning::WATCHDOG_ENABLE_ENDPOINT,
      commissioning::WATCHDOG_TIMEOUT_ENDPOINT,odrive_endpoints::motorThermistorEnable,
      odrive_endpoints::torqueMax,odrive_endpoints::torqueMin);
    if(decoded&&(msg.id&31)==0){
      auto& f=controller.feedback;
      f.versionOk=f.versionOk&&f.hwProductLine==odrive_endpoints::hwProductLine&&
        f.hwVersion==odrive_endpoints::hwVersion&&f.hwVariant==odrive_endpoints::hwVariant;
    }
  }
}
void emit(const JsonDocument& doc,size_t reserve=0){
  // USB loss must not block a safety loop. The receiver will detect lost ACKs.
  size_t length=measureJson(doc);
#if defined(ARDUINO_ARCH_ESP32)
  hw::emitLine(doc,length,reserve);
#else
  if(Serial&&Serial.availableForWrite()>=int(length+1+reserve)){serializeJson(doc,Serial);Serial.write('\n');}
#endif
}
void ack(uint32_t seq,bool ok,const char* error=nullptr){
  JsonDocument d;d["v"]=1;d["type"]="ack";d["seq"]=seq;d["ok"]=ok;
  if(error)d["error"]=error;
  emit(d);
}
void command(const char* line){
  JsonDocument d;
  DeserializationError err=deserializeJson(d,line,DeserializationOption::NestingLimit(6));
  if(err||!validEnvelope(d.as<JsonVariantConst>())){
    if(controller.active()){controller.trip("serial_protocol");idle();}
    ack(0,false,"invalid_message");return;
  }
  uint32_t seq=d["seq"];const char* op=d["op"];
  // Stop remains effective even if the host has forgotten its sequence number.
  if(!strcmp(op,"stop")){advancedEngine.stop();controller.stop();idle();ack(seq,true);return;}
  if(!strcmp(op,"hello")){
    if(controller.active()){ack(seq,false,"active");return;}
    lastSeq=seq;haveSeq=helloSeen=true;ack(seq,true);
    JsonDocument h;h["v"]=1;h["type"]="hello";h["firmware"]=commissioning::FIRMWARE;
    h["hardwareEnabled"]=hardwareEnabled();h["maxForceLb"]=hardwareEnabled()?controller.forceLimitLb():0;
    uint16_t availableModes=0;const auto initialBounds=commissioning::advancedBounds();
    if(hardwareEnabled())for(uint8_t i=0;i<9;i++)if(initialBounds.valid(advanced::Mode(i)))availableModes|=1u<<i;
    h["advancedCore"]=2;h["advancedModeMask"]=availableModes;
    h["advancedMaxPowerW"]=commissioning::ADVANCED_MAX_POWER_W;
    if(hardwareEnabled()){
      const auto& l=controller.limits;JsonObject f=h["feel"].to<JsonObject>();
      f["rampLbPerSecond"]=controller.rampLb;f["softStartM"]=controller.softStartM;f["letGoStartMps"]=l.letGoStartMps;f["letGoEndMps"]=l.letGoEndMps;
      f["maxSpeedMps"]=l.maxSpeedMps;f["returnPullLb"]=l.returnPullLb>0?l.returnPullLb:controller.forceLimitLb();
      f["turnM"]=controller.turnM();f["maxTravelM"]=l.maxTravelM;
      if(controller.letGoSettable())f["letGoLevel"]=controller.letGoLevel;
      if(controller.feelSettable()){JsonArray s=h["feelSettable"].to<JsonArray>();s.add("rampLbPerSecond");s.add("softStartM");if(controller.letGoSettable())s.add("letGoLevel");}
    }
    emit(h);return;
  }
  if(!helloSeen||!haveSeq||seq<=lastSeq){ack(seq,false,"sequence");return;}
  lastSeq=seq;bool ok=false;const char* error="unknown_operation";
  if(!strcmp(op,"configure")){Profile p;ok=parseProfile(d["profile"],p)&&controller.configure(p);if(ok){advancedEngine.stop();advancedSelected=false;}error="invalid_profile_or_active";}
  else if(!strcmp(op,"configure_v2")){
    advanced::Profile p;
    error="invalid_advanced_profile_or_active";
    if(controller.state==State::Disarmed&&advanced::parse(d["profile"],p)){
      auto requestedBounds=commissioning::advancedBounds();
      bool capValid=true;
      if(!d["forceLimitN"].isUnbound()){
        capValid=d["forceLimitN"].is<float>();
        const float cap=d["forceLimitN"].as<float>();
        capValid=capValid&&std::isfinite(cap)&&cap>0&&cap<=requestedBounds.maxForceN;
        if(capValid)requestedBounds.maxForceN=cap;
      }
      if(!hardwareEnabled()||!requestedBounds.valid(p.mode))error="advanced_mode_uncommissioned";
      else if(!capValid)error="invalid_force_limit";
      else{
        // The inherited wrapper continues to own reference, stop/CAN freshness,
        // voltage, temperature, torque and drive-state checks. No v1 rep target.
        Profile common;common.targetLb=0;common.travelM=p.travelM;common.repTarget=0;
        ok=controller.configure(common)&&advancedEngine.configure(p);
        if(ok){advancedEngine.bounds=requestedBounds;advancedSelected=true;}
      }
    }
  }
  else if(!strcmp(op,"heartbeat")){controller.heartbeat(millis());ok=true;}
  else if(!strcmp(op,"friction")){
    const float perLb=d["perLb"].isUnbound()?controller.frictionPerLb:d["perLb"].is<float>()?d["perLb"].as<float>():-1.f;
    ok=d["share"].is<float>()&&(d["lb"].isUnbound()||(d["lb"].is<float>()&&controller.giveFriction(d["lb"].as<float>())))&&
      controller.setFriction(d["share"].as<float>(),perLb);error="invalid_friction_share";
  }
  else if(!strcmp(op,"home_force")){ok=d["lb"].is<float>()&&controller.setHomeForce(d["lb"].as<float>());error="invalid_home_force";}
  else if(!strcmp(op,"rope_end")){ok=d["m"].is<float>()&&controller.setRopeEnd(d["m"].as<float>());error="invalid_rope_end";}
  else if(!strcmp(op,"feel")){
    error="invalid_feel";
    if(int(!d["rampLbPerSecond"].isUnbound())+int(!d["softStartM"].isUnbound())+int(!d["letGoLevel"].isUnbound())==1){
      if(d["rampLbPerSecond"].is<float>())ok=controller.setRamp(d["rampLbPerSecond"].as<float>());
      else if(d["softStartM"].is<float>())ok=controller.setSoftStart(d["softStartM"].as<float>());
      else if(d["letGoLevel"].is<int>())ok=controller.setLetGo(d["letGoLevel"].as<int>());
    }
  }
  else if(!strcmp(op,"adjust")){Profile p;ok=!advancedSelected&&parseProfile(d["profile"],p)&&controller.adjust(p);error="cannot_adjust";}
  // No manual zero: only the Find zero ("home") stall at the exit sets the zero.
  else if(!strcmp(op,"zero")){error="zero_is_set_by_find_zero";}
  else if(!strcmp(op,"reset")){
    if(hardwareEnabled()&&!controller.active()){
      // The owner pressed Clear: clear the drive's latched error too, then judge it on fresh readings (loop()).
      uint8_t z[1]={0};sendCan(0x18,z,1);resetPending=true;resetSeq=seq;resetAt=millis();return;
    }
    ok=controller.reset(millis(),stopClosed());if(ok)advancedEngine.reset();error="fault_condition_persists";
  }
  else if(!strcmp(op,"arm")||!strcmp(op,"home")){
    const bool home=!strcmp(op,"home");
    if(hardwareEnabled()){
      if(home){
        ok=controller.beginHome(millis(),stopClosed());
        if(ok){advancedEngine.stop();advancedSelected=false;}
      }
      else if(advancedSelected&&!advancedEngine.arm())error="advanced_mode_uncommissioned";
      else ok=controller.arm(millis(),stopClosed());
      if(!ok)advancedEngine.stop();
    }
    else controller.trip("not_commissioned");
    error=controller.fault?controller.fault:home?"home_requires_commissioning_idle_and_still":"cannot_arm";
    if(ok){
      const bool speedMode=home&&controller.limits.homeByVelocity;
      uint8_t mode[8];putU32(mode,speedMode?2:1);putU32(mode+4,1); // VELOCITY (Find zero by speed) or TORQUE_CONTROL, PASSTHROUGH
      // Zero before entering closed loop; do not calibrate or clear drive errors. Closed loop is requested in loop() once the torque limits read back.
      startAt=millis();lastLimitRead=startAt;closedRequested=false;expectedTorque=controller.driveTorqueLimit();
      if(!(speedMode?velocity(0):torque(0))||!sendCan(0x0b,mode,8)||!writeEndpoint(odrive_endpoints::torqueMax,expectedTorque)||
         !writeEndpoint(odrive_endpoints::torqueMin,-expectedTorque)){
        controller.trip("can_tx");ok=false;error="can_tx";idle();
      }
    }
  }
  ack(seq,ok,ok?nullptr:error);
}
void receiveSerial(){
  for(int i=0;i<256&&Serial.available();i++){
    char c=char(Serial.read());
    if(c=='\n'){
      if(!discardLine&&lineLength){lineBuffer[lineLength]='\0';command(lineBuffer);}
      lineLength=0;discardLine=false;continue;
    }
    if(discardLine)continue;
    if(c=='\r'||c=='\0'||lineLength>=4096){
      discardLine=true;lineLength=0;
      if(controller.active()){controller.trip("serial_protocol");idle();}
      ack(0,false,"line_invalid_or_too_long");continue;
    }
    lineBuffer[lineLength++]=c;
  }
}
void telemetry(){
  JsonDocument d;d["v"]=1;d["type"]="telemetry";d["state"]=stateName(controller.state);
  if(controller.fault)d["fault"]=controller.fault;else d["fault"]=nullptr;
  d["hardwareEnabled"]=hardwareEnabled();d["maxForceLb"]=hardwareEnabled()?controller.forceLimitLb():0;
  d["homing"]=controller.homing;
  d["homingEnabled"]=hardwareEnabled()&&controller.limits.homingEnabled;
  d["homeTravelM"]=controller.homeTravelM;d["homeNoTravel"]=controller.homeNoTravel;d["homeForceLb"]=controller.homeForceLb();
  d["referenced"]=controller.referenced;
  d["frictionLb"]=controller.frictionLb();d["frictionShare"]=controller.frictionShare;d["frictionPerLb"]=controller.frictionPerLb;d["frictionMeasured"]=controller.frictionMeasured;
  d["ropeEndM"]=controller.ropeEndM;d["ropeEndNear"]=controller.ropeEndNear();
  d["rampLbPerSecond"]=controller.rampLb;d["softStartM"]=controller.softStartM;
  if(controller.letGoSettable()){
    d["letGo"]=controller.letGo;d["letGoCount"]=controller.letGoCount;d["letGoLevel"]=controller.letGoLevel;
    if(controller.letGoWhy){d["letGoWhy"]=controller.letGoWhy;d["letGoMps"]=controller.letGoMps;d["letGoAtM"]=controller.letGoAtM;d["letGoLb"]=controller.letGoLb;}
  }
  if(controller.feedback.seenTorque&&millis()-controller.feedback.torqueAt<=250)d["motorTorqueNm"]=controller.feedback.torqueEstimate;else d["motorTorqueNm"]=nullptr;
  d["positionM"]=controller.positionM;d["velocityMps"]=controller.velocityMps;
  d["forceLb"]=controller.forceLb;d["reps"]=controller.reps;d["averageRepM"]=controller.averageRepM;
  d["peakVelocityMps"]=controller.peakVelocityMps;
  if(advancedSelected){
    d["advancedMode"]=advanced::modeName(advancedEngine.profile.mode);
    d["advancedState"]=advanced::stateName(advancedEngine.data.state);
    d["advancedReps"]=advancedEngine.data.reps;
    d["advancedDistanceM"]=advancedEngine.data.distanceM;
    d["advancedComplete"]=advancedEngine.data.completed;
    d["advancedReason"]=advancedEngine.data.reason;
    d["advancedElapsedS"]=advancedEngine.data.elapsedS;
    d["advancedRomM"]=advancedEngine.data.romM;
    d["advancedLearnedRomM"]=advancedEngine.data.romLearned?advancedEngine.data.learnedRomM:0;
    d["advancedPowerW"]=advancedEngine.data.powerW;
    d["advancedPositiveWorkJ"]=advancedEngine.data.positiveWorkJ;
    d["advancedNegativeWorkJ"]=advancedEngine.data.negativeWorkJ;
    d["advancedSledLane"]=advancedEngine.data.sledLane;
    d["advancedLaneRecoveryS"]=advancedEngine.data.laneRecoveryS;
    d["forceMeasured"]=false; // no calibrated rope-force sensor is wired
  }
  if(controller.feedback.seenBus&&std::isfinite(controller.feedback.voltage)&&millis()-controller.feedback.busAt<=250)
    d["busVoltage"]=controller.feedback.voltage;
  else d["busVoltage"]=nullptr;
  if(controller.feedback.seenTemp&&millis()-controller.feedback.tempAt<=250){
    d["motorTempC"]=controller.feedback.motorC;d["fetTempC"]=controller.feedback.fetC;
  }else {d["motorTempC"]=nullptr;d["fetTempC"]=nullptr;}
  d["encoderFresh"]=controller.feedback.seenEncoder&&millis()-controller.feedback.encoderAt<=250;
  d["time"]=millis()/1000.0;emit(d,512);   // telemetry leaves room for replies (Nov 27, 2026)
}
void setup(){
  pinMode(STOP_PIN,INPUT_PULLUP); // Pin 3 is left unused (no reference button).
#if defined(ARDUINO_ARCH_ESP32)
  hw::beginSerial(); // USB Serial/JTAG with whole-line buffers, no log text. Never waits for a USB host.
#else
  Serial.begin(115200); // Never wait for a USB host.
#endif
  can.begin();can.setBaudRate(commissioning::CAN_BITRATE);can.enableFIFO();
  idle();lastTick=micros();
}
void loop(){
  receiveCan();receiveSerial();
  const uint32_t us=micros(),now=millis();
  if(uint32_t(us-lastTick)>=1000){
    float dt=uint32_t(us-lastTick)/1000000.f;lastTick=us;
    State before=controller.state;float requestedN=-1;
    if(advancedSelected){
      requestedN=0;
      if(controller.state==State::Running){
        const float pos=(controller.feedback.turns-controller.zeroTurns)*PI2*controller.limits.radiusM*controller.limits.payoutSign;
        const float vel=controller.feedback.turnsPerSecond*PI2*controller.limits.radiusM*controller.limits.payoutSign;
        const auto& result=advancedEngine.step(dt,pos,vel);
        requestedN=result.forceN;
        if(result.state==advanced::State::Fault)controller.trip(result.reason?result.reason:"advanced_fault");
        else if(result.completed||result.state==advanced::State::Slip){advancedEngine.stop();controller.stop();}
      }
    }
    Output out=controller.tick(now,dt,stopClosed(),requestedN);
    if(advancedSelected&&!controller.active())advancedEngine.stop();
    if(!controller.active()&&before!=controller.state)idle();
    if(uint32_t(now-lastTorque)>=10){
      lastTorque=now;
      if(controller.active()){
        // Closed loop is requested once per start. Repeated requests must not feed
        // watchdog indefinitely if the drive never entered the requested state.
        if(!(out.velocity?velocity(out.velTurns):torque(out.torqueNm))){controller.trip("can_tx");idle();}
      }else idle();
    }
  }
  if(controller.state==State::Arming&&!closedRequested){
    if(limitsReadBack()){closedRequested=true;if(!axisState(8)){controller.trip("can_tx");idle();}}
    else if(uint32_t(now-lastLimitRead)>=20){
      static bool again=false;lastLimitRead=now;again=!again;                        // read them; every other time write them again first
      if(!again){writeEndpoint(odrive_endpoints::torqueMax,expectedTorque);writeEndpoint(odrive_endpoints::torqueMin,-expectedTorque);}
      readEndpoint(odrive_endpoints::torqueMax);readEndpoint(odrive_endpoints::torqueMin);
    }
  }
  if(resetPending&&uint32_t(now-resetAt)>=180){
    resetPending=false;const bool ok=controller.reset(millis(),stopClosed());if(ok)advancedEngine.reset();
    ack(resetSeq,ok,ok?nullptr:"fault_condition_persists");
  }
  // One question at a time. All of them in one burst (9 to 11 messages) overran the 8 transmit mailboxes, and what does not fit is never sent:
  // on V0 the watchdog readings were the ones lost, and Find zero stopped with drive_watchdog (November 24, 2026).
  if(uint32_t(now-lastRequest)>=10){
    static const uint8_t fast[]={0x1c,0x01,0x1c,0x03,0x1c,0x15,0x1c,0x17};static uint8_t next=0; // the torque every 20 ms, the rest every 80; the position comes by itself every 10
    lastRequest=now;sendCan(fast[next],nullptr,8,true);next=uint8_t((next+1)%8);
  }
  if(uint32_t(now-lastSlowRequest)>=100){
    static uint8_t next=0;lastSlowRequest=now;                                        // each every 400 ms
    if(next==0)sendCan(0x00,nullptr,8,true);
    else if(next==1)readEndpoint(commissioning::WATCHDOG_ENABLE_ENDPOINT);
    else if(next==2)readEndpoint(commissioning::WATCHDOG_TIMEOUT_ENDPOINT);
    else readEndpoint(odrive_endpoints::motorThermistorEnable);
    next=uint8_t((next+1)%4);
  }
  if(uint32_t(now-lastTelemetry)>=(controller.active()?20u:50u)){lastTelemetry=now;telemetry();}   // 50 a second while the motor is on: the screen's graph
}
