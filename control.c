#include "control.h"
#include <avr/eeprom.h>
#include <stdint.h>
#include <string.h>

#define TEMP_OPEN_WIND      250
#define TEMP_CLOSE_WIND     220
#define WATER_LITER_TARGET  20
#define WATER_PAUSE         120



GreenhouseData_t Data;


void data_init(void){
    Data.status_flags = 1;
}

GreenhouseData_t control_data(void){
    return Data;
}

void check_batt_voltage(void) {
    // TODO: измерение напряжения АКБ
}

void check_vcc_mv(void) {
    // TODO: измерение питания МК
}
