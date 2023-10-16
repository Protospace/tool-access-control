#ifndef MESSAGES_H
#define MESSAGES_H


//Messages
const char CONFG_FSOK[]             PROGMEM = "mounted FS";
const char CONFG_FSFAIL[]           PROGMEM = "failed to mount FS";
const char CONFG_NOLOAD[]           PROGMEM = "failed to load config";
const char CONFG_NOOPEN[]           PROGMEM = "failed to open config file";
const char HTTP_NO_UPD[]            PROGMEM = "HTTP_UPDATE_NO_UPDATES";
const char HTTP_UPD_OK[]            PROGMEM = "HTTP_UPDATE_OK";
const char HTTP_UPD_FAILED[]        PROGMEM = "HTTP_UPDATE_FAILED Error (%d): %s";
const char SAVE_PARAM[]             PROGMEM = "Save Parameters";
const char SAVE_COMPLETED[]         PROGMEM = "Save completed";
const char WIFI_DELETE[]            PROGMEM = "Deleting WiFi config";
const char WIFI_FAIL[]              PROGMEM = "failed to connect";
const char WIFI_CONN[]              PROGMEM = "Connected to Wifi";
const char WIFI_NOCONF[]            PROGMEM = "Wireless not configured";
const char WIFI_NOAUTOCONN[]        PROGMEM = "Automatic connection failed";
const char CONF_LOADED[]            PROGMEM = "Configuration loaded";
const char CONF_NOCONF[]            PROGMEM = "Unable to load configuration";
const char BTN_PRESSED[]            PROGMEM = "Button pressed at startup";
const char BTN_RELEASED[]           PROGMEM = "Button released";
const char RELAY_ON[]               PROGMEM = "Relay on";
const char RELAY_OFF[]              PROGMEM = "Relay off";
const char FREE_HEAP[]              PROGMEM = "Free heap: ";
const char JSON_DSER_ERROR[]        PROGMEM = "Deserialization error!";
const char INVALID_INPUT[]          PROGMEM = "Invalid input!";
const char JSON_MEM_ERROR[]         PROGMEM = "Not enough memory";
const char JSON_DSER_FAIL[]         PROGMEM = "Deserialization failed";
const char JSON_DSER_FAIL_CODE[]    PROGMEM = "deserializeJson() failed with code ";
const char CACHE_SAVED[]            PROGMEM = "Cache saved to flash slot: ";
const char CACHE_LOADED[]           PROGMEM = "Cache loaded from flash slot: ";
const char CACHE_CARDFOUND[]        PROGMEM = "Card found in cache";
const char CACHE_CARDNOTFOUND[]     PROGMEM = "Card not found in cache";
const char CACHE_NOTFOUND[]         PROGMEM = "No Cache found in flash";
const char RFID_READ_TIMEOUT[]      PROGMEM = "RFID read timeout";
const char RFID_BUFFER_EXC[]        PROGMEM = "RFID buffer size exceeded";
const char RFID_TAGFOUND[]          PROGMEM = "RFID tag detected";
const char RFID_BAD_STARTVAL[]      PROGMEM = "RFID start value invalid";
const char RFID_CRC_READ[]          PROGMEM = "Checksum read: ";
const char RFID_CRC_CALC[]          PROGMEM = "Checksum calculated: ";
const char RFID_CRC_MATCH[]         PROGMEM = "Checksum matches";
const char RFID_CRC_MISMATCH[]      PROGMEM = "RFID checksum mismatch";
const char RFID_BAD_ENDVAL[]        PROGMEM = "RFID end value invalid";
const char RFID_INVALID[]           PROGMEM = "Invalid card!";
const char MQTT_STARTCONN[]         PROGMEM = "Attempting MQTT connection...";
const char MQTT_CONN[]              PROGMEM = "connected";
const char MQTT_FAILED[]            PROGMEM = "failed, rc=";
const char MQTT_TRYAGAIN[]          PROGMEM = ". Try again in 10 seconds";
const char MQTT_MSG[]               PROGMEM = "Message arrived \n[";
const char MQTT_PING[]              PROGMEM = "We are being pinged!";
const char MQTT_MSG_REBOOT[]        PROGMEM = "Rebooting";
const char MQTT_MSG_UPGRADE[]       PROGMEM = "Upgrading code";
const char MQTT_MSG_RELAY[]         PROGMEM = "Relay message: ";
const char MQTT_MSG_RELAYON[]       PROGMEM = "Relay on";
const char MQTT_MSG_RELAYOFF[]      PROGMEM = "Relay off";
const char MQTT_MSG_BADRFID[]       PROGMEM = "Invalid card!";

#endif //MESSAGES_H