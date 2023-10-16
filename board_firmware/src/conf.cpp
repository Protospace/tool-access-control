#include "field_names.h"
#include "messages.h"

#include <FS.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

extern char sensorname[]; // sensor name
extern char sensorpass[]; //sensor password
extern int sensortype;
extern char mqtt_broker[];
extern char url[];

bool read_config_file()
{
    if (LittleFS.begin()) {
        Serial.println(CONFG_FSOK);
        if (LittleFS.exists("/config.json")) 
        {
            //file exists, reading and loading
            File configFile = LittleFS.open("/config.json", "r");
            if (configFile) 
            {
                size_t size = configFile.size();
                // Allocate a buffer to store contents of the file.
                byte buf[1024];
                configFile.read(buf, size);
                configFile.close();
                DynamicJsonDocument  jsonBuffer(512);
                DeserializationError error = deserializeJson(jsonBuffer, buf);
                if (!error) {
                    Serial.println("\nparsed json");
                    auto namebuff = jsonBuffer["sensorname"].as<const char*>();
                    strcpy(sensorname, namebuff);
                    auto passbuff = jsonBuffer["sensorpass"].as<const char*>();
                    strcpy(sensorpass, passbuff);
                    auto typebuff = jsonBuffer["sensortype"].as<int>();
                    sensortype = typebuff;
                    auto mqttbuff = jsonBuffer["mqtt_broker"].as<const char*>();
                    strcpy(mqtt_broker, mqttbuff);
                    auto urlbuff = jsonBuffer["url"].as<const char*>();
                    strcpy(url, urlbuff);
                    return true;
                } 
                else 
                {
                    Serial.println(CONFG_NOLOAD);
                }
            }
            else
            {
                Serial.println(CONFG_NOOPEN);
            }
        }
        else
        {
            Serial.println(CONFG_NOOPEN);
        } 
    } 
    else 
    {
    Serial.println(CONFG_FSFAIL);
    }
    return false;
}


void save_config_file()
{
    DynamicJsonDocument  jsonBuffer(512);

    jsonBuffer["sensorname"] = sensorname;
    jsonBuffer["sensorpass"] = sensorpass;
    jsonBuffer["sensortype"] = sensortype;
    jsonBuffer["mqtt_broker"] = mqtt_broker;
    jsonBuffer["url"] = url;


    File configFile = LittleFS.open("/config.json", "w");
    if (!configFile) 
    {
        return;
    }
    serializeJson(jsonBuffer, Serial);
    serializeJson(jsonBuffer, configFile);
    configFile.close();
}

void format_fs()
{
    if (!LittleFS.format()) 
    {
        return;
    }
}

