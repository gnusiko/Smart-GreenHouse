#ifndef ONEWIRE_H
#define ONEWIRE_H

#include <stdint.h>


uint8_t ow_reset(void);
uint8_t ow_read_bit(void);
void ow_write_bit(uint8_t bit);

uint8_t ow_read_byte(void);
void ow_write_byte(uint8_t byte);



#endif