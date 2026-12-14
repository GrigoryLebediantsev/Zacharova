#pragma once

#include <stdint.h>

// Запускает счётчик миллисекунд.
void systick_init(void);

// Ждёт заданное число миллисекунд.
void delay_ms(uint32_t ms);
