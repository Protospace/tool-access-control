#include "mqtt.h"
#include "rfid.h"
#include "util.h"
#include "flash.h"
#include "messages.h"
#include "secrets.h"

//WiFiClient WifiClient;
//PubSubClient mqtt_client(WifiClient);
//TLS setup
WiFiClientSecure WifiClient;         /* Secure client connection class, as opposed to WiFiClient */
PubSubClient mqtt_client(WifiClient);

unsigned long lastReconnectAttempt = 0;
boolean node_connected = false;

char topic_set[30];

extern char rfid_tag_str[RFID_BUF_SIZE+1];
extern bool cache_downloaded;
extern struct cache_db rfid_db;

extern char sensorname[];// sensor name
extern char sensorpass[]; //sensor password
extern int sensortype;
extern char mqtt_broker[];
extern char url[];

void set_topic(const char topic_name[])
{
    topic_set[0] = 0;
    strcat(topic_set,sensorname);
    strcat(topic_set,topic_name);
}

void setup_mqtt()
{
    /* Configure secure client connection */
    //WifiClient.setCACert(caCert);
    //WifiClient.setTrustAnchors(&caCertX509);         /* Load CA cert into trust store */
    WifiClient.allowSelfSignedCerts();               /* Enable self-signed cert support */
    //WifiClient.setFingerprint(mqttCertFingerprint);  /* Load SHA1 mqtt cert fingerprint for connection validation */

    WifiClient.setInsecure();

    mqtt_client.setServer(mqtt_broker, 1883);
    mqtt_client.setCallback(callback);

}


void check_mqtt()
{
    if (!mqtt_client.connected()) 
    {
        Serial.printf("MQTT State: %d\n",mqtt_client.state());
        unsigned long now = millis();
        if(now < lastReconnectAttempt) //millis rollover check
            lastReconnectAttempt = now;

        if (now - lastReconnectAttempt > 10000 || lastReconnectAttempt == 0) 
        {
            node_connected = false;
            lastReconnectAttempt = now;
            reconnect();
        }
    }
    if (mqtt_client.connected())
    {
        if (!node_connected)
        {
            node_connected = true;
            blink_red = false;
            red_led_state = LED_ON;
            change_led_state(RED_LED, red_led_state);
        }
        
    }
    mqtt_client.loop();
}

String get_sensortype(int type)
{
    String type_str;
    switch(sensortype)
        { 
            case 1:
                type_str = "common";
                break;
            case 2:
                type_str = "lathe";
                break;
            case 3:
                type_str = "mill";
                break;
            case 4:
                type_str = "wood";
                break;
            case 5:
                type_str = "wood2";
                break;
            case 6:
                type_str = "cnc";
                break;
        }
    return type_str;
}

void send_rfid_id()
{
    if (mqtt_client.connected()) {
        StaticJsonDocument<100> doc;
        //doc["sensorname"] = sensorname;
        String sensortype_str = get_sensortype(sensortype);
        doc["rfid_tag"] = rfid_tag_str;//String(rfid_tag_str);
        doc["type"] = sensortype_str;
        char text_b[100];
        serializeJson(doc, text_b);
        set_topic(RFID_OUT);
        Serial.println(topic_set);
        mqtt_client.publish(topic_set,text_b);
    }
    else
    {
       //RFID tag read without broker connection
       bool cache_check = false;

       for(int i = 0; i < CACHE_SIZE;  i++)
       {
           bool byte_check = true;
           for (int j = 0; j < 5;  j++)
           {
               if(rfid_db.card_id[i][j] != rfid_bytebuf[j])
                {
                    byte_check = false;
                    break;
                }
           }
           if(byte_check)
           {
               cache_check = true;
               break;
           }

       }

       if(cache_check)
       {
            Serial.println(CACHE_CARDFOUND);
            Serial.println(RELAY_ON);
            relay_state = true;
            digitalWrite(RELAY_PIN, HIGH);
            green_led_state = LED_ON;
            change_led_state(GRN_LED, green_led_state);
       }
       else
       {
           Serial.println(CACHE_CARDNOTFOUND);
           Serial.println(RFID_INVALID);
           blink_red = false;
           fastblink_red = true;
           unsigned long now = millis();
           red_fastblink_time = now;
           fastblink_counter = FASTBLINK_COUNT;
       }
    }
}


void send_off_cmd()
{
  
    if (mqtt_client.connected()) {
        StaticJsonDocument<100> doc;
        doc["relay"] = 0;
        char text_b[100];
        serializeJson(doc, text_b);
        set_topic(RELAY_OUT);
        Serial.println(topic_set);
        mqtt_client.publish(topic_set,text_b);
    }
}

