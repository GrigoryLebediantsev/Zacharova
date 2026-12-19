#include "nrf24.h"
#include "systick.h"

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/spi.h>

// Предельное время ожидания подтверждения приёмника
static const uint32_t RADIO_TIMEOUT_MS = 100;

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
static const uint16_t RADIO_CSN = GPIO2;   // PC2 -> CSN
static const uint16_t RADIO_CE = GPIO7;    // PE7 -> CE

// Настраивает SPI1 и выводы радиомодуля
static void radio_gpio_spi_setup(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_GPIOE);
    rcc_periph_clock_enable(RCC_SPI1);

    // Акселерометр Discovery разделяет с радиомодулем линии SCK и MISO.
    gpio_set(GPIOE, GPIO3);
    gpio_mode_setup(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO3);

    gpio_set(GPIOC, RADIO_CSN);
    gpio_clear(GPIOE, RADIO_CE);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, RADIO_CSN);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, RADIO_CSN);
    gpio_mode_setup(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, RADIO_CE);
    gpio_set_output_options(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, RADIO_CE);

    // PA5 — SCK, PA6 — MISO, PB5 — MOSI.
    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO5 | GPIO6);
    gpio_set_af(GPIOA, GPIO_AF5, GPIO5 | GPIO6);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO5 | GPIO6);
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO5);
    gpio_set_af(GPIOB, GPIO_AF5, GPIO5);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO5);

    spi_set_master_mode(SPI1);
    spi_set_baudrate_prescaler(SPI1, SPI_CR1_BR_FPCLK_DIV_32);  // 84 МГц / 32 = 2,625 МГц
    spi_set_clock_polarity_0(SPI1);
    spi_set_clock_phase_0(SPI1);
    spi_set_full_duplex_mode(SPI1);
    spi_set_unidirectional_mode(SPI1);
    spi_set_dff_8bit(SPI1);
    spi_enable_software_slave_management(SPI1);
    spi_set_nss_high(SPI1);
    spi_send_msb_first(SPI1);
    spi_enable(SPI1);
}

// Отправляет команду радиомодулю
static void radio_command(uint8_t command)
{
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI1, command);
    gpio_set(GPIOC, RADIO_CSN);
}

// Записывает байт в регистр радиомодуля
static void radio_write_register(uint8_t reg, uint8_t value)
{
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI1, W_REGISTER | reg);
    spi_xfer(SPI1, value);
    gpio_set(GPIOC, RADIO_CSN);
}

// Записывает адрес для отправки и получения подтверждений
static void radio_write_address(uint8_t reg)
{
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI1, W_REGISTER | reg);
    for (uint8_t i = 0; i < sizeof(RADIO_ADDRESS); i++) {
        spi_xfer(SPI1, RADIO_ADDRESS[i]);
    }
    gpio_set(GPIOC, RADIO_CSN);
}

// Читает состояние радиомодуля
static uint8_t radio_status(void)
{
    gpio_clear(GPIOC, RADIO_CSN);
    uint8_t status = spi_xfer(SPI1, NOP);
    gpio_set(GPIOC, RADIO_CSN);
    return status;
}

// Настраивает передачу с подтверждением на канале 76 и скорости 1 Мбит/с
void nrf24_init(void)
{
    radio_gpio_spi_setup();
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
bool nrf24_send(const uint8_t *payload, uint8_t length)
{
    radio_write_register(STATUS, TX_DS | MAX_RT);
    gpio_clear(GPIOC, RADIO_CSN);
    spi_xfer(SPI1, W_TX_PAYLOAD);
    for (uint8_t i = 0; i < length; i++) {
        spi_xfer(SPI1, payload[i]);
    }
    gpio_set(GPIOC, RADIO_CSN);
    gpio_set(GPIOE, RADIO_CE);
    delay_ms(1);   // импульс CE длиннее минимальных 10 мкс
    gpio_clear(GPIOE, RADIO_CE);

    uint32_t start = millis();
    while (millis() - start < RADIO_TIMEOUT_MS) {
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
