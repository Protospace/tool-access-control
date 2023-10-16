#ifndef MQTT_H
#define MQTT_H

#include "Arduino.h"
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "definitions.h"
#include "conf.h"

extern unsigned long now;
extern unsigned long lastReconnectAttempt;
extern boolean node_connected;
//extern long serial_num;

extern char sensorname[];// sensor name
extern char sensorpass[]; //sensor password
extern int sensortype;
extern char mqtt_broker[];
extern char url[];
//extern char serial[]; // sensor serial
extern char topic_set[];
extern bool relay_state;
extern byte rfid_bytebuf[5];

//extern unsigned long red_fastblink_time = 0;
//extern unsigned long green_fastblink_time = 0;

void set_topic(const char topic_name[]);
void setup_mqtt();
void check_mqtt();
void reconnect();
void callback(char* topic, byte* payload, unsigned int length);
String get_sensortype(int type);
void send_rfid_id();
void send_off_cmd();
void codeUpgrade(String upgrade_url);
#endif