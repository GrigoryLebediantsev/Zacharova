#include "led.h"
#include "lsm303.h"
#include "sensor_frame.h"
#include "systick.h"
#include "uart.h"

// Считывает показания датчика и отправляет их по UART
int main(void)
{
    led_init();
    systick_init();
    uart_init();
    lsm303_i2c_init();

    delay_ms(10);   // датчик готов к обмену не сразу после питания
    led_sensor_init_begin();
    lsm303_init();
    led_sensor_init_end();

    while (1) {
        Lsm303Readings readings = lsm303_read();
        SensorFrame frame;
        sensor_frame_encode(&readings, &frame);
        uart_send(frame.bytes, sizeof(frame.bytes));
        led_frame_sent();
        delay_ms(300);
    }
}
