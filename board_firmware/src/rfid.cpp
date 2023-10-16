#include "rfid.h"
#include "messages.h"

char rfid_tag_str[RFID_BUF_SIZE+1];
unsigned long rfid_start = 0;

char rfid_buf[RFID_BUF_SIZE];
byte rfid_bytebuf[5] = {0,0,0,0,0};
byte rfid_buf_idx = 0;
char checksum_calc = 0;
char checksum_read;
bool rfid_read_begin = false;
bool rfid_read_complete = false;


SoftwareSerial swSer;


void start_softser()
{
    swSer.begin(BAUD_RATE, SWSERIAL_8N1, RFID_RX_PIN, RFID_TX_PIN, false, 95, 11);
}

void rfid_buf_flush()
{
  while (swSer.available() > 0) 
  {
    swSer.read();
  }
  rfid_buf_idx = 0;
  checksum_calc = 0;
  rfid_read_begin = false;
}


bool check_rfid()
{
    unsigned long now = millis();

    if(now < rfid_start) //millis rollover check
        rfid_start = now;

    if(rfid_read_begin)
    {
        if(now - rfid_start > RFID_TIMEOUT) //RFID read timeout
        {   
            Serial.println(RFID_READ_TIMEOUT);
            rfid_buf_flush();
            return false;
        }

        if (rfid_buf_idx >= RFID_BUF_SIZE) //RFID buffer size exceeded
        {   
            Serial.println(RFID_BUFFER_EXC);
            rfid_buf_flush();
            return false;
        }
    }
    if(relay_state && swSer.available() > 0)
    {
        //relay already on
        //ignore rfid tag
        rfid_buf_flush();
        return false;
    }

    while (swSer.available() > 0) 
    {
        rfid_buf[rfid_buf_idx] = swSer.read();
        switch (rfid_buf_idx) 
        {
            case 0: //start value
            {
                Serial.println(RFID_TAGFOUND);
                if(rfid_buf[rfid_buf_idx] == 2)
                {
                //Serial.println("start value valid");
                for (int i = 0; i < 5; i++)
                {
                    rfid_bytebuf[i] = 0;
                }
                rfid_read_begin = true;
                rfid_start = millis();
                }
                else //discard rest of the buffer
                {
                Serial.println(RFID_BAD_STARTVAL);
                rfid_buf_flush();
                return false;
                }
            }
                break;
            case 1: //size
                if(rfid_buf[rfid_buf_idx] != RFID_BUF_SIZE) //wrong size
                {
                rfid_buf_flush();
                return false;
                }
                checksum_calc ^= rfid_buf[rfid_buf_idx];
                break;
            case 2: // card type
                {
                    //we don't care about card type
                    checksum_calc ^= rfid_buf[rfid_buf_idx];
                }
                break;
            case 8: // checksum
                {
                    checksum_read = rfid_buf[rfid_buf_idx];
                }
                break;
            case RFID_BUF_SIZE-1: // end byte
                if(rfid_buf[rfid_buf_idx] == 3)
                {
                    rfid_buf_idx = 0;
                    rfid_read_begin = false;

                    Serial.print(RFID_CRC_READ);
                    Serial.println(checksum_read,HEX);
                    Serial.print(RFID_CRC_CALC);
                    Serial.println(checksum_calc,HEX);

                    if(checksum_calc == checksum_read)
                    {
                        Serial.println(RFID_CRC_MATCH);
                        for (int i = 0; i < 5; i++)
                        {
                            byte nib1 = (rfid_buf[i+3] >> 4) & 0x0F;
                            Serial.print(nib1,HEX);
                            byte nib2 = (rfid_buf[i+3] >> 0) & 0x0F;
                            Serial.print(nib2,HEX);
                            rfid_tag_str[i*2+0] = nib1  < 0xA ? '0' + nib1  : 'A' + nib1  - 0xA;
                            rfid_tag_str[i*2+1] = nib2  < 0xA ? '0' + nib2  : 'A' + nib2  - 0xA;
                        }
                        rfid_tag_str[RFID_BUF_SIZE] = '\0';
                        Serial.println();
                        rfid_buf_flush();
                        return true;
                    }
                    else
                    {
                        Serial.println(RFID_CRC_MISMATCH);
                        rfid_buf_flush();
                        return false;
                    }
                }
                else
                {
                    Serial.println(RFID_BAD_ENDVAL);
                    rfid_buf_flush();
                    return false;
                }
                break;
            default:
                checksum_calc ^= rfid_buf[rfid_buf_idx];
                rfid_bytebuf[rfid_buf_idx-3] = rfid_buf[rfid_buf_idx];
                break;
        }
        rfid_buf_idx++;
    }
    return false;
}

