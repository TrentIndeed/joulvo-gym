#pragma once
#include "control_core.h"
namespace kinetiq {
inline uint32_t readU32(const uint8_t* p){return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);}
inline void putU32(uint8_t* p,uint32_t v){for(int i=0;i<4;i++)p[i]=uint8_t(v>>(8*i));}
inline float readFloat(const uint8_t* p){uint32_t bits=readU32(p);float f;static_assert(sizeof f==4,"float32 required");memcpy(&f,&bits,4);return f;}
inline void putFloat(uint8_t* p,float f){uint32_t bits;memcpy(&bits,&f,4);putU32(p,bits);}
inline uint16_t canId(uint8_t node,uint8_t command){return (uint16_t(node)<<5)|command;}
// Decoder rejects wrong nodes, remote/extended frames and short payloads.
inline bool decode(Feedback& f,uint8_t node,uint32_t id,const uint8_t* d,uint8_t len,
                   bool extended,bool remote,uint32_t now,uint16_t watchdogEnable,uint16_t watchdogTimeout,uint16_t thermistorEnable=0,
                   uint16_t torqueMax=0,uint16_t torqueMin=0){
  if(extended||remote||id>0x7ff||(id>>5)!=node||len>8)return false;
  const uint8_t command=id&31;
  if(command==0x01){if(len<7)return false;}
  else if(command==0x05){if(len<5)return false;}
  else if(len!=8)return false;
  switch(id&31){
    case 0x00:f.versionOk=d[0]==2&&d[4]==0&&d[5]==6&&d[6]==12&&d[7]==0;
      f.hwProductLine=d[1];f.hwVersion=d[2];f.hwVariant=d[3];f.versionAt=now;return true;
    case 0x01:f.axisError=readU32(d);f.axisState=d[4];f.heartbeatAt=now;f.seenHeartbeat=true;return true;
    case 0x03:f.activeErrors=readU32(d);f.disarmReason=readU32(d+4);f.errorAt=now;f.seenError=true;return true;
    case 0x09:f.turns=readFloat(d);f.turnsPerSecond=readFloat(d+4);f.encoderAt=now;f.seenEncoder=true;return true;
    case 0x15:f.fetC=readFloat(d);f.motorC=readFloat(d+4);f.tempAt=now;f.seenTemp=true;return true;
    case 0x17:f.voltage=readFloat(d);f.busAt=now;f.seenBus=true;return true;
    case 0x1c:f.torqueEstimate=readFloat(d+4);f.torqueAt=now;f.seenTorque=true;return true; // Get_Torques: target, estimate
    case 0x05:{uint16_t ep=uint16_t(d[1])|(uint16_t(d[2])<<8);
      if(watchdogEnable&&ep==watchdogEnable){f.watchdogEnabled=d[4]==1;f.watchdogEnableAt=now;return true;}
      if(thermistorEnable&&ep==thermistorEnable){f.motorThermistorEnabled=d[4]==1;f.thermistorEnableAt=now;return true;}
      if(watchdogTimeout&&ep==watchdogTimeout&&len==8){f.watchdogSeconds=readFloat(d+4);f.watchdogTimeoutAt=now;return true;}
      if(torqueMax&&ep==torqueMax&&len==8){f.torqueMax=readFloat(d+4);f.torqueMaxAt=now;return true;}
      if(torqueMin&&ep==torqueMin&&len==8){f.torqueMin=readFloat(d+4);f.torqueMinAt=now;return true;}
      return false;}
    default:return false;
  }
}
}
