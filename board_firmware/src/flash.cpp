#include "flash.h"
#include "messages.h"
#include "definitions.h"

#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

byte cache_slot = 0;
struct cache_db rfid_db;
extern bool cache_loaded;

extern int sensortype;
extern char url[51];
extern uint16_t http_port;

uint32_t get_crc32(uint8_t *bytes, uint32_t size)
{
    uint32_t crc = 0;

    while (size--) 
    {
        crc ^= *bytes++;
        for (uint32_t j = 0; j < 8; j++) 
        {
            crc = (crc >> 1) ^ (-int(crc & 1) & 0xEDB88320);
        }
    }
    return ~crc;
}

uint32_t cache_crc32(void)
{
    return get_crc32((uint8_t*)&rfid_db, sizeof(rfid_db) -4);  // Skip crc32
}

bool download_cache(String auth)
{
    WiFiClient httpclient;
    HTTPClient http;
    char path[20];
    switch(sensortype)
    {
        case 1:
            strcpy(path, "/common_json");
            break;
        case 2:
            strcpy(path, "/lathe_json");
            break;
        case 3:
            strcpy(path, "/mill_json");
            break;
        case 4:
            strcpy(path, "/wood_json");
            break;
        case 5:
            strcpy(path, "/wood2_json");
            break;
        case 6:
            strcpy(path, "/cnc_json");
            break;
    }
    if (http.begin(httpclient, url, http_port, path))
    {
        http.addHeader("auth", auth);
        int httpCode = http.GET();
        // httpCode will be negative on error
        if (httpCode > 0) 
        {
            // HTTP header has been send and Server response header has been handled
            Serial.printf("[HTTP] GET... code: %d\n", httpCode);

            // file found at server
            if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) 
            {
                Serial.println(http.getString());
                Serial.println(ESP.getFreeHeap());
                DynamicJsonDocument  jsonBuffer(JSON_BUFFER);
                Serial.println(ESP.getFreeHeap());
                Serial.printf("Capacity: %d\n", jsonBuffer.capacity());
                DeserializationError error = deserializeJson(jsonBuffer, http.getString());
                Serial.printf("Memory Usage: %d\n", jsonBuffer.memoryUsage());
                if(!error)
                {
                    auto timebuff = jsonBuffer["timestamp"].as<unsigned long>();
                    rfid_db.timestamp = timebuff;
                    for(unsigned int i=0; i< jsonBuffer["cards"].size() && i < CACHE_SIZE; i++)
                    {
                        // divide long long card id to 5 bytes array
                        auto idbuff = jsonBuffer["cards"][i].as<unsigned long long>();
                        for (int j = 0; j < 5;  j++)
                        {
                            rfid_db.card_id[i][j] = (idbuff >> (8*j)) & 0xFF;
                        }
                    }
                    return true;
                }
                else
                {
                    Serial.println(JSON_DSER_ERROR);
                    switch (error.code()) {
                        case DeserializationError::InvalidInput:
                            Serial.println(INVALID_INPUT);
                            break;
                        case DeserializationError::NoMemory:
                            Serial.println(JSON_MEM_ERROR);
                            break;
                        default:
                            Serial.println(JSON_DSER_FAIL);
                            break;
                    }
                }
            }
        }
        else 
        {
            Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
        }
    }
    return false;
}



void save_cache()
{
    rfid_db.crc32 = cache_crc32();
    if (ESP.flashEraseSector(CACHE_LOCATION + cache_slot)) 
    {
        delay(10);
        ESP.flashWrite((CACHE_LOCATION + cache_slot) * SPI_FLASH_SEC_SIZE, (uint32*)&rfid_db, sizeof(rfid_db));
        Serial.print(CACHE_SAVED);
        Serial.println(cache_slot);
        cache_slot+=1;
        if (cache_slot >= CACHE_ROTATES)
        {
            cache_slot = 0;
        }
    }
}


void load_cache(void)
{
    uint32_t timestamp = 0;
    for (int i = 0; i < CACHE_ROTATES; i++) 
        {
            ESP.flashRead((CACHE_LOCATION + i) * SPI_FLASH_SEC_SIZE, (uint32*)&rfid_db, sizeof(rfid_db));
            bool crc_valid = (rfid_db.crc32 == cache_crc32());
            if (crc_valid && rfid_db.timestamp) 
            {
                Serial.printf("Flash Slot: %d, Timestamp:", i);
                Serial.println(rfid_db.timestamp);
                if(rfid_db.timestamp > timestamp)
                {
                    timestamp = rfid_db.timestamp;
                    cache_slot = i;
                }
            }
        }
    if (timestamp > 0) 
    {
        ESP.flashRead((CACHE_LOCATION + cache_slot) * SPI_FLASH_SEC_SIZE, (uint32*)&rfid_db, sizeof(rfid_db));
        cache_loaded = true;
        Serial.print(CACHE_LOADED);
        Serial.println(cache_slot);
        Serial.print("Timestamp: ");
        Serial.println(timestamp);
        cache_slot +=1;
        if (cache_slot >= CACHE_ROTATES)
        {
            cache_slot = 0;
        }
    }
    else
    {
        cache_slot = 0;
        Serial.println(CACHE_NOTFOUND);
    }
}