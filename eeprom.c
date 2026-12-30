#include "eeprom.h"
#include <stdint.h>
#include <avr/eeprom.h>
#include <string.h>



uint8_t crc_calc(void *data, size_t len){
    uint8_t crc = 0;
    uint8_t *byte = (uint8_t *)data;
    
    for(uint8_t i = 0; i < len; i++){
        crc = crc ^ byte[i];
        for(uint8_t j = 0; j < 8; j++){
            if((crc & 0x80) != 0){
                crc = (crc << 1);
                crc = (crc ^ 0x31);
            }
            else{
                crc = (crc << 1);
            }
        }
    }
    if(crc == 0)    crc = 0xAB;
    return crc;
}

uint8_t crc_ds_calc(void *data, size_t len){
    uint8_t *byte_p = (uint8_t *)data;
    uint8_t crc = 0, byte;
    for(uint8_t i = 0; i < len; i++){
        byte = byte_p[i];
        for(uint8_t j = 0; j < 8; j++){
            if((crc & 0x01) != (byte & 0x01)){
                crc = (crc >> 1);
                crc ^= 0x8C;
            }
            else{
                crc = (crc >> 1);
            }
            byte >>= 1;
        }
    }
    return crc;
}

static GreenhouseSettings_t EEMEM ee_settings;

void eeprom_write(GreenhouseSettings_t *data){
    uint8_t *s = (uint8_t *)data;
    uint8_t crc = crc_calc(s,  offsetof(GreenhouseSettings_t, crc));
    data->crc = crc;
//    memcpy(&data->crc, &crc, sizeof(crc));
    eeprom_busy_wait();
    eeprom_update_block(data, &ee_settings, sizeof(GreenhouseSettings_t));

}

void eeprom_read(GreenhouseSettings_t *data){
    uint8_t *s = (uint8_t *)data;
    uint8_t crc = crc_calc(s, offsetof(GreenhouseSettings_t, crc));
    if(crc != data->crc){
        data->status_flags = 1;
        eeprom_write(data);
    }
}