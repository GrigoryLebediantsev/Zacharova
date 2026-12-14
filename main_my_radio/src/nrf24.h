#pragma once

#include <stdbool.h>
#include <stdint.h>

// Настраивает SPI2 и nRF24 для передачи с подтверждением. Требует запущенного SysTick.
void nrf24_init(void);

// Передаёт от 1 до 32 байт и возвращает true при подтверждении приёмником.
bool nrf24_send(const uint8_t *payload, uint8_t length);
