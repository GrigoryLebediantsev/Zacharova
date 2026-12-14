#pragma once

#include <stdbool.h>
#include <stdint.h>

// За двумя стартовыми байтами идут показания и CRC.
enum {
    SENSOR_FRAME_START_FIRST = 0xAA,
    SENSOR_FRAME_START_SECOND = 0x55,
    SENSOR_FRAME_HEADER_SIZE = 2,
    SENSOR_PAYLOAD_SIZE = 12,
    SENSOR_CRC_SIZE = 2,
    SENSOR_UART_FRAME_SIZE = SENSOR_FRAME_HEADER_SIZE + SENSOR_PAYLOAD_SIZE + SENSOR_CRC_SIZE
};

typedef struct {
    uint8_t bytes[SENSOR_PAYLOAD_SIZE];
} SensorPayload;

typedef struct {
    uint8_t bytes[SENSOR_UART_FRAME_SIZE];
} SensorFrame;

// Проверяет CRC кадра со стартовыми байтами и извлекает показания.
bool sensor_frame_decode(const SensorFrame *frame, SensorPayload *payload);
