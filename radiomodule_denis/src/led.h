#ifndef LED_H
#define LED_H

#include <stdint.h>

void LED_Init(void);
void LED_Blink(uint8_t times, uint16_t on_ms);

#endif