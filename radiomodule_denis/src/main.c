#include <libopencm3/stm32/rcc.h>
#include <stdio.h>
#include "spi.h"
#include "nrf24.h"
#include "lcd.h"
#include "uart.h"
#include "systick.h"

int main(void) {
    rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
    systick_init();
    UART_Init();

    NRF24_GPIO_Init();
    LCD_GPIO_Init();
    SPI2_Init();
    LCD_Init();

    UART_SendString("Init nRF24 RX...\r\n");
    LCD_PrintLine(0, "Init nRF24 RX..");

    uint8_t addr[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7};
    nrf24_Init();
    nrf24_SetAddress(addr);
    nrf24_RxMode();

    delay_ms(500);
    LCD_Clear();

    UART_SendString("Listening\r\n");

    uint8_t rxBuf[NRF24_PAYLOAD_SIZE];
    char text[64];

    while (1) {
        if (nrf24_DataReady()) {
            nrf24_Receive(rxBuf, sizeof(rxBuf));

            int16_t values[6];
            for (uint8_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
                values[i] = (int16_t)(rxBuf[2 * i] | ((uint16_t)rxBuf[2 * i + 1] << 8));
            }

            snprintf(text, sizeof(text), "Received: %d,%d,%d,%d,%d,%d\r\n",
                     values[0], values[1], values[2], values[3], values[4], values[5]);
            UART_SendString(text);

            snprintf(text, sizeof(text), "AX: %d", values[0]);
            LCD_PrintLine(0, text);
            snprintf(text, sizeof(text), "MX: %d", values[3]);
            LCD_PrintLine(1, text);
        }
    }
}
