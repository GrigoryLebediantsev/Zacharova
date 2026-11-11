/**
 * STM32F3DISCOVERY (STM32F303VCT6) + libopencm3
 * Чтение LSM303DLHC / LSM303AGR (акселерометр + магнитометр) по I2C1
 * и передача данных на ПК по USART1 (виртуальный COM-порт ST-LINK).
 *
 * Подключения на плате (UM1570, Table 7):
 *   LSM303 SCL -> PB6 (I2C1_SCL, AF4)
 *   LSM303 SDA -> PB7 (I2C1_SDA, AF4)
 *   USART1 TX  -> PC4 (AF7) -> ST-LINK VCP (SB13 ON)
 *   USART1 RX  -> PC5 (AF7) <- ST-LINK VCP (SB15 ON)
 *   LD3  (PE9)  - мигает при каждом измерении
 *   LD10 (PE13) - горит при ошибке
 *
 * Тактирование: по умолчанию после сброса (HSI 8 МГц), I2C1 и USART1 тоже от 8 МГц.
 * Вывод: 115200 8N1, строки с подписями:
 *   Accel [mg]: X=... Y=... Z=...  |  Mag [mGauss]: X=... Y=... Z=...
 */

#include <stdint.h>
#include <stdio.h>

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/i2c.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>

/* ---------- 7-битные адреса (libopencm3 сдвигает сам) ---------- */
#define ACC_ADDR            0x19
#define MAG_ADDR            0x1E

/* ---------- Акселерометр (одинаково для DLHC и AGR) ---------- */
#define CTRL_REG1_A         0x20
#define CTRL_REG4_A         0x23
#define OUT_X_L_A           0x28
#define AUTO_INC            0x80   /* MSB подадреса = автоинкремент */

/* ---------- Магнитометр LSM303DLHC ---------- */
#define DLHC_CRA_REG_M      0x00
#define DLHC_CRB_REG_M      0x01
#define DLHC_MR_REG_M       0x02
#define DLHC_OUT_X_H_M      0x03   /* X_H, X_L, Z_H, Z_L, Y_H, Y_L */

/* ---------- Магнитометр LSM303AGR ---------- */
#define AGR_WHO_AM_I_M      0x4F   /* = 0x40 у AGR */
#define AGR_CFG_REG_A_M     0x60
#define AGR_CFG_REG_C_M     0x62
#define AGR_OUTX_L_REG_M    0x68   /* X_L, X_H, Y_L, Y_H, Z_L, Z_H */

/* Значения конфигурации регистров датчиков */
#define ACC_ENABLE_100HZ_XYZ  0x57
#define ACC_BDU_HIGH_RES_2G   0x88
#define DLHC_MAG_RATE_15HZ    0x10
#define DLHC_MAG_RANGE_1_3G   0x20
#define MAG_CONTINUOUS_MODE   0x00
#define AGR_MAG_TEMP_COMP     0x80
#define AGR_MAG_BDU           0x10
#define AGR_MAG_ID            0x40

#define CLK_MHZ             8u     /* HSI после сброса */

static volatile uint32_t ticks_ms = 0;
typedef enum { SENSOR_DLHC, SENSOR_AGR } sensor_type_t;
static sensor_type_t sensor_type = SENSOR_DLHC;

/* ======================== Время ======================== */
void sys_tick_handler(void)
{
    ticks_ms++;
}

static void init_systick(void)
{
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(CLK_MHZ * 1000u - 1u);   /* 1 мс */
    systick_clear();
    systick_interrupt_enable();
    systick_counter_enable();
}

static void delay_ms(uint32_t ms)
{
    uint32_t start = ticks_ms;
    while ((ticks_ms - start) < ms) { }
}

/* ======================== Периферия ======================== */
static void init_gpio(void)
{
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_GPIOE);

    /* LD3 (PE9), LD10 (PE13) */
    gpio_mode_setup(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO9 | GPIO13);

    /* USART1: PC4 = TX, PC5 = RX, AF7 */
    gpio_mode_setup(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO4 | GPIO5);
    gpio_set_af(GPIOC, GPIO_AF7, GPIO4 | GPIO5);

    /* I2C1: PB6 = SCL, PB7 = SDA, AF4, open-drain */
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO6 | GPIO7);
    gpio_set_output_options(GPIOB, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GPIO6 | GPIO7);
    gpio_set_af(GPIOB, GPIO_AF4, GPIO6 | GPIO7);
}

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

static void init_i2c(void)
{
    rcc_periph_clock_enable(RCC_I2C1);
    rcc_periph_reset_pulse(RST_I2C1);

    i2c_peripheral_disable(I2C1);
    i2c_enable_analog_filter(I2C1);
    i2c_set_digital_filter(I2C1, 0);
    i2c_set_speed(I2C1, i2c_speed_sm_100k, CLK_MHZ);  /* 100 кГц */
    i2c_enable_stretching(I2C1);
    i2c_set_7bit_addr_mode(I2C1);
    i2c_peripheral_enable(I2C1);
}

