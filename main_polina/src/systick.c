#include "systick.h"

#include <libopencm3/cm3/systick.h>
#include <libopencm3/stm32/rcc.h>

static volatile uint32_t ticks_ms;   // миллисекунды с запуска

// Счёт миллисекунд: прерывание SysTick приходит раз в 1 мс
void sys_tick_handler(void)
{
    ticks_ms++;
}

// Настраивает прерывание SysTick на каждую миллисекунду
void systick_init(void)
{
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(rcc_ahb_frequency / 1000u - 1u);   // минус 1: счёт SysTick идёт с нуля
    systick_clear();
    systick_interrupt_enable();
    systick_counter_enable();
}

// Ждёт заданное число миллисекунд
void delay_ms(uint32_t ms)
{
    uint32_t start = ticks_ms;
    while ((ticks_ms - start) < ms) { }   // беззнаковая разность верна и после переполнения счётчика
}
