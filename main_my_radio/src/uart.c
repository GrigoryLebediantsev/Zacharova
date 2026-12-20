#include "uart.h"
#include "led.h"

#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/usart.h>

// Прерывание записывает показания только в свободное место.
static volatile SensorPayload pending_payload;
static volatile bool payload_ready = false;
static SensorFrame frame;
static uint8_t frame_length = 0;

// Настраивает USART1: PA10 -> RX, PA9 -> TX, 9600 бод, 8N1
void uart_init(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_USART1);

    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO9 | GPIO10);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO9 | GPIO10);
    usart_set_baudrate(USART1, 9600);
    usart_set_databits(USART1, 8);
    usart_set_stopbits(USART1, USART_STOPBITS_1);
    usart_set_parity(USART1, USART_PARITY_NONE);
    usart_set_flow_control(USART1, USART_FLOWCONTROL_NONE);
    usart_set_mode(USART1, USART_MODE_TX_RX);
    usart_enable_rx_interrupt(USART1);
    nvic_enable_irq(NVIC_USART1_IRQ);
    usart_enable(USART1);
}

bool uart_read(SensorPayload *payload)
{
    if (!payload_ready) {
        return false;
    }
    *payload = pending_payload;
    payload_ready = false;
    return true;
}

// Сохраняет показания из корректного кадра, если место свободно.
static void save_frame(void)
{
    SensorPayload payload;
    if (payload_ready || !sensor_frame_decode(&frame, &payload)) {
        return;
    }
    pending_payload = payload;
    payload_ready = true;
    led_uart_received();
}

// Ищет стартовые байты и затем собирает кадр фиксированной длины
void usart1_isr(void)
{
    const uint32_t errors = USART_SR_ORE | USART_SR_FE | USART_SR_NE | USART_SR_PE;
    uint32_t status = USART_SR(USART1);
    if ((status & (USART_SR_RXNE | errors)) == 0) {
        return;
    }
    uint8_t byte = (uint8_t)usart_recv(USART1);   // чтение SR и DR снимает ошибки USART
    if (status & errors) {
        frame_length = 0;
        return;
    }
    if (frame_length == 0 && byte != SENSOR_FRAME_START_FIRST) {
        return;
    }
    if (frame_length == 1 && byte != SENSOR_FRAME_START_SECOND) {
        if (byte != SENSOR_FRAME_START_FIRST) {
            frame_length = 0;
        }
        return;
    }

    frame.bytes[frame_length++] = byte;
    if (frame_length == sizeof(frame.bytes)) {
        save_frame();
        frame_length = 0;
    }
}
