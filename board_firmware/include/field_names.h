#ifndef FIELD_NAMES_H
#define FIELD_NAMES_H

#include "Arduino.h"

const char dev_name[] PROGMEM = "Device Name";
const char dev_pass[] PROGMEM = "Device Password";
const char dev_type[] PROGMEM = "Device Type";
const char mqtt_brk[] PROGMEM = "MQTT Broker";
const char upg_url[]  PROGMEM = "Upgrade URL";

const char COMMON[]   PROGMEM = "Common";
const char LATHE[]    PROGMEM = "Lathe";
const char MILL[]     PROGMEM = "Mill";
const char WOOD[]     PROGMEM = "Wood";
const char WOOD2[]    PROGMEM = "Wood2";
const char CNC[]      PROGMEM = "CNC";

#endif // FIELD_NAMES_H