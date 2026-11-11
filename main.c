#include <stdint.h>
#include <stdio.h>

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/i2c.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>

// 7-битные адреса датчиков на шине I2C; libopencm3 сдвигает их сама
#define ACC_ADDR 0x19   // акселерометр
#define MAG_ADDR 0x1E   // магнитометр

// Регистры акселерометра: у DLHC и AGR одинаковые
#define CTRL_REG1_A 0x20   // включение осей и частота измерений
#define CTRL_REG4_A 0x23   // диапазон и разрядность
#define OUT_X_L_A   0x28   // первый байт отсчётов X, Y, Z
#define AUTO_INC    0x80   // флаг к адресу регистра: читать регистры подряд

// Регистры магнитометра LSM303DLHC
#define DLHC_CRA_REG_M 0x00   // частота измерений
#define DLHC_CRB_REG_M 0x01   // диапазон измерений
#define DLHC_MR_REG_M  0x02   // режим работы
#define DLHC_OUT_X_H_M 0x03   // первый байт отсчётов: порядок X, Z, Y

// Регистры магнитометра LSM303AGR
#define AGR_WHO_AM_I_M   0x4F   // идентификатор датчика
#define AGR_CFG_REG_A_M  0x60   // частота и режим измерений
#define AGR_CFG_REG_C_M  0x62   // биты управления: здесь BDU
#define AGR_OUTX_L_REG_M 0x68   // первый байт отсчётов: порядок X, Y, Z

// Значения, записываемые в датчики при запуске
#define ACC_ENABLE_100HZ_XYZ 0x57   // CTRL_REG1_A: 100 Гц, все три оси, обычный режим
#define ACC_BDU_HIGH_RES_2G  0x88   // CTRL_REG4_A: ±2g, 12 бит, BDU
#define DLHC_MAG_RATE_15HZ   0x10   // CRA_REG_M: 15 Гц
#define DLHC_MAG_RANGE_1_3G  0x20   // CRB_REG_M: ±1.3 Гс
#define MAG_CONTINUOUS_MODE  0x00   // MR_REG_M: измерения без остановки
#define AGR_MAG_TEMP_COMP    0x80   // CFG_REG_A_M: термокомпенсация
#define AGR_MAG_BDU          0x10   // CFG_REG_C_M: BDU; отсчёт не обновится посреди чтения
#define AGR_MAG_ID           0x40   // ответ WHO_AM_I у AGR

#define CLK_MHZ 8u   // HSI после сброса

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

    // Светодиоды LD3 (PE9) и LD10 (PE13)
    gpio_mode_setup(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO9 | GPIO13);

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

// UART-вывод

// Отправляет строку по UART, дожидаясь отправки каждого символа
static void uart_print(const char *text)
{
    while (*text) {
        usart_send_blocking(USART1, (uint8_t)*text++);
    }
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

// Читает сырые отсчёты акселерометра и магнитометра
static void read_sensor_raw(int16_t acceleration[3], int16_t magnetic_field[3])
{
    uint8_t raw_bytes[6];
    reg_read(ACC_ADDR, OUT_X_L_A | AUTO_INC, raw_bytes, 6);

    for (int i = 0; i < 3; i++) {
        // Отсчёт 12-битный и лежит в старших разрядах пары байтов
        int16_t raw = (int16_t)((raw_bytes[2 * i + 1] << 8) | raw_bytes[2 * i]) >> 4;
        acceleration[i] = raw;
    }

    if (sensor_type == SENSOR_DLHC) {
        reg_read(MAG_ADDR, DLHC_OUT_X_H_M, raw_bytes, 6);
        // У DLHC байты осей идут в порядке X, Z, Y
        int16_t x = (int16_t)((raw_bytes[0] << 8) | raw_bytes[1]);
        int16_t z = (int16_t)((raw_bytes[2] << 8) | raw_bytes[3]);
        int16_t y = (int16_t)((raw_bytes[4] << 8) | raw_bytes[5]);
        magnetic_field[0] = x;
        magnetic_field[1] = y;
        magnetic_field[2] = z;
    } else {
        reg_read(MAG_ADDR, AGR_OUTX_L_REG_M, raw_bytes, 6);
        for (int i = 0; i < 3; i++) {
            int16_t raw = (int16_t)((raw_bytes[2 * i + 1] << 8) | raw_bytes[2 * i]);
            magnetic_field[i] = raw;
        }
    }
}

// Переводит сырые отсчёты акселерометра в mg
static void convert_acceleration(const int16_t raw[3], int16_t result[3])
{
    // У AGR единица отсчёта = 0.98 mg; у DLHC единица сразу в mg
    for (int i = 0; i < 3; i++)
        result[i] = sensor_type == SENSOR_AGR ? (int16_t)((int32_t)raw[i] * 98 / 100) : raw[i];
}

// Переводит сырые отсчёты магнитометра в мГауссы
static void convert_magnetic_field(const int16_t raw[3], int16_t result[3])
{
    // У AGR единица отсчёта = 1.5 мГ; у DLHC в ±1.3 Гс: 1100 мГ по X и Y, 980 по Z
    for (int i = 0; i < 3; i++)
        result[i] = sensor_type == SENSOR_AGR ? (int16_t)((int32_t)raw[i] * 3 / 2)
            : (int16_t)((int32_t)raw[i] * 1000 / (i == 2 ? 980 : 1100));
}

// Десять раз в секунду отправляет на ПК строку с отсчётами датчиков
int main(void)
{
    char line[128];
    int16_t acceleration_raw[3], magnetic_raw[3];
    int16_t acceleration[3], magnetic_field[3];

    init_gpio();
    init_systick();
    init_uart();
    init_i2c();

    delay_ms(10);   // датчик готов к обмену не сразу после питания

    gpio_set(GPIOE, GPIO13);   // LD10 горит во время настройки датчика: зависание I2C его не погасит
    init_sensor();
    gpio_clear(GPIOE, GPIO13);

    while (1) {
        read_sensor_raw(acceleration_raw, magnetic_raw);
        convert_acceleration(acceleration_raw, acceleration);
        convert_magnetic_field(magnetic_raw, magnetic_field);

        // Строка для ПК: ax, ay, az, mx, my, mz
        snprintf(line, sizeof(line),
                 "%d,%d,%d,%d,%d,%d\r\n",
                 acceleration[0], acceleration[1], acceleration[2], magnetic_field[0], magnetic_field[1], magnetic_field[2]);
        uart_print(line);

        gpio_toggle(GPIOE, GPIO9);   // LD3: мигание при каждой отправке
        delay_ms(100);
    }

    return 0;
}
