#pragma once

#include <stdint.h>

// В UART-кадре за показаниями идут два байта CRC и один дополнительный байт COBS.
enum {
    SENSOR_PAYLOAD_SIZE = 12,
    SENSOR_CRC_SIZE = 2,
    SENSOR_FRAME_COBS_SIZE = SENSOR_PAYLOAD_SIZE + SENSOR_CRC_SIZE + 1
};

using SensorPayload = uint8_t[SENSOR_PAYLOAD_SIZE];
using SensorFrame = uint8_t[SENSOR_FRAME_COBS_SIZE];

// Проверяет COBS-кадр без разделителя и записывает показания, если CRC совпадает.
bool sensor_frame_decode(const SensorFrame &frame, SensorPayload &payload);
