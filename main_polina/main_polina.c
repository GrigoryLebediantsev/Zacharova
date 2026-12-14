#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/i2c.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>

enum {
    SENSOR_VALUE_COUNT = 6,
    SENSOR_PAYLOAD_SIZE = SENSOR_VALUE_COUNT * 2,
    SENSOR_FRAME_RAW_SIZE = SENSOR_PAYLOAD_SIZE + 2,   // показания и CRC
    SENSOR_FRAME_COBS_SIZE = SENSOR_FRAME_RAW_SIZE + 1,
    SENSOR_UART_FRAME_SIZE = SENSOR_FRAME_COBS_SIZE + 1   // с разделителем 0x00
};

// 7-битные адреса датчиков на шине I2C; libopencm3 сдвигает их сама
static const uint8_t ACC_ADDR = 0x19;   // акселерометр
static const uint8_t MAG_ADDR = 0x1E;   // магнитометр

// Регистры акселерометра: у DLHC и AGR одинаковые
static const uint8_t CTRL_REG1_A = 0x20;   // включение осей и частота измерений
static const uint8_t CTRL_REG4_A = 0x23;   // диапазон и разрядность
static const uint8_t OUT_X_L_A = 0x28;     // первый байт отсчётов X, Y, Z
static const uint8_t AUTO_INC = 0x80;      // флаг к адресу регистра: читать регистры подряд

// Регистры магнитометра LSM303DLHC
static const uint8_t DLHC_CRA_REG_M = 0x00;   // частота измерений
static const uint8_t DLHC_CRB_REG_M = 0x01;   // диапазон измерений
static const uint8_t DLHC_MR_REG_M = 0x02;    // режим работы
static const uint8_t DLHC_OUT_X_H_M = 0x03;   // первый байт отсчётов: порядок X, Z, Y

// Регистры магнитометра LSM303AGR
static const uint8_t AGR_WHO_AM_I_M = 0x4F;     // идентификатор датчика
static const uint8_t AGR_CFG_REG_A_M = 0x60;    // частота и режим измерений
static const uint8_t AGR_CFG_REG_C_M = 0x62;    // биты управления: здесь BDU
static const uint8_t AGR_OUTX_L_REG_M = 0x68;   // первый байт отсчётов: порядок X, Y, Z

// Значения, записываемые в датчики при запуске
static const uint8_t ACC_ENABLE_100HZ_XYZ = 0x57;   // CTRL_REG1_A: 100 Гц, все три оси, обычный режим
static const uint8_t ACC_BDU_HIGH_RES_2G = 0x88;    // CTRL_REG4_A: ±2g, 12 бит, BDU
static const uint8_t DLHC_MAG_RATE_15HZ = 0x10;     // CRA_REG_M: 15 Гц
static const uint8_t DLHC_MAG_RANGE_1_3G = 0x20;    // CRB_REG_M: ±1.3 Гс
static const uint8_t MAG_CONTINUOUS_MODE = 0x00;    // MR_REG_M: измерения без остановки
static const uint8_t AGR_MAG_TEMP_COMP = 0x80;      // CFG_REG_A_M: термокомпенсация
static const uint8_t AGR_MAG_BDU = 0x10;            // CFG_REG_C_M: BDU; отсчёт не обновится посреди чтения
static const uint8_t AGR_MAG_ID = 0x40;             // ответ WHO_AM_I у AGR

static const uint32_t CLK_MHZ = 8;   // HSI после сброса

// Светодиоды платы, оба на GPIOE
static const uint16_t LED_MEASURE = GPIO9;    // LD3
static const uint16_t LED_ERROR = GPIO13;     // LD10

// Отсчёты по осям X, Y, Z
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} xyz_t;

static volatile uint32_t ticks_ms;   // миллисекунды с запуска

// Датчик на плате: DLHC или AGR
typedef enum { SENSOR_DLHC, SENSOR_AGR } sensor_type_t;
static sensor_type_t sensor_type = SENSOR_DLHC;   // init_sensor заменит по ответу WHO_AM_I

// Время

// Счёт миллисекунд: прерывание SysTick приходит раз в 1 мс
void sys_tick_handler(void)
{
    ticks_ms++;
}

// Настраивает прерывание SysTick на каждую миллисекунду
static void init_systick(void)
{
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(CLK_MHZ * 1000u - 1u);   // минус 1: счёт SysTick идёт с нуля
    systick_clear();
    systick_interrupt_enable();
    systick_counter_enable();
}

// Ждёт заданное число миллисекунд
static void delay_ms(uint32_t ms)
{
    uint32_t start = ticks_ms;
    while ((ticks_ms - start) < ms) { }   // беззнаковая разность верна и после переполнения счётчика
}

// Периферия

