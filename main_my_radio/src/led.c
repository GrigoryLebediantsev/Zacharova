#include "led.h"

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

// Светодиоды платы на GPIOD
static const uint16_t LED_RADIO_ACK = GPIO12;    // зелёный LD4
static const uint16_t LED_ERROR = GPIO14;        // красный LD5
static const uint16_t LED_UART = GPIO15;         // синий LD6

void led_init(void)
{
    rcc_periph_clock_enable(RCC_GPIOD);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_RADIO_ACK | LED_ERROR | LED_UART);
}

void led_uart_received(void)
{
    gpio_toggle(GPIOD, LED_UART);
}

void led_radio_acknowledged(void)
{
    gpio_toggle(GPIOD, LED_RADIO_ACK);
}

void led_error(void)
{
    gpio_toggle(GPIOD, LED_ERROR);
}