void reconnect() {
    // Loop until we're reconnected
    char text_msg[32];
    Serial.print(MQTT_STARTCONN);
    mqtt_client.connect(sensorname, sensorname, sensorpass);
    delay(100);
    if (mqtt_client.connected()) 
    {
        blink_red = false;
        red_led_state = LED_ON;
        change_led_state(RED_LED, red_led_state);
        lastReconnectAttempt = 0;
        Serial.println(MQTT_CONN);

        // Once connected, publish an announcement...
        set_topic(CONNECT_OUT);
        String str_msg = String(sensorname) + "," + String(VERSION) + "," + get_sensortype(sensortype);// + "," + capability;
        str_msg.toCharArray(text_msg, 32);
        mqtt_client.publish(topic_set, text_msg);

        set_topic(PING_IN);
        mqtt_client.subscribe(topic_set);
        mqtt_client.loop();
        set_topic(RELAY_IN);
        mqtt_client.subscribe(topic_set);
        mqtt_client.loop(); 
        set_topic(UPDATE_IN);
        mqtt_client.subscribe(topic_set);
        mqtt_client.loop(); 
        set_topic(REBOOT_IN);
        mqtt_client.subscribe(topic_set);
        mqtt_client.loop();
        if(!cache_downloaded)
        {
            byte cache_try=2;
            while(cache_try && !cache_downloaded)
            {
                cache_try -=1;
                if(download_cache(String(auth)))
                {
                    cache_downloaded = true;
                    save_cache();
                }
            }

        }

    } 
    else 
    {
    blink_red = true;
    red_led_time = 0; //reset blink timer
    lastReconnectAttempt = millis();
    Serial.println();
    Serial.print(MQTT_FAILED);
    Serial.print(mqtt_client.state());
    Serial.println(MQTT_TRYAGAIN);
    // Wait 10 seconds before retrying
    }
}

void callback(char* topic_in, byte* payload, unsigned int length) {
    Serial.print(MQTT_MSG);
    Serial.print(topic_in);
    Serial.println("] ");
    StaticJsonDocument<100> doc;
    int topic_idx = 0;
    char rec_topic[20];
    int rec_topic_idx = 0;
    bool delim_met = false;
    char text_msg[50];
    while(topic_in[topic_idx] != 0)
    {
    if(topic_in[topic_idx] == 47)  // 47 = "/" topic delimiter
    {
        delim_met = true;
    }
    if(delim_met)
    {
        rec_topic[rec_topic_idx] = topic_in[topic_idx];
        rec_topic_idx++;
    }

    topic_idx++;
    }
    rec_topic[rec_topic_idx] = 0;


    DeserializationError err = deserializeJson(doc, payload);
    if(err)
    {
        Serial.print(JSON_DSER_FAIL_CODE);
        Serial.println(err.c_str());
    }
    if (String(rec_topic)==PING_IN && !err)
    {
        Serial.println(MQTT_PING);
        auto ping_msg = doc["ping"].as<int>();
        //const char* ping_msg = doc["ping"];
        Serial.println(ping_msg);
        doc.remove("ping");
        doc["pong"] = ping_msg;
        serializeJson(doc, text_msg);
        set_topic(PONG_OUT);
        mqtt_client.publish(topic_set, text_msg);
    }


    if (String(rec_topic)==REBOOT_IN)  //reboot
    {
        Serial.println(MQTT_MSG_REBOOT);
        digitalWrite(0, LOW);
        delay(1000);
        ESP.restart();
        delay(5000);
    }
  
    if (String(rec_topic)==UPDATE_IN)  //code upgrade
    {
        Serial.println(MQTT_MSG_UPGRADE);
        auto upgrade_msg = doc["update"].as<const char*>();
        String upgrade_url = "/firmware/" + String(upgrade_msg);
        Serial.println(upgrade_url);
        codeUpgrade(upgrade_url);
        ESP.restart();
    }

    if (String(rec_topic)==RELAY_IN && !err)
    {

        auto new_state = doc["relay"].as<int>();
        Serial.print(MQTT_MSG_RELAY);
        Serial.println(new_state);
        if(new_state && !relay_state)
        {
            Serial.println(MQTT_MSG_RELAYON);
            relay_state = true;
            digitalWrite(RELAY_PIN, HIGH);
            green_led_state = LED_ON;
            change_led_state(GRN_LED, green_led_state);
        }
        else if(!new_state && relay_state)
        {
            Serial.println(MQTT_MSG_RELAYOFF);
            relay_state = false;
            digitalWrite(RELAY_PIN, LOW);
            green_led_state = LED_OFF;
            change_led_state(GRN_LED, green_led_state);
        }

        if(new_state == 0)
        {
            Serial.println(MQTT_MSG_BADRFID);
            fastblink_red = true;
            unsigned long now = millis();
            red_fastblink_time = now;
            fastblink_counter = FASTBLINK_COUNT;
        }
    }

}