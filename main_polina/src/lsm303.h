#pragma once

#include <stdint.h>

// Показания по трём осям
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} Lsm303Axes;

typedef struct {
    Lsm303Axes acceleration;     // в mg
    Lsm303Axes magnetic_field;   // в мГауссах
} Lsm303Readings;

// Запускает I2C1, определяет вариант LSM303 и настраивает датчик.
void lsm303_init(void);

// Считывает ускорение и магнитное поле в единицах измерения.
Lsm303Readings lsm303_read(void);
