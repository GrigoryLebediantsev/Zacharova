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
    uint8_t raw[SENSOR_PAYLOAD_SIZE + SENSOR_CRC_SIZE];
    uint8_t input = 0;
    uint8_t output = 0;
    while (input < SENSOR_FRAME_COBS_SIZE) {
        uint8_t code = frame->bytes[input++];
        if (code == 0 || input + code - 1 > SENSOR_FRAME_COBS_SIZE) {
            return false;
        }
        for (uint8_t i = 1; i < code; i++) {
            uint8_t byte = frame->bytes[input++];
            if (byte == 0) {
                return false;
            }
            raw[output++] = byte;
        }
        if (input < SENSOR_FRAME_COBS_SIZE) {
            raw[output++] = 0;
        }
    }

    uint8_t crc_low = raw[SENSOR_PAYLOAD_SIZE];
    uint8_t crc_high = raw[SENSOR_PAYLOAD_SIZE + 1];
    uint16_t received_crc = crc_low | ((uint16_t)crc_high << 8);
    if (sensor_crc16(raw) != received_crc) {
        return false;
    }

    for (uint8_t i = 0; i < sizeof(payload->bytes); i++) {
        payload->bytes[i] = raw[i];
    }
    return true;
}
