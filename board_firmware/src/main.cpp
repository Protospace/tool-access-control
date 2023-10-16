#include "Arduino.h"
#include "definitions.h"
#include "field_names.h"
#include "messages.h"
#include "util.h"
#include "rfid.h"
#include "flash.h"
#include "mqtt.h"
#include "conf.h"

#include <WiFiManager.h>

char sensorname[33] = DEFAULTNAME; // sensor name
char sensorpass[33] = DEFAULTPASS; //sensor password
int sensortype = 1;

byte start_buttonstate = false;
byte buttonstate = false;
bool relay_state = false;
bool initial_wifi_setup = false;

bool blink_red = false;
bool blink_green = false;
bool fastblink_red = false;
bool fastblink_green = false;

bool red_led_state = false;
bool green_led_state = false;

unsigned long red_led_time = 0;
unsigned long green_led_time = 0;
unsigned long red_fastblink_time = 0;
unsigned long green_fastblink_time = 0;
unsigned long button_timer=0;
byte fastblink_counter = 0;

bool cache_loaded = false;
bool cache_downloaded = false;

extern uint16_t http_port;

WiFiManager wifiManager;

WiFiManagerParameter sensorname_field("sensorname", dev_name, "", 32);
WiFiManagerParameter sensorpass_field("sensorpass", dev_pass, "", 32);
WiFiManagerParameter sensortype_field;
WiFiManagerParameter mqtt_broker_field("mqtt_broker", mqtt_brk, mqtt_broker, 50);
WiFiManagerParameter url_field("url_field", upg_url, url, 50);

void codeUpgrade(String upgrade_url)
{
    WiFiClient httpclient;
    ESPhttpUpdate.setLedPin(GRN_LED, LED_ON);
    t_httpUpdate_return ret = ESPhttpUpdate.update(httpclient,url, http_port, upgrade_url);  //ESP8266

  switch(ret) 
  {
    case HTTP_UPDATE_FAILED:
        Serial.printf(HTTP_UPD_FAILED, ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str());
      break;

    case HTTP_UPDATE_NO_UPDATES:
      Serial.println(HTTP_NO_UPD);
      break;

    case HTTP_UPDATE_OK:
      Serial.println(HTTP_UPD_OK);
      break;
   }
   delay(10000);
}


String get_ssid()
{
  String val;
  #ifdef ESP32
    wifi_config_t conf;
    esp_wifi_get_config(WIFI_IF_STA, &conf);
    val = String(reinterpret_cast<char*>(conf.sta.ssid));
  #endif
  return val;
}

String getParam(String name)
{
  //read parameter from server, for customhmtl input
  String value;
  if(wifiManager.server->hasArg(name)) {
    value = wifiManager.server->arg(name);
  }
  return value;
}

void saveParamCallback()
{
    Serial.println(SAVE_PARAM);

    int val;
    String str;
    str = String(sensorname_field.getValue());
    if(str.length() >= 1 && str.length() <= 32) //sanity check
    {
        str.toCharArray(sensorname, 32);
        Serial.print(dev_name);
        Serial.print(": ");
        Serial.println(sensorname);
    }

    str = String(sensorpass_field.getValue());
    if(str.length() >= 1 && str.length() <= 32) //sanity check
    {
        str.toCharArray(sensorpass,32);
        Serial.print(dev_pass);
        Serial.print(": ");
        Serial.println(sensorpass);
    }

    val = String(getParam("typefieldid")).toInt();
    if(val >= 1 && val <= 6) //sanity check
    {
        sensortype = val;
        Serial.print(dev_type);
        Serial.print(": ");
        Serial.print(sensortype);
        Serial.print(" (");
        switch(sensortype)
        {
            case 1:
                Serial.print(COMMON);
            break;
            case 2:
                Serial.print(LATHE);
            break;
            case 3:
                Serial.print(MILL);
            break;
            case 4:
                Serial.print(WOOD);
            break;
            case 5:
                Serial.print(WOOD2);
            break;
            case 6:
                Serial.print(CNC);
            break;
            // update sanity check value above if new tool types are added
        }
        Serial.println(")");
    }
    str = String(mqtt_broker_field.getValue());
    if(str.length() >= 1 && str.length() <= 50) //sanity check
    {
        str.toCharArray(mqtt_broker, 51);
        Serial.print(mqtt_brk);
        Serial.print(": ");
        Serial.println(mqtt_broker);
    }

    str = String(url_field.getValue());
    if(str.length() >= 1 && str.length() <= 50) //sanity check
    {
        str.toCharArray(url, 51);
        Serial.print(upg_url);
        Serial.print(": ");
        Serial.println(url);
    }
    save_config_file();
    Serial.println(SAVE_COMPLETED);
}

