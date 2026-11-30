// Runs a script through the real control core (bench build) and prints every step: tools/check_trainer_law.py compares it with tools/trainer_law.js.
#include "commissioning.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace kinetiq;
int main(){
  Controller c(commissioning::limits());
  uint32_t now=1000;auto& f=c.feedback;
  f.versionOk=f.watchdogEnabled=true;f.watchdogSeconds=.25f;f.seenHeartbeat=f.seenEncoder=f.seenBus=f.seenTemp=f.seenError=f.seenTorque=true;f.voltage=38;f.fetC=30;f.axisState=1;
  const float turnM=c.turnM();const int sign=c.limits.payoutSign;
  auto fresh=[&]{f.versionAt=f.watchdogEnableAt=f.watchdogTimeoutAt=f.heartbeatAt=f.busAt=f.tempAt=f.errorAt=now;};
  std::string line;std::cout<<std::setprecision(7);
  while(std::getline(std::cin,line)){
    std::istringstream in(line);std::string op;in>>op;
    if(op=="T"){                                  // milliseconds, x and its step, v, axis, inward torque: one line per 10 ms frame, 10 control ticks
      double x,v;int axis;double torque;in>>x>>v>>axis>>torque;
      f.turns=float(x/turnM)*sign;f.turnsPerSecond=float(v/turnM)*sign;f.axisState=uint8_t(axis);f.encoderAt=now;f.torqueEstimate=float(-sign*torque);f.torqueAt=now;
      Output o;
      for(int i=0;i<10;i++){fresh();f.torqueAt=now-uint32_t(i);o=c.tick(now,.001f,true);now++;}
      const float pull=o.torqueNm*-sign/(NEWTONS_PER_LB*c.limits.radiusM);
      std::cout<<"T "<<stateName(c.state)<<' '<<c.positionM<<' '<<c.forceLb<<' '<<pull<<' '<<c.reps<<' '<<c.referenced<<' '<<c.homing<<' '<<c.frictionLb()<<' '<<(o.velocity?o.velTurns*sign*turnM:0.f)<<' '<<(c.fault?c.fault:"-")
        <<' '<<c.letGo<<' '<<c.letGoCount<<' '<<(c.letGoWhy?c.letGoWhy:"-")<<'\n';
      continue;
    }
    bool ok=false;fresh();f.encoderAt=now;
    if(op=="P"||op=="J"){
      std::string m,r;Profile p;in>>m>>r>>p.targetLb>>p.intensityPercent>>p.travelM>>p.repTarget;
      parseMode(m.c_str(),p.mode);p.sameReturn=r=="same";if(!p.sameReturn)parseMode(r.c_str(),p.returnMode);
      ok=op=="P"?c.configure(p):c.adjust(p);
    }else if(op=="A")ok=c.arm(now,true);
    else if(op=="H")ok=c.beginHome(now,true);
    else if(op=="S"){c.stop();ok=true;}
    else if(op=="R")ok=c.reset(now,true);
    else if(op=="B"){c.heartbeat(now);ok=true;}
    else {float a=0;in>>a;
      if(op=="F")ok=c.setFrictionShare(a);else if(op=="G")ok=c.setLetGo(int(a));else if(op=="W")ok=c.setRamp(a);else if(op=="Q")ok=c.setSoftStart(a);else if(op=="E")ok=c.setRopeEnd(a);
      else if(op=="N"){now+=uint32_t(a);ok=true;}}
    std::cout<<op<<' '<<ok<<'\n';
  }
}
