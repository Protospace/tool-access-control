#include "util.h"
#include "messages.h"

extern char sensorname[];// sensor name
extern char sensorpass[]; //sensor password
extern int sensortype;
extern char mqtt_broker[];
extern char url[];

void check_button_state()
{

  if (start_buttonstate)  //button pressed at bootup
  {
    if (digitalRead(OFF_BUT) == HIGH)
    {
        // Button released
        Serial.println(BTN_RELEASED);
        start_buttonstate = false;
        green_led_state = LED_OFF;
        change_led_state(GRN_LED, green_led_state);
    }
    else  
    {
        unsigned long run_time = millis();
        if (run_time > BUTTON_RESET_DURATION) //button pressed at bootup for 10s
        {
            Serial.println(WIFI_DELETE);
            start_buttonstate = false;
            WiFiManager wifiManager;
            wifiManager.setBreakAfterConfig(true);
            wifiManager.resetSettings();
            format_fs();
            WiFi.disconnect();
            initial_wifi_setup = false;
            String str;
            str = DEFAULTNAME;
            str.toCharArray(sensorname, 33);
            str = DEFAULTPASS;
            str.toCharArray(sensorpass, 33);
        }
    }

  }

  else if (buttonstate)
    {
        if (digitalRead(OFF_BUT) == HIGH)
        {
            // Button released
            buttonstate = false;
        }
        else
        {
            if (millis() - button_timer > BUTTON_DURATION)
            {
                buttonstate = false;
                Serial.println(RELAY_OFF);
                relay_state = false;
                digitalWrite(RELAY_PIN, LOW);
                green_led_state = LED_OFF;
                change_led_state(GRN_LED, green_led_state);
                send_off_cmd();
            }
        }
        
    }

  else
  {
    if (digitalRead(OFF_BUT) == LOW && relay_state)
    {
        buttonstate = true;
        button_timer = millis();
    }
  }
  

}

void change_led_state(byte led_pin, bool led_state)
{
    if(led_state)
        digitalWrite(led_pin, LED_ON);
    else
        digitalWrite(led_pin, LED_OFF);
}

void blink_check()
{
    unsigned long now = millis();
    if(fastblink_red)
    {
        if(now < red_fastblink_time) //millis rollover check
            red_fastblink_time = now;
        if (now - red_fastblink_time > FASTBLINK_DURATION)
        {
            red_led_state = !red_led_state;
            change_led_state(RED_LED, red_led_state);
            red_fastblink_time = now;
            fastblink_counter -= 1;
            if(fastblink_counter == 0)
                fastblink_red = false;
        }
        
    }
    else if (blink_red)

    {
        if(now < red_led_time) //millis rollover check
            red_led_time = now;
        if(now - red_led_time > BLINK_DURATION) //blink timeout
        {
            red_led_state = !red_led_state;
            change_led_state(RED_LED, red_led_state);
            red_led_time = now;
        }
    }

    if(blink_green)
    {
        if(now < green_led_time) //millis rollover check
            green_led_time = now;
        if(now - green_led_time > BLINK_DURATION) //blink timeout
        {
            green_led_state = !green_led_state;
            change_led_state(GRN_LED, green_led_state);
            green_led_time = now;
        }

    }
}