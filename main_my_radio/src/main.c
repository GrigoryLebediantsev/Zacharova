#include "led.h"
#include "nrf24.h"
#include "systick.h"
#include "uart.h"

#include <libopencm3/stm32/rcc.h>

// Принимает кадры по UART и отправляет показания радиомодулем
int main(void)
{
    rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
    systick_init();
    led_init();
    nrf24_init();
    uart_init();

    while (true) {
        if (uart_take_error()) {
            led_error();
        }

        SensorPayload payload;
        if (!uart_read(&payload)) {
            continue;
        }
        if (nrf24_send(payload.bytes, sizeof(payload.bytes))) {
            led_radio_acknowledged();
        } else {
            led_error();
        }
    }
}
