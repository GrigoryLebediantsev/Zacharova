#include <libopencm3/cm3/nvic.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/spi.h>
#include <libopencm3/stm32/usart.h>
#include <stdint.h>

enum {
    SENSOR_PAYLOAD_SIZE = 12,
    SENSOR_FRAME_RAW_SIZE = SENSOR_PAYLOAD_SIZE + 2,   // показания и CRC
    SENSOR_FRAME_COBS_SIZE = SENSOR_FRAME_RAW_SIZE + 1
};

static const uint8_t QUEUE_SIZE = 8;   // одно место остаётся свободным для различения пустой и полной очереди
static const uint32_t RADIO_TIMEOUT_MS = 100;
static const uint32_t CLOCK_MHZ = 168;

// Команды nRF24
static const uint8_t W_REGISTER = 0x20;     // запись в регистр по адресу
static const uint8_t W_TX_PAYLOAD = 0xA0;   // запись данных в очередь передачи
static const uint8_t FLUSH_TX = 0xE1;       // очистка очереди передачи
static const uint8_t NOP = 0xFF;            // получение состояния без выполнения действия

// Регистры nRF24
static const uint8_t CONFIG = 0x00;       // питание, режим работы, CRC и прерывания
static const uint8_t EN_AA = 0x01;        // автоматическое подтверждение по каналам приёма
static const uint8_t EN_RXADDR = 0x02;    // включение каналов приёма
static const uint8_t SETUP_AW = 0x03;     // длина адресов приёма и передачи
static const uint8_t SETUP_RETR = 0x04;   // задержка и число повторных передач
static const uint8_t RF_CH = 0x05;        // частотный канал
static const uint8_t RF_SETUP = 0x06;     // скорость передачи и мощность радиосигнала
static const uint8_t STATUS = 0x07;       // состояние передачи, приёма и прерываний
static const uint8_t RX_ADDR_P0 = 0x0A;   // адрес приёма канала 0
static const uint8_t TX_ADDR = 0x10;      // адрес передачи

// Биты регистра STATUS
static const uint8_t TX_DS = 0x20;    // пакет подтверждён приёмником
static const uint8_t MAX_RT = 0x10;   // повторы исчерпаны

// Адрес и выводы радиомодуля
static const uint8_t RADIO_ADDRESS[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7};
static const uint16_t RADIO_CSN = GPIO0;   // PC0 -> CSN
static const uint16_t RADIO_CE = GPIO1;    // PC1 -> CE
static const uint16_t LED_SUCCESS = GPIO12;   // PD12 -> зелёный LD4
static const uint16_t LED_ERROR = GPIO14;     // PD14 -> красный LD5
static const uint16_t LED_BLUE = GPIO15;      // PD15 -> синий LD6

// Очередь показаний: прерывание пишет в head, основной цикл читает из tail
static volatile uint8_t messages[QUEUE_SIZE][SENSOR_PAYLOAD_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;
static uint8_t frame[SENSOR_FRAME_COBS_SIZE];
static uint8_t frame_length = 0;
static bool discard_frame = false;          // пропустить байты до следующего 0x00
static volatile bool input_error = false;   // ошибка приёма для основного цикла
static volatile uint32_t ticks_ms = 0;      // счётчик миллисекунд

// Считает миллисекунды для задержек и ограничения времени передачи
extern "C" void sys_tick_handler(void)
{
    ticks_ms++;
}

// Настраивает часы, таймер и тактирование периферии
static void clock_setup(void)
{
    rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_GPIOD);
    rcc_periph_clock_enable(RCC_USART2);
    rcc_periph_clock_enable(RCC_SPI2);
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(CLOCK_MHZ * 1000u - 1u);   // счётчик начинает с нуля
    systick_interrupt_enable();
    systick_counter_enable();
}

// Ждёт заданное число миллисекунд
static void delay_ms(uint32_t duration)
{
    uint32_t start = ticks_ms;
    while (ticks_ms - start < duration) { }   // разность остаётся верной при переполнении
}