const char* custom_radio_str PROGMEM = "<p>Lockout Type</p>Common<input type='radio' name='typefieldid' value='1' checked> <br>Lathe<input type='radio' name='typefieldid' value='2'><br>Mill<input type='radio' name='typefieldid' value='3'><br>Woodworking-1<input type='radio' name='typefieldid' value='4'><br>Woodworking-2<input type='radio' name='typefieldid' value='5'><br>CNC<input type='radio' name='typefieldid' value='6'><br>";

void setupPortal()
{
    //char buf[50];
    
    wifiManager.addParameter(&sensorname_field);
    wifiManager.addParameter(&sensorpass_field);
    new (&sensortype_field) WiFiManagerParameter(custom_radio_str); // custom html input
    wifiManager.addParameter(&sensortype_field);
    wifiManager.addParameter(&mqtt_broker_field);
    wifiManager.addParameter(&url_field);
    wifiManager.setSaveParamsCallback(saveParamCallback);
    wifiManager.setClass("invert");
    wifiManager.setAPClientCheck(true);
    wifiManager.setConfigPortalTimeout(300);
    wifiManager.setBreakAfterConfig(true);
    //wifiManager.setTimeout(120);
    if (wifiManager.startConfigPortal(sensorname))
    //if (!wifiManager.startConfigPortal(sensorname, sensorpass)) //for production use
    {
        Serial.println(WIFI_CONN);
    }
    else
    {
    Serial.println(WIFI_FAIL);
    wifiManager.resetSettings();
    delay(3000);
    //reset and try again
    ESP.restart();
    }
}

void setup_wifi() 
{
  WiFi.mode(WIFI_STA);
  String conf_ssid = "";
  if(ESP_TYPE == 32)
  {
    conf_ssid = get_ssid();
  }
  else
  {
    conf_ssid = WiFi.SSID();
  }
  Serial.print("SSID: ");
  Serial.println(conf_ssid);
  if(conf_ssid == NULL)  //No WiFi configured
  {
    WiFi.mode(WIFI_AP_STA);
    blink_red = true;
    red_led_state = LED_OFF;
    change_led_state(RED_LED, red_led_state);
    Serial.println();
    Serial.println(WIFI_NOCONF);
    setupPortal();
  }
  
  Serial.print("Connecting to ");
  Serial.println(conf_ssid);

  WiFi.begin();
  int wcounter = 0;
  while (WiFi.status() != WL_CONNECTED && wcounter <= 30) {
    delay(500);
    Serial.print(".");
    wcounter++;
    check_button_state();
  }

  Serial.println();
  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("");
    Serial.println(WIFI_CONN); 
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    reconnect();
    
  }
  else
  {
    Serial.println(WIFI_NOAUTOCONN);
    blink_red = true;
    red_led_state = LED_OFF;
    change_led_state(RED_LED, red_led_state);
  }
  initial_wifi_setup = true;
}


void WiFi_loop()
{
  if (WiFi.status() != WL_CONNECTED) 
  {
    if(!initial_wifi_setup)
      setup_wifi();
    if(!fastblink_red)
        blink_red = true;
  }  
  else
  {
    if (red_led_state == LED_OFF && !blink_red && !fastblink_red)
    {
        red_led_state = LED_ON;
        change_led_state(RED_LED, red_led_state);
    }
    check_mqtt();
  }
    
}

void check_reset()
{
  if(millis() > 86400000 && !relay_state ) //restart daily if nobody is logged on
  {
    ESP.restart();
  }
}

void setup() 
{
    Serial.begin(115200);
    Serial.println();

    pinMode(RST_BUT, INPUT_PULLUP);
    digitalWrite(RST_BUT, HIGH);
    pinMode(OFF_BUT, INPUT_PULLUP);
    digitalWrite(OFF_BUT, HIGH);
    pinMode(RED_LED, OUTPUT);
    pinMode(GRN_LED, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
    delay(10);

    red_led_state = LED_OFF;
    green_led_state = LED_OFF;
    blink_red = true;
    blink_green = false;

    change_led_state(RED_LED, red_led_state);
    change_led_state(GRN_LED, green_led_state);
    if(read_config_file())
    {
        Serial.println(CONF_LOADED);
    }
    else
    {
        Serial.println(CONF_NOCONF);
        wifiManager.resetSettings();
    }

    load_cache();
    //TODO: add daily cache download

    if (digitalRead(OFF_BUT) == LOW)  // Button pressed at startup
    {
    Serial.println(BTN_PRESSED);
    start_buttonstate = true;
        green_led_state = LED_ON;
        change_led_state(GRN_LED, green_led_state);
    }

    setup_mqtt();
    start_softser();  //RFID reader initialization

}


void loop() {
  check_button_state();
  WiFi_loop();

  if(check_rfid())
  {
    send_rfid_id();
  }
  blink_check();
  check_reset();
}