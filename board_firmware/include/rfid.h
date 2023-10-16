#ifndef RFID_H
#define RFID_H

#include "Arduino.h"
#include <SoftwareSerial.h>

#include "definitions.h"

#define RFID_RX_PIN 2
#define RFID_TX_PIN 0
#define BAUD_RATE 9600

extern bool relay_state;

void start_softser();
void rfid_buf_flush();
bool check_rfid();

#endif