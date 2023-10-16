#ifndef UTIL_H
#define UTIL_H

#include <WiFiManager.h>
#include "definitions.h"
#include "mqtt.h"
#include "conf.h"

extern byte start_buttonstate;
extern byte buttonstate;
extern bool relay_state;
extern bool initial_wifi_setup;

extern bool blink_red;
extern bool blink_green;
extern bool fastblink_red;
extern bool fastblink_green;

extern bool red_led_state;
extern bool green_led_state;

extern unsigned long red_led_time;
extern unsigned long green_led_time;

extern unsigned long red_fastblink_time;
extern unsigned long green_fastblink_time;
extern unsigned long button_timer;
extern byte fastblink_counter;

void check_button_state();
void change_system_led(byte);
void change_led_state(byte, bool);
void blink_check();

#endif