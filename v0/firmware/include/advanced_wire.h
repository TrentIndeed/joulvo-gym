#pragma once
#include <ArduinoJson.h>
#include <cstring>
#include "advanced_core.h"
namespace kinetiq { namespace advanced {
inline bool parse(JsonVariantConst raw,Profile& out){
  if(!raw.is<JsonObjectConst>())return false;
  Profile p;
  for(JsonPairConst pair:raw.as<JsonObjectConst>()){
    const char* k=pair.key().c_str();JsonVariantConst v=pair.value();
    if(!strcmp(k,"schemaVersion")){if(!v.is<uint32_t>()||v.as<uint32_t>()!=2)return false;}
    else if(!strcmp(k,"name")){if(!v.is<const char*>()||!strlen(v.as<const char*>())||strlen(v.as<const char*>())>80)return false;}
    else if(!strcmp(k,"mode")){
      if(!v.is<const char*>())return false;
      bool found=false;
      for(uint8_t i=0;i<9;i++)if(!strcmp(v.as<const char*>(),modeName(Mode(i)))){p.mode=Mode(i);found=true;}
      if(!found)return false;
    }
    else if(!strcmp(k,"returnPolicy")){
      if(!v.is<const char*>())return false;
      const char* s=v.as<const char*>();
      if(!strcmp(s,"same"))p.returnPolicy=Return::Same;else if(!strcmp(s,"weight"))p.returnPolicy=Return::Weight;
      else if(!strcmp(s,"speed"))p.returnPolicy=Return::Speed;else return false;
    }
    else if(!strcmp(k,"feel")){
      if(!v.is<const char*>())return false;
      const char* s=v.as<const char*>();
      if(!strcmp(s,"normal"))p.feel=Feel::Normal;else if(!strcmp(s,"intense"))p.feel=Feel::Intense;else return false;
    }
    else if(!strcmp(k,"bandCurve")){
      if(!v.is<const char*>())return false;
      const char* s=v.as<const char*>();
      if(!strcmp(s,"power"))p.bandLog=false;else if(!strcmp(s,"log"))p.bandLog=true;else return false;
    }
    else if(!strcmp(k,"repTarget")){if(!v.is<uint32_t>())return false;p.repTarget=v.as<uint32_t>();}
    else if(!strcmp(k,"curve")){
      if(!v.is<JsonArrayConst>()||v.size()<2||v.size()>64)return false;
      p.curveCount=0;
      for(JsonVariantConst point:v.as<JsonArrayConst>()){
        if(!point.is<JsonArrayConst>()||point.size()!=2||!point[0].is<float>()||!point[1].is<float>())return false;
        p.curve[p.curveCount++]={point[0].as<float>(),point[1].as<float>()};
      }
    }
#define BOOL_FIELD(name) else if(!strcmp(k,#name)){if(!v.is<bool>())return false;p.name=v.as<bool>();}
    BOOL_FIELD(inverseChain) BOOL_FIELD(bandInverse) BOOL_FIELD(learnRom) BOOL_FIELD(eccentricHold)
    BOOL_FIELD(autoLoad) BOOL_FIELD(slipProtection)
#undef BOOL_FIELD
#define FLOAT_FIELD(name) else if(!strcmp(k,#name)){if(!v.is<float>())return false;p.name=v.as<float>();}
    FLOAT_FIELD(forceN) FLOAT_FIELD(travelM) FLOAT_FIELD(startM) FLOAT_FIELD(eccentricPercent)
    FLOAT_FIELD(chainPercent) FLOAT_FIELD(mountainPercent) FLOAT_FIELD(bandExponent) FLOAT_FIELD(speedMps)
    FLOAT_FIELD(returnForceN) FLOAT_FIELD(returnSpeedMps) FLOAT_FIELD(damperNsM) FLOAT_FIELD(minForceN)
    FLOAT_FIELD(curveMaxN) FLOAT_FIELD(isometricPositionM) FLOAT_FIELD(bodyMassKg) FLOAT_FIELD(cardioLevel)
    FLOAT_FIELD(distanceTargetM) FLOAT_FIELD(sledMassKg) FLOAT_FIELD(autoUnloadHoldS) FLOAT_FIELD(assistAfterS)
    FLOAT_FIELD(accessoryForceN) FLOAT_FIELD(durationS)
#undef FLOAT_FIELD
    else return false;
  }
  if(!p.valid())return false;
  out=p;return true;
}
} }
