#ifndef CONTROL_H
#define CONTROL_H

#include <stdint.h>

// Биты регистра состояний и датчиков (16 бит = 1 регистр Modbus)
#define FLAG_WATER_LOW      (1 << 0)  // 1 = сработал нижний поплавок (вода есть)
#define FLAG_WATER_HIGH     (1 << 1)  // 1 = сработал верхний поплавок (бак полон)
#define FLAG_FILLING_ACTIVE (1 << 2)  // 1 = идет набор воды в бак (клапан открыт)
#define FLAG_IRRIGATION_ON  (1 << 3)  // 1 = идет полив грядок (кран открыт)
#define FLAG_WINDOW_OPEN    (1 << 4)  // 1 = окна открыты
#define FLAG_MANUAL_MODE    (1 << 5)  // 1 = включен ручной режим
#define FLAG_POWER_220V_OK  (1 << 6)  // 1 = есть сеть 220В (0 = работа от АКБ)
#define FLAG_ERR_FILL_TOUT  (1 << 7)  // 1 = авария: таймаут набора бака
#define FLAG_ERR_FLOW_TOUT  (1 << 8)  // 1 = авария: нет импульсов со счетчика при поливе
#define FLAG_ERR_LOW_BATT   (1 << 9)  // 1 = авария: низкий заряд АКБ

typedef enum{
    SENSOR_HUMIDITY = 0,        // Влажность
    SENSOR_WATER_METER,         // Счетчик воды
    SENSOR_WATER_HIGH,         // Верхний уровень в баке
    SENSOR_WATER_LOW          // Нижний уровень в баке
}GreenhouseSensor_t;

typedef enum{
    STATE_IDLE = 0,     // Бездействие
    STATE_AUTO,         // Нормальная работа
    STATE_MANUAL,       // Ручное управление
    STATE_ALARM         // Отказ датчика
}GreenhouseState_t;

typedef enum{
    ERR_NONE = 0,
    ERR_SENSOR_AIR,
    ERR_SENSOR_GROUND,
    ERR_SENSOR_CRC,
    ERR_WATER_METER,
    ERR_FILLING_TANK
}GreenhouseError_t;

typedef struct{
    uint16_t    status_flags;
    int16_t     temp_open_wind;
    int16_t     temp_close_wind;
    uint8_t     water_liter_target;
    uint8_t     water_pause;  
    uint8_t     rom[8];
    uint8_t     crc;
}GreenhouseSettings_t;


typedef struct{
    GreenhouseSettings_t settings;
    GreenhouseState_t    state;
    GreenhouseError_t    error;
    uint16_t    status_flags;
    uint16_t    humidity_air;
    int16_t     dt_air1;
    int16_t     dt_air2;
    int16_t     dt_soil;
    uint16_t    water_liters;
    uint16_t    batt_voltage;
    uint16_t    vcc_mv;
}GreenhouseData_t;


void data_init(void);
void check_batt_voltage(void);
void check_vcc_mv(void);

GreenhouseData_t control_data(void);


#endif