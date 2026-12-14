#pragma once

#include "lsm303.h"

// Кадр содержит шесть показаний, CRC, дополнительный байт COBS и разделитель.
enum {
    SENSOR_VALUE_COUNT = 6,
    SENSOR_PAYLOAD_SIZE = SENSOR_VALUE_COUNT * 2,
    SENSOR_FRAME_RAW_SIZE = SENSOR_PAYLOAD_SIZE + 2,
    SENSOR_UART_FRAME_SIZE = SENSOR_FRAME_RAW_SIZE + 2
};

typedef struct {
    uint8_t bytes[SENSOR_UART_FRAME_SIZE];
} SensorFrame;

// Формирует кадр с показаниями в порядке ax, ay, az, mx, my, mz.
void sensor_frame_encode(const Lsm303Readings *readings, SensorFrame *frame);
