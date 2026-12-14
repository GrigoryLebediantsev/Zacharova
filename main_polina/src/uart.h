#pragma once

#include <stddef.h>
#include <stdint.h>

// Настраивает выводы и запускает USART1 на 9600 бод, 8N1.
void uart_init(void);

// Передаёт заданное число байтов через USART1.
void uart_send(const uint8_t *data, size_t length);
