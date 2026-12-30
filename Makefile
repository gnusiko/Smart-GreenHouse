MCU = atmega8
F_CPU = 1000000UL
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra

all:
	avr-gcc $(CFLAGS) -o firmware.elf main.c control.c lcd1602.c onewire.c ds18b20.c eeprom.c
	avr-objcopy -O ihex -R .eeprom firmware.elf firmware.hex