/* ======================== UART-вывод ======================== */
static void uart_print(const char *text)
{
    while (*text) {
        usart_send_blocking(USART1, (uint8_t)*text++);
    }
}

/* ======================== I2C-регистры ======================== */
static void reg_write(uint8_t device_address, uint8_t reg, uint8_t value)
{
    uint8_t buf[2] = { reg, value };
    i2c_transfer7(I2C1, device_address, buf, 2, NULL, 0);
}

static void reg_read(uint8_t device_address, uint8_t reg, uint8_t *buffer, size_t length)
{
    i2c_transfer7(I2C1, device_address, &reg, 1, buffer, length);
}

/* ======================== LSM303 ======================== */
static void init_sensor(void)
{
    uint8_t sensor_id = 0;
    reg_read(MAG_ADDR, AGR_WHO_AM_I_M, &sensor_id, 1);
    sensor_type = (sensor_id == AGR_MAG_ID) ? SENSOR_AGR : SENSOR_DLHC;

    /* Акселерометр: 100 Гц, normal mode, XYZ вкл.; BDU, ±2g, HR (12 бит) */
    reg_write(ACC_ADDR, CTRL_REG1_A, ACC_ENABLE_100HZ_XYZ);
    reg_write(ACC_ADDR, CTRL_REG4_A, ACC_BDU_HIGH_RES_2G);

    if (sensor_type == SENSOR_DLHC) {
        /* DLHC: 15 Гц, ±1.3 Гс, непрерывный режим */
        reg_write(MAG_ADDR, DLHC_CRA_REG_M, DLHC_MAG_RATE_15HZ);
        reg_write(MAG_ADDR, DLHC_CRB_REG_M, DLHC_MAG_RANGE_1_3G);
        reg_write(MAG_ADDR, DLHC_MR_REG_M, MAG_CONTINUOUS_MODE);
    } else {
        /* AGR: термокомпенсация, 10 Гц, непрерывный режим; BDU */
        reg_write(MAG_ADDR, AGR_CFG_REG_A_M, AGR_MAG_TEMP_COMP);
        reg_write(MAG_ADDR, AGR_CFG_REG_C_M, AGR_MAG_BDU);
    }
}

/* Ускорение в mg */
static void read_sensor_raw(int16_t acceleration[3], int16_t magnetic_field[3])
{
    uint8_t raw_bytes[6];
    reg_read(ACC_ADDR, OUT_X_L_A | AUTO_INC, raw_bytes, 6);

    for (int i = 0; i < 3; i++) {
        int16_t raw = (int16_t)((raw_bytes[2 * i + 1] << 8) | raw_bytes[2 * i]) >> 4;  /* 12 бит, выровнено влево */
        acceleration[i] = raw;
    }

    if (sensor_type == SENSOR_DLHC) {
        reg_read(MAG_ADDR, DLHC_OUT_X_H_M, raw_bytes, 6);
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

/* Преобразование сырых отсчётов в mg и mGauss. */
static void convert_acceleration(const int16_t raw[3], int16_t result[3])
{
    for (int i = 0; i < 3; i++)
        result[i] = sensor_type == SENSOR_AGR ? (int16_t)((int32_t)raw[i] * 98 / 100) : raw[i];
}

static void convert_magnetic_field(const int16_t raw[3], int16_t result[3])
{
    for (int i = 0; i < 3; i++)
        result[i] = sensor_type == SENSOR_AGR ? (int16_t)((int32_t)raw[i] * 3 / 2)
            : (int16_t)((int32_t)raw[i] * 1000 / (i == 2 ? 980 : 1100));
}

/* ======================== main ======================== */
int main(void)
{
    char line[128];
    int16_t acceleration_raw[3], magnetic_raw[3];
    int16_t acceleration[3], magnetic_field[3];

    init_gpio();
    init_systick();
    init_uart();
    init_i2c();

    delay_ms(10);   /* датчику нужно время после подачи питания */

    gpio_set(GPIOE, GPIO13);        /* LD10: если зависнет на I2C, останется гореть */
    init_sensor();
    gpio_clear(GPIOE, GPIO13);

    while (1) {
        read_sensor_raw(acceleration_raw, magnetic_raw);
        convert_acceleration(acceleration_raw, acceleration);
        convert_magnetic_field(magnetic_raw, magnetic_field);

        snprintf(line, sizeof(line),
                 "%d,%d,%d,%d,%d,%d\r\n",
                 acceleration[0], acceleration[1], acceleration[2], magnetic_field[0], magnetic_field[1], magnetic_field[2]);
        uart_print(line);

        gpio_toggle(GPIOE, GPIO9);  /* LD3 */
        delay_ms(100);              /* ~10 строк в секунду */
    }

    return 0;
}
