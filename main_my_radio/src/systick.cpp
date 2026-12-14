#include "systick.h"

#include <libopencm3/cm3/systick.h>
#include <libopencm3/stm32/rcc.h>

// Счётчик миллисекунд, который обновляет прерывание SysTick
static volatile uint32_t ticks_ms = 0;

// Отсчитывает очередную миллисекунду
extern "C" void sys_tick_handler(void)
{
    ticks_ms++;
}

void systick_init(void)
{
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(rcc_ahb_frequency / 1000u - 1u);
    systick_interrupt_enable();
    systick_counter_enable();
}

uint32_t millis(void)
{
    return ticks_ms;
}

void delay_ms(uint32_t duration)
{
    uint32_t start = millis();
    while (millis() - start < duration) { }   // разность остаётся верной при переполнении
}
