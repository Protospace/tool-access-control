#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#define VERSION 21110901

#define DEFAULTNAME "PS-blank"
#define DEFAULTPASS "PS"  //Not used
#define OFF_BUT 13
#define RST_BUT 12
#define RED_LED 15
#define GRN_LED 16
#define RELAY_PIN 5

// free IO: 14

#define RFID_BUF_SIZE 10
#define RFID_TIMEOUT 500

#define BUTTON_DURATION 500

#define BUTTON_RESET_DURATION 10000

#define BLINK_DURATION 500
#define FASTBLINK_DURATION 100
#define FASTBLINK_COUNT 20

#define JSON_BUFFER 6500

#ifdef ESP8266
    #define ESP_TYPE 8266
    #include <ESP8266WiFi.h>
    #include <ESP8266HTTPClient.h>
    #include <ESP8266httpUpdate.h>
    #define LED_OFF HIGH
    #define LED_ON LOW
#endif

#ifdef ESP32
    #define ESP_TYPE 32
    #include <esp_wifi.h>
    #include <HTTPClient.h>
    #include <HTTPUpdate.h>
    #include <WiFi.h>
    #define LED_OFF LOW
    #define LED_ON HIGH
#endif

#define CONNECT_OUT "/connect_out"
#define REBOOT_IN "/reboot_in"
#define UPDATE_IN "/update_in"
#define PING_IN "/ping_in"
#define PONG_OUT "/pong_out"
#define VERSION_IN "/version_in"
#define VERSION_OUT "/version_out"

#define RFID_OUT "/rfid_out"
#define RELAY_IN "/relay_in"
#define RELAY_OUT "/relay_out"
#define CURRENT_IN "/current_in"
#define CURRENT_OUT "/current_out"

#define COM_REBOOT  98  // reboot
#define COM_UPGRADE 99  // code upgrade

#endif