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

    uint8_t rxBuf[33];
    char display_buf[20];

    while (1) {
        if (nrf24_DataReady()) {
            nrf24_Receive(rxBuf, 32);
            rxBuf[32] = '\0';

            UART_SendString("Received:");
            UART_SendString((char *)rxBuf);
            UART_SendString("\r\n");

            sprintf(display_buf, "%s", rxBuf);
            LCD_PrintLine(0, display_buf);   
        }
    }
}