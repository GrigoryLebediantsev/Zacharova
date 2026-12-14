#pragma once

#include "lsm303.h"

// За двумя стартовыми байтами идут шесть показаний и CRC.
enum {
    SENSOR_FRAME_START_FIRST = 0xAA,
    SENSOR_FRAME_START_SECOND = 0x55,
    SENSOR_FRAME_HEADER_SIZE = 2,
    SENSOR_VALUE_COUNT = 6,
    SENSOR_PAYLOAD_SIZE = SENSOR_VALUE_COUNT * 2,
    SENSOR_CRC_SIZE = 2,
    SENSOR_UART_FRAME_SIZE = SENSOR_FRAME_HEADER_SIZE + SENSOR_PAYLOAD_SIZE + SENSOR_CRC_SIZE
};

typedef struct {
    uint8_t bytes[SENSOR_UART_FRAME_SIZE];
} SensorFrame;

// Формирует кадр с показаниями в порядке ax, ay, az, mx, my, mz.
void sensor_frame_encode(const Lsm303Readings *readings, SensorFrame *frame);
