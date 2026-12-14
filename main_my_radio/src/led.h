#pragma once

// Настраивает светодиоды приёма, подтверждения и ошибки на плате.
void led_init(void);

// Переключает синий светодиод после приёма кадра UART.
void led_uart_received(void);

// Переключает зелёный светодиод после подтверждения по радио.
void led_radio_acknowledged(void);

// Включает красный светодиод ошибки.
void led_error(void);
