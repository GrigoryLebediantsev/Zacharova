#include "led.h"

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

// Светодиоды платы, оба на GPIOE
static const uint16_t LED_MEASURE = GPIO9;    // LD3
static const uint16_t LED_ERROR = GPIO13;     // LD10

void led_init(void)
{
    rcc_periph_clock_enable(RCC_GPIOE);
    gpio_mode_setup(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_MEASURE | LED_ERROR);
}

void led_sensor_init_begin(void)
{
    gpio_set(GPIOE, LED_ERROR);
}

void led_sensor_init_end(void)
{
    gpio_clear(GPIOE, LED_ERROR);
}

void led_frame_sent(void)
{
    gpio_toggle(GPIOE, LED_MEASURE);
}
