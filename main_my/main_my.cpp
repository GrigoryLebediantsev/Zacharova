#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/cm3/nvic.h>

static const uint16_t LINE_MAX = 64;   // с запасом покрывает строку датчика: до ~45 символов

static const uint16_t LED_GREEN = GPIO12;   // зелёный LD4 на PD12

static volatile char line[LINE_MAX + 1];   // копится строка с датчика; +1 — под завершающий нуль
static volatile uint16_t line_pos = 0;     // принятых символов текущей строки
static volatile bool line_ready = false;   // строка принята целиком: ставит прерывание, снимает main

// Настраивает тактирование: PLL 168 МГц и тактирование портов с периферией
static void clock_setup(void)
{
    rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);   // HSE 8 МГц -> SYSCLK 168 МГц

    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOD);
    rcc_periph_clock_enable(RCC_USART2);
}

// Настраивает зелёный светодиод как выход
static void led_setup(void)
{
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_GREEN);
}

// Настраивает USART2: 115200 бод, 8 бит, без чётности
static void usart_setup(void)
{
    // USART2: PA2 -> TX, PA3 -> RX
    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO2 | GPIO3);

    usart_set_baudrate(USART2, 115200);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_mode(USART2, USART_MODE_TX_RX);
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);

    // Приём по прерыванию: байты с платы с датчиком собираются в usart2_isr
    usart_enable_rx_interrupt(USART2);
    nvic_enable_irq(NVIC_USART2_IRQ);
    nvic_set_priority(NVIC_USART2_IRQ, 1);   // приоритет 1 из 16 уровней

    usart_enable(USART2);
}

// Приём USART2: собирает байты с платы с датчиком в строку
void usart2_isr(void)
{
    if (usart_get_flag(USART2, USART_SR_RXNE)) {
        uint8_t byte = (uint8_t)usart_recv(USART2);

        if (byte == '\n') {
            line[line_pos] = '\0';   // завершающий нуль: строка готова к разбору
            line_ready = true;
            line_pos = 0;   // следующая строка пишется с начала
            return;
        }
        if (byte == '\r') {
            return;   // конец строки приходит парой \r\n: \r пропускаем
        }
        if (line_pos < LINE_MAX) {   // буфер полон: лишние символы ждут \n
            line[line_pos++] = byte;
        }
    }
}

// Мигает светодиодом за каждую принятую строку с датчиком
int main(void)
{
    clock_setup();
    led_setup();
    usart_setup();

    while (true) {
        if (line_ready) {
            gpio_toggle(GPIOD, LED_GREEN);
            line_ready = false;
        }
    }
}
