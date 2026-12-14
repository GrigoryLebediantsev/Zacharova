#include "uart.h"
#include "led.h"

#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/usart.h>

// Одно место остаётся свободным для различения пустой и полной очереди
enum { QUEUE_SIZE = 8 };

// Очередь показаний: прерывание пишет в head, основной цикл читает из tail
static volatile SensorPayload messages[QUEUE_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;
static SensorFrame frame;
static uint8_t frame_length = 0;

// Настраивает USART2: PA3 -> RX, PA2 -> TX, 9600 бод, 8N1
void uart_init(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_USART2);

    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO2 | GPIO3);
    usart_set_baudrate(USART2, 9600);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);
    usart_set_mode(USART2, USART_MODE_TX_RX);
    usart_enable_rx_interrupt(USART2);
    nvic_enable_irq(NVIC_USART2_IRQ);
    usart_enable(USART2);
}

bool uart_read(SensorPayload *payload)
{
    if (head == tail) {
        return false;
    }
    *payload = messages[tail];
    tail = (tail + 1u) % QUEUE_SIZE;
    return true;
}

// Проверяет кадр UART и сохраняет в очереди только показания
static void enqueue_frame(void)
{
    SensorPayload payload;
    uint8_t next = (head + 1u) % QUEUE_SIZE;
    if (next == tail || !sensor_frame_decode(&frame, &payload)) {
        return;
    }
    messages[head] = payload;
    head = next;
    led_uart_received();
}

// Ищет стартовые байты и затем собирает кадр фиксированной длины
void usart2_isr(void)
{
    const uint32_t errors = USART_SR_ORE | USART_SR_FE | USART_SR_NE | USART_SR_PE;
    uint32_t status = USART_SR(USART2);
    if ((status & (USART_SR_RXNE | errors)) == 0) {
        return;
    }
    uint8_t byte = (uint8_t)usart_recv(USART2);   // чтение SR и DR снимает ошибки USART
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
        enqueue_frame();
        frame_length = 0;
    }
}
