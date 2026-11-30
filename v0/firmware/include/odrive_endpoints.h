#pragma once
// Generate from the actual ODrive's official 0.6.12-1 flat_endpoints.json with
// tools/extract_endpoints.py. Zero placeholders deliberately prevent arming.
namespace odrive_endpoints {
constexpr unsigned short watchdogEnable=0,watchdogTimeout=0,motorThermistorEnable=0;
constexpr unsigned short torqueMax=0,torqueMin=0;
constexpr unsigned char hwProductLine=0,hwVersion=0,hwVariant=0;
}
