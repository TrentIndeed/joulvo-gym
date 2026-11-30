#pragma once
#include <ArduinoJson.h>
#include "control_core.h"
namespace kinetiq {
inline bool validEnvelope(JsonVariantConst raw){
  return raw.is<JsonObjectConst>()&&raw["v"].is<uint32_t>()&&raw["v"].as<uint32_t>()==1&&
    raw["seq"].is<uint32_t>()&&raw["op"].is<const char*>();
}
inline bool parseProfile(JsonVariantConst raw,Profile& p){
  if(!raw.is<JsonObjectConst>()||!raw["mode"].is<const char*>()||
     !raw["returnMode"].is<const char*>()||!raw["targetLb"].is<float>()||
     !raw["intensityPercent"].is<float>()||!raw["travelM"].is<float>()||
     !raw["repTarget"].is<uint32_t>())return false;
  if(!parseMode(raw["mode"],p.mode))return false;
  const char* r=raw["returnMode"];p.sameReturn=!strcmp(r,"same");
  if(!p.sameReturn&&!parseMode(r,p.returnMode))return false;
  p.targetLb=raw["targetLb"];p.intensityPercent=raw["intensityPercent"];
  p.travelM=raw["travelM"];p.repTarget=raw["repTarget"];return true;
}
}
