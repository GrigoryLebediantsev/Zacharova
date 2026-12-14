#pragma once

#include <stdint.h>

// Запускает счётчик миллисекунд после настройки системной частоты.
void systick_init(void);

// Возвращает число миллисекунд с запуска таймера.
uint32_t millis(void);

// Ждёт заданное число миллисекунд.
void delay_ms(uint32_t duration);
