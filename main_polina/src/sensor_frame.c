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

// Записывает показания и CRC младшим байтом вперёд, кодирует COBS и добавляет 0x00.
void sensor_frame_encode(const Lsm303Readings *readings, SensorFrame *frame)
{
    const int16_t values[SENSOR_VALUE_COUNT] = {
        readings->acceleration.x, readings->acceleration.y, readings->acceleration.z,
        readings->magnetic_field.x, readings->magnetic_field.y, readings->magnetic_field.z
    };
    uint8_t raw[SENSOR_FRAME_RAW_SIZE];
    for (uint8_t i = 0; i < SENSOR_VALUE_COUNT; i++) {
        uint16_t value = (uint16_t)values[i];
        raw[2 * i] = (uint8_t)value;
        raw[2 * i + 1] = (uint8_t)(value >> 8);
    }
    uint16_t crc = sensor_crc16(raw);
    raw[SENSOR_PAYLOAD_SIZE] = (uint8_t)crc;
    raw[SENSOR_PAYLOAD_SIZE + 1] = (uint8_t)(crc >> 8);

    // Код блока COBS равен числу следующих ненулевых байтов плюс один.
    uint8_t code_index = 0;
    uint8_t output = 1;
    for (uint8_t i = 0; i < SENSOR_FRAME_RAW_SIZE; i++) {
        if (raw[i] == 0) {
            frame->bytes[code_index] = output - code_index;
            code_index = output++;
        } else {
            frame->bytes[output++] = raw[i];
        }
    }
    frame->bytes[code_index] = output - code_index;
    frame->bytes[output] = 0;
}
