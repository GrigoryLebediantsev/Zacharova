#include "systick.h"
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>

static volatile uint32_t system_millis = 0;

void sys_tick_handler(void) {
    system_millis++;
}

void systick_init(void) {
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB_DIV8);
    systick_set_reload(168000000 / 8 / 1000 - 1);
    systick_interrupt_enable();
    systick_counter_enable();
}

uint32_t millis(void) {
    return system_millis;
}

void delay_ms(uint32_t ms) {
    uint32_t start = system_millis;
    while ((system_millis - start) < ms) {
        __asm__("nop");
    }
}