// Настраивает USART2: PA3 -> RX, PA2 -> TX, 115200 бод, 8N1
static void uart_setup(void)
{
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

// CRC-16/CCITT-FALSE: полином 0x1021, начальное значение 0xFFFF.
static uint16_t sensor_crc16(const uint8_t *payload)
{
    uint16_t crc = 0xFFFF;
    for (uint8_t i = 0; i < SENSOR_PAYLOAD_SIZE; i++) {
        crc ^= (uint16_t)payload[i] << 8;
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x8000) {
                crc = (uint16_t)((crc << 1) ^ 0x1021);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

// Декодирует 15 байт без разделителя и проверяет CRC первых 12 байт.
static bool sensor_frame_decode(const uint8_t *frame, uint8_t *raw)
{
    uint8_t input = 0;
    uint8_t output = 0;
    while (input < SENSOR_FRAME_COBS_SIZE) {
        uint8_t code = frame[input++];
        if (code == 0 || input + code - 1 > SENSOR_FRAME_COBS_SIZE) {
            return false;
        }
        for (uint8_t i = 1; i < code; i++) {
            uint8_t byte = frame[input++];
            if (byte == 0) {
                return false;
            }
            raw[output++] = byte;
        }
        if (input < SENSOR_FRAME_COBS_SIZE) {
            raw[output++] = 0;
        }
    }

    uint16_t received_crc = raw[SENSOR_PAYLOAD_SIZE] | ((uint16_t)raw[SENSOR_PAYLOAD_SIZE + 1] << 8);
    return sensor_crc16(raw) == received_crc;
}

// Проверяет кадр UART и сохраняет в очереди только показания
static void enqueue_frame(void)
{
    uint8_t raw[SENSOR_FRAME_RAW_SIZE];
    uint8_t next = (head + 1u) % QUEUE_SIZE;
    if (frame_length != sizeof(frame) || next == tail || !sensor_frame_decode(frame, raw)) {
        input_error = true;
        return;
    }
    for (uint8_t i = 0; i < SENSOR_PAYLOAD_SIZE; i++) {
        messages[head][i] = raw[i];
    }
    head = next;
    gpio_toggle(GPIOD, LED_BLUE);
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

// Настраивает SPI2, управляющие выводы радиомодуля и светодиоды
static void radio_gpio_spi_setup(void)
{
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO13 | GPIO14 | GPIO15);
    gpio_set_af(GPIOB, GPIO_AF5, GPIO13 | GPIO14 | GPIO15);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO13 | GPIO14 | GPIO15);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, RADIO_CSN | RADIO_CE);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, RADIO_CSN | RADIO_CE);
    gpio_set(GPIOC, RADIO_CSN);
    gpio_clear(GPIOC, RADIO_CE);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_SUCCESS | LED_ERROR | LED_BLUE);
    spi_set_master_mode(SPI2);
    spi_set_baudrate_prescaler(SPI2, SPI_CR1_BR_FPCLK_DIV_16);
    spi_set_clock_polarity_0(SPI2);
    spi_set_clock_phase_0(SPI2);
    spi_set_full_duplex_mode(SPI2);
    spi_set_unidirectional_mode(SPI2);
    spi_set_dff_8bit(SPI2);
    spi_enable_software_slave_management(SPI2);
    spi_set_nss_high(SPI2);
    spi_send_msb_first(SPI2);
    spi_enable(SPI2);
}

// Отправляет команду радиомодулю
static void radio_command(uint8_t command)
{
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI2, command);
    gpio_set(GPIOC, RADIO_CSN);
}

// Записывает байт в регистр радиомодуля
static void radio_write_register(uint8_t reg, uint8_t value)
{
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI2, W_REGISTER | reg);
    spi_xfer(SPI2, value);
    gpio_set(GPIOC, RADIO_CSN);
}

// Записывает адрес для отправки и получения подтверждений
static void radio_write_address(uint8_t reg)
{
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI2, W_REGISTER | reg);
    for (uint8_t i = 0; i < sizeof(RADIO_ADDRESS); i++) {
        spi_xfer(SPI2, RADIO_ADDRESS[i]);
    }
    gpio_set(GPIOC, RADIO_CSN);
}

// Читает состояние радиомодуля
static uint8_t radio_status(void)
{
    gpio_clear(GPIOC, RADIO_CSN);
    uint8_t status = spi_xfer(SPI2, NOP);
    gpio_set(GPIOC, RADIO_CSN);
    return status;
}

// Настраивает передачу с подтверждением на канале 76 и скорости 1 Мбит/с
static void radio_setup(void)
{
    delay_ms(5);
    radio_write_register(CONFIG, 0x0E);       // питание, CRC 2 байта, передача
    radio_write_register(EN_AA, 0x01);        // подтверждение на канале 0
    radio_write_register(EN_RXADDR, 0x01);    // канал 0 для подтверждений
    radio_write_register(SETUP_AW, 0x03);    // адрес из пяти байтов
    radio_write_register(SETUP_RETR, 0x1A);  // 10 повторов с задержкой 500 мкс
    radio_write_register(RF_CH, 76);          // 2476 МГц
    radio_write_register(RF_SETUP, 0x06);     // 1 Мбит/с, 0 дБм
    radio_write_address(RX_ADDR_P0);
    radio_write_address(TX_ADDR);
    radio_write_register(STATUS, 0x70);
    radio_command(FLUSH_TX);
    delay_ms(2);   // переход из выключенного состояния в режим ожидания
}

// Передаёт пакет и возвращает true при подтверждении приёмником
static bool radio_send(const uint8_t *payload)
{
    radio_write_register(STATUS, TX_DS | MAX_RT);
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI2, W_TX_PAYLOAD);
    for (uint8_t i = 0; i < SENSOR_PAYLOAD_SIZE; i++) {
        spi_xfer(SPI2, payload[i]);
    }
    gpio_set(GPIOC, RADIO_CSN);
    gpio_set(GPIOC, RADIO_CE);
    delay_ms(1);   // импульс CE длиннее минимальных 10 мкс
    gpio_clear(GPIOC, RADIO_CE);

    uint32_t start = ticks_ms;
    while (ticks_ms - start < RADIO_TIMEOUT_MS) {
        uint8_t status = radio_status();
        if (status & TX_DS) {
            radio_write_register(STATUS, TX_DS);
            return true;
        }
        if (status & MAX_RT) {
            break;
        }
    }
    radio_write_register(STATUS, MAX_RT);
    radio_command(FLUSH_TX);
    return false;
}

// Принимает кадры по UART и отправляет показания радиомодулем
int main(void)
{
    clock_setup();
    radio_gpio_spi_setup();
    radio_setup();
    uart_setup();

    while (true) {
        if (input_error) {
            input_error = false;
            gpio_set(GPIOD, LED_ERROR);
        }
        if (head == tail) {
            continue;
        }
        uint8_t payload[SENSOR_PAYLOAD_SIZE];
        for (uint8_t i = 0; i < sizeof(payload); i++) {
            payload[i] = messages[tail][i];
        }
        tail = (tail + 1u) % QUEUE_SIZE;
        if (radio_send(payload)) {
            gpio_toggle(GPIOD, LED_SUCCESS);
        } else {
            gpio_set(GPIOD, LED_ERROR);
        }
    }
}
