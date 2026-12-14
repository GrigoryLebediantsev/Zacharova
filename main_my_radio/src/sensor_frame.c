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

bool sensor_frame_decode(const SensorFrame *frame, SensorPayload *payload)
{
    const uint8_t *data = frame->bytes + SENSOR_FRAME_HEADER_SIZE;
    uint8_t crc_low = data[SENSOR_PAYLOAD_SIZE];
    uint8_t crc_high = data[SENSOR_PAYLOAD_SIZE + 1];
    uint16_t received_crc = crc_low | ((uint16_t)crc_high << 8);
    if (sensor_crc16(data) != received_crc) {
        return false;
    }

    for (uint8_t i = 0; i < sizeof(payload->bytes); i++) {
        payload->bytes[i] = data[i];
    }
    return true;
}