// Настраивает выводы под светодиоды, USART1 и I2C1
static void init_gpio(void)
{
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_GPIOE);

    gpio_mode_setup(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_MEASURE | LED_ERROR);

    // USART1: PC4 -> TX, PC5 -> RX
    gpio_mode_setup(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO4 | GPIO5);
    gpio_set_af(GPIOC, GPIO_AF7, GPIO4 | GPIO5);

    // I2C1: PB6 -> SCL, PB7 -> SDA; open-drain
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO6 | GPIO7);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GPIO6 | GPIO7);
    gpio_set_af(GPIOB, GPIO_AF4, GPIO6 | GPIO7);
}

// Настраивает USART1: 115200 бод, 8 бит, без чётности
static void init_uart(void)
{
    rcc_periph_clock_enable(RCC_USART1);

    usart_set_baudrate(USART1, 115200);
    usart_set_databits(USART1, 8);
    usart_set_stopbits(USART1, USART_STOPBITS_1);
    usart_set_parity(USART1, USART_PARITY_NONE);
    usart_set_flow_control(USART1, USART_FLOWCONTROL_NONE);
    usart_set_mode(USART1, USART_MODE_TX_RX);
    usart_enable(USART1);
}

// Настраивает I2C1 на 100 кГц
static void init_i2c(void)
{
    rcc_periph_clock_enable(RCC_I2C1);
    rcc_periph_reset_pulse(RST_I2C1);

    i2c_peripheral_disable(I2C1);
    i2c_enable_analog_filter(I2C1);
    i2c_set_digital_filter(I2C1, 0);
    i2c_set_speed(I2C1, i2c_speed_sm_100k, CLK_MHZ);
    i2c_enable_stretching(I2C1);
    i2c_set_7bit_addr_mode(I2C1);
    i2c_peripheral_enable(I2C1);
}

// I2C-регистры

// Записывает байт в регистр датчика
static void reg_write(uint8_t device_address, uint8_t reg, uint8_t value)
{
    uint8_t buf[2] = { reg, value };
    i2c_transfer7(I2C1, device_address, buf, 2, NULL, 0);
}

// Читает length байтов из регистров датчика, начиная с reg
static void reg_read(uint8_t device_address, uint8_t reg, uint8_t *buffer, size_t length)
{
    i2c_transfer7(I2C1, device_address, &reg, 1, buffer, length);
}

// LSM303

// Склеивает два байта в знаковое число: low — младший байт
static int16_t bytes_to_int16(uint8_t low, uint8_t high)
{
    return (int16_t)((high << 8) | low);
}

// Умножает значение на дробь num/den, считая в 32 битах
static int16_t mul_div(int16_t value, int32_t num, int32_t den)
{
    return (int16_t)((int32_t)value * num / den);
}

// Определяет датчик на плате и настраивает его
static void init_sensor(void)
{
    // WHO_AM_I отвечает только AGR: по этому и различаем датчики
    uint8_t sensor_id = 0;
    reg_read(MAG_ADDR, AGR_WHO_AM_I_M, &sensor_id, 1);
    sensor_type = (sensor_id == AGR_MAG_ID) ? SENSOR_AGR : SENSOR_DLHC;

    // Акселерометр: у DLHC и AGR настраивается одинаково
    reg_write(ACC_ADDR, CTRL_REG1_A, ACC_ENABLE_100HZ_XYZ);
    reg_write(ACC_ADDR, CTRL_REG4_A, ACC_BDU_HIGH_RES_2G);

    if (sensor_type == SENSOR_DLHC) {
        reg_write(MAG_ADDR, DLHC_CRA_REG_M, DLHC_MAG_RATE_15HZ);
        reg_write(MAG_ADDR, DLHC_CRB_REG_M, DLHC_MAG_RANGE_1_3G);
        reg_write(MAG_ADDR, DLHC_MR_REG_M, MAG_CONTINUOUS_MODE);
    } else {
        reg_write(MAG_ADDR, AGR_CFG_REG_A_M, AGR_MAG_TEMP_COMP);
        reg_write(MAG_ADDR, AGR_CFG_REG_C_M, AGR_MAG_BDU);
    }
}

// Читает сырые отсчёты акселерометра
static xyz_t read_acceleration(void)
{
    uint8_t raw_bytes[6];
    reg_read(ACC_ADDR, OUT_X_L_A | AUTO_INC, raw_bytes, 6);

    xyz_t raw;
    // Отсчёт 12-битный и лежит в старших разрядах пары байтов
    raw.x = bytes_to_int16(raw_bytes[0], raw_bytes[1]) >> 4;
    raw.y = bytes_to_int16(raw_bytes[2], raw_bytes[3]) >> 4;
    raw.z = bytes_to_int16(raw_bytes[4], raw_bytes[5]) >> 4;
    return raw;
}

