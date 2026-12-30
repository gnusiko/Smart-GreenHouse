#include "control.h"
#include "lcd1602.h"
#include "ds18b20.h"
#include "eeprom.h"

GreenhouseData_t Data;


int main(void){
    data_init();
    lcd_init();
    Data = control_data();

    eeprom_read(&Data.settings);
    lcd_set_cursor(0, 0);
    lcd_print("Hello world");
    lcd_set_cursor(1, 0);
    ds18b20_conversion();

    int16_t temp = ds_read_temp();
    lcd_print_temp(temp);


}