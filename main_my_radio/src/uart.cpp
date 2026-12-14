#include "uart.h"
#include "led.h"

#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/usart.h>

static const uint8_t QUEUE_SIZE = 8;   // одно место остаётся свободным для различения пустой и полной очереди

// Очередь показаний: прерывание пишет в head, основной цикл читает из tail
static volatile SensorPayload messages[QUEUE_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;
static SensorFrame frame;
static uint8_t frame_length = 0;
static bool discard_frame = false;          // пропустить байты до следующего 0x00
static volatile bool input_error = false;   // ошибка приёма для основного цикла

// Настраивает USART2: PA3 -> RX, PA2 -> TX, 115200 бод, 8N1
void uart_init(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_USART2);

    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO2 | GPIO3);
    usart_set_baudrate(USART2, 115200);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);
    usart_set_mode(USART2, USART_MODE_TX_RX);
    usart_enable_rx_interrupt(USART2);
    nvic_enable_irq(NVIC_USART2_IRQ);
    usart_enable(USART2);
}

bool uart_read(SensorPayload &payload)
{
    if (head == tail) {
        return false;
    }
    for (uint8_t i = 0; i < sizeof(payload); i++) {
        payload[i] = messages[tail][i];
    }
    tail = (tail + 1u) % QUEUE_SIZE;
    return true;
}

bool uart_take_error(void)
{
    if (!input_error) {
        return false;
    }
    input_error = false;
    return true;
}

// Проверяет кадр UART и сохраняет в очереди только показания
static void enqueue_frame(void)
{
    SensorPayload payload;
    uint8_t next = (head + 1u) % QUEUE_SIZE;
    if (frame_length != sizeof(frame) || next == tail || !sensor_frame_decode(frame, payload)) {
        input_error = true;
        return;
    }
    for (uint8_t i = 0; i < sizeof(payload); i++) {
        messages[head][i] = payload[i];
    }
    head = next;
    led_uart_received();
}

// Собирает байты до 0x00 и восстанавливает границу кадра по следующему разделителю
extern "C" void usart2_isr(void)
{
    const uint32_t errors = USART_SR_ORE | USART_SR_FE | USART_SR_NE | USART_SR_PE;
    uint32_t status = USART_SR(USART2);
    if ((status & (USART_SR_RXNE | errors)) == 0) {
        return;
    }
    uint8_t byte = (uint8_t)usart_recv(USART2);   // чтение SR и DR снимает ошибки USART
    if (status & errors) {
        discard_frame = true;
        input_error = true;
        return;
    }
    if (byte == 0) {
        if (!discard_frame && frame_length != 0) {
            enqueue_frame();
        }
        frame_length = 0;
        discard_frame = false;
        return;
    }
    if (discard_frame) {
        return;
    }
    if (frame_length == sizeof(frame)) {
        discard_frame = true;
        input_error = true;
        return;
    }
    frame[frame_length++] = byte;
}
