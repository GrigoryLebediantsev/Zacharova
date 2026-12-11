#include "led.h"
#include "systick.h"
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>

#define LED_PORT GPIOD
#define LED_PIN  GPIO12

void LED_Init(void) {
    rcc_periph_clock_enable(RCC_GPIOD);
    gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN);
    gpio_set_output_options(LED_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, LED_PIN);
    gpio_clear(LED_PORT, LED_PIN);
}

void LED_Blink(uint8_t times, uint16_t on_ms) {
    for (uint8_t i = 0; i < times; i++) {
        gpio_set(LED_PORT, LED_PIN);
        delay_ms(on_ms);
        gpio_clear(LED_PORT, LED_PIN);
        delay_ms(on_ms);
    }
}