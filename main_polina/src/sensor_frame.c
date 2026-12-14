#include "sensor_frame.h"

// CRC-16/CCITT-FALSE: полином 0x1021, начальное значение 0xFFFF.
static uint16_t sensor_crc16(const uint8_t *payload)
{
    uint16_t crc = 0xFFFF;
    for (uint8_t i = 0; i < SENSOR_PAYLOAD_SIZE; i++) {
        crc ^= (uint16_t)payload[i] << 8;
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x8000) {
                crc = (uint16_t)((crc << 1) ^ 0x1021);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

// Записывает стартовые байты, затем показания и CRC младшим байтом вперёд.
void sensor_frame_encode(const Lsm303Readings *readings, SensorFrame *frame)
{
    const int16_t values[SENSOR_VALUE_COUNT] = {
        readings->acceleration.x, readings->acceleration.y, readings->acceleration.z,
        readings->magnetic_field.x, readings->magnetic_field.y, readings->magnetic_field.z
    };
    frame->bytes[0] = SENSOR_FRAME_START_FIRST;
    frame->bytes[1] = SENSOR_FRAME_START_SECOND;
    uint8_t *payload = frame->bytes + SENSOR_FRAME_HEADER_SIZE;
    for (uint8_t i = 0; i < SENSOR_VALUE_COUNT; i++) {
        uint16_t value = (uint16_t)values[i];
        payload[2 * i] = (uint8_t)value;
        payload[2 * i + 1] = (uint8_t)(value >> 8);
    }
    uint16_t crc = sensor_crc16(payload);
    payload[SENSOR_PAYLOAD_SIZE] = (uint8_t)crc;
    payload[SENSOR_PAYLOAD_SIZE + 1] = (uint8_t)(crc >> 8);
}