// Читает сырые отсчёты магнитометра
static xyz_t read_magnetic_field(void)
{
    uint8_t raw_bytes[6];
    xyz_t raw;

    if (sensor_type == SENSOR_DLHC) {
        reg_read(MAG_ADDR, DLHC_OUT_X_H_M, raw_bytes, 6);
        // У DLHC байты осей идут в порядке X, Z, Y
        raw.x = bytes_to_int16(raw_bytes[1], raw_bytes[0]);
        raw.z = bytes_to_int16(raw_bytes[3], raw_bytes[2]);
        raw.y = bytes_to_int16(raw_bytes[5], raw_bytes[4]);
    } else {
        reg_read(MAG_ADDR, AGR_OUTX_L_REG_M, raw_bytes, 6);
        raw.x = bytes_to_int16(raw_bytes[0], raw_bytes[1]);
        raw.y = bytes_to_int16(raw_bytes[2], raw_bytes[3]);
        raw.z = bytes_to_int16(raw_bytes[4], raw_bytes[5]);
    }

    return raw;
}

// Переводит сырые отсчёты акселерометра в mg
static xyz_t convert_acceleration(xyz_t raw)
{
    // У AGR единица отсчёта = 0.98 mg; у DLHC единица сразу в mg
    if (sensor_type == SENSOR_AGR) {
        raw.x = mul_div(raw.x, 98, 100);
        raw.y = mul_div(raw.y, 98, 100);
        raw.z = mul_div(raw.z, 98, 100);
    }
    return raw;
}

// Переводит сырые отсчёты магнитометра в мГауссы
static xyz_t convert_magnetic_field(xyz_t raw)
{
    if (sensor_type == SENSOR_AGR) {
        // У AGR единица отсчёта = 1.5 мГ
        raw.x = mul_div(raw.x, 3, 2);
        raw.y = mul_div(raw.y, 3, 2);
        raw.z = mul_div(raw.z, 3, 2);
    } else {
        // У DLHC в диапазоне ±1.3 Гс: 1100 мГ по X и Y, 980 по Z
        raw.x = mul_div(raw.x, 1000, 1100);
        raw.y = mul_div(raw.y, 1000, 1100);
        raw.z = mul_div(raw.z, 1000, 980);
    }
    return raw;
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

// Записывает показания и CRC младшим байтом вперёд, кодирует COBS и добавляет 0x00.
static void sensor_frame_encode(const int16_t *values, uint8_t *frame)
{
    uint8_t raw[SENSOR_FRAME_RAW_SIZE];
    for (uint8_t i = 0; i < SENSOR_VALUE_COUNT; i++) {
        uint16_t value = (uint16_t)values[i];
        raw[2 * i] = (uint8_t)value;
        raw[2 * i + 1] = (uint8_t)(value >> 8);
    }
    uint16_t crc = sensor_crc16(raw);
    raw[SENSOR_PAYLOAD_SIZE] = (uint8_t)crc;
    raw[SENSOR_PAYLOAD_SIZE + 1] = (uint8_t)(crc >> 8);

    // Код блока COBS равен числу следующих ненулевых байтов плюс один.
    uint8_t code_index = 0;
    uint8_t output = 1;
    for (uint8_t i = 0; i < SENSOR_FRAME_RAW_SIZE; i++) {
        if (raw[i] == 0) {
            frame[code_index] = output - code_index;
            code_index = output++;
        } else {
            frame[output++] = raw[i];
        }
    }
    frame[code_index] = output - code_index;
    frame[output] = 0;
}

// Отправляет по UART один двоичный кадр с отсчётами на каждое измерение
int main(void)
{
    init_gpio();
    init_systick();
    init_uart();
    init_i2c();

    delay_ms(10);   // датчик готов к обмену не сразу после питания

    gpio_set(GPIOE, LED_ERROR);   // горит во время настройки датчика: зависание I2C его не погасит
    init_sensor();
    gpio_clear(GPIOE, LED_ERROR);

    while (true) {
        xyz_t acceleration_raw = read_acceleration();
        xyz_t magnetic_field_raw = read_magnetic_field();
        xyz_t acceleration = convert_acceleration(acceleration_raw);
        xyz_t magnetic_field = convert_magnetic_field(magnetic_field_raw);

        int16_t values[SENSOR_VALUE_COUNT] = {
            acceleration.x, acceleration.y, acceleration.z,
            magnetic_field.x, magnetic_field.y, magnetic_field.z
        };
        uint8_t frame[SENSOR_UART_FRAME_SIZE];
        sensor_frame_encode(values, frame);
        for (uint8_t i = 0; i < sizeof(frame); i++) {
            usart_send_blocking(USART1, frame[i]);
        }

        gpio_toggle(GPIOE, LED_MEASURE);
        delay_ms(300);
    }
}
