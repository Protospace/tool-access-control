//#ifndef FLASH_H
//#define FLASH_H

#include "Arduino.h"

#define CACHE_SIZE 817  // This is the number of cards that can be stored in the cache
#define CACHE_LOCATION 256
#define CACHE_ROTATES 8

struct cache_db {
    uint32_t      timestamp;                  // 000
    uint8_t       card_id[CACHE_SIZE][5];     // 004
    uint8_t       dummy[3];                   // FF9
    uint32_t      crc32;                      // FFC
};

// extern int sensortype;
// extern char url[51];
// extern uint16_t http_port;

uint32_t get_crc32(uint8_t *bytes, uint32_t size);
uint32_t cache_crc32(void);
bool download_cache(String auth);
void save_cache();
void load_cache(void);

//#endif // FLASH_H