#ifndef EEPROM_H
#define EEPROM_H

#include "control.h"
#include <stdint.h>
#include <stddef.h>

uint8_t crc_calc(void *data, size_t len);

uint8_t crc_ds_calc(void *data, size_t len);

void eeprom_write(GreenhouseSettings_t *data);

void eeprom_read(GreenhouseSettings_t *data);

#endif