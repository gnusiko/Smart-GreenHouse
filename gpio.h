#ifndef GPIO_H
#define GPIO_H
#include <avr/io.h>

#define OW_DDR      DDRB
#define OW_PORT     PORTB 
#define OW_PIN      PINB
#define OW_BIT      PB0

#define LCD_DDR     DDRD
#define LCD_PORT    PORTD
#define RS          PD2
#define E           PD3

#endif