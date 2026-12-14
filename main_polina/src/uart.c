#include "uart.h"

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/usart.h>

// Настраивает USART1: 9600 бод, 8 бит, без чётности
void uart_init(void)
{
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_USART1);

    // USART1: PC4 -> TX, PC5 -> RX
    gpio_mode_setup(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO4 | GPIO5);
    gpio_set_af(GPIOC, GPIO_AF7, GPIO4 | GPIO5);

    usart_set_baudrate(USART1, 9600);
    usart_set_databits(USART1, 8);
    usart_set_stopbits(USART1, USART_STOPBITS_1);
    usart_set_parity(USART1, USART_PARITY_NONE);
    usart_set_flow_control(USART1, USART_FLOWCONTROL_NONE);
    usart_set_mode(USART1, USART_MODE_TX_RX);
    usart_enable(USART1);
}

void uart_send(const uint8_t *data, size_t length)
{
    for (size_t i = 0; i < length; i++) {
        usart_send_blocking(USART1, data[i]);
    }
}
