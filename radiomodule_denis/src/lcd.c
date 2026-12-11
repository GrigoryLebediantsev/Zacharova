#include "lcd.h"
#include "systick.h"
#include <libopencm3/stm32/gpio.h>

#define LCD_PORT   GPIOD
#define LCD_RS     GPIO0
#define LCD_E      GPIO1
#define LCD_DB4    GPIO2
#define LCD_DB5    GPIO3
#define LCD_DB6    GPIO4
#define LCD_DB7    GPIO5

static void LCD_Pulse(void) {
    gpio_set(LCD_PORT, LCD_E);
    delay_ms(1);
    gpio_clear(LCD_PORT, LCD_E);
    delay_ms(1);
}

static void LCD_SendNibble(uint8_t nibble) {
    (nibble & 0x01) ? gpio_set(LCD_PORT, LCD_DB4) : gpio_clear(LCD_PORT, LCD_DB4);
    (nibble & 0x02) ? gpio_set(LCD_PORT, LCD_DB5) : gpio_clear(LCD_PORT, LCD_DB5);
    (nibble & 0x04) ? gpio_set(LCD_PORT, LCD_DB6) : gpio_clear(LCD_PORT, LCD_DB6);
    (nibble & 0x08) ? gpio_set(LCD_PORT, LCD_DB7) : gpio_clear(LCD_PORT, LCD_DB7);
    LCD_Pulse();
}

void LCD_SendCommand(uint8_t cmd) {
    gpio_clear(LCD_PORT, LCD_RS);
    LCD_SendNibble(cmd >> 4);
    LCD_SendNibble(cmd & 0x0F);
    if (cmd == 0x01 || cmd == 0x02) {
        delay_ms(2);
    }
}

void LCD_SendChar(char ch) {
    gpio_set(LCD_PORT, LCD_RS);
    LCD_SendNibble(ch >> 4);
    LCD_SendNibble(ch & 0x0F);
}

void LCD_Init(void) {
    delay_ms(50);

    gpio_clear(LCD_PORT, LCD_RS);

    LCD_SendNibble(0x03);
    delay_ms(5);
    LCD_SendNibble(0x03);
    delay_ms(1);
    LCD_SendNibble(0x03);
    delay_ms(1);
    LCD_SendNibble(0x02);

    LCD_SendCommand(0x28);
    LCD_SendCommand(0x0C);
    LCD_SendCommand(0x06);
    LCD_SendCommand(0x01);
    delay_ms(2);
}

void LCD_Clear(void) {
    LCD_SendCommand(0x01);
    delay_ms(2);
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? 0x80 + col : 0xC0 + col;
    LCD_SendCommand(addr);
}

void LCD_Print(char *str) {
    while (*str) {
        LCD_SendChar(*str++);
    }
}

// Новая функция: выводит строку и дозаполняет остаток пробелами,
// чтобы старый текст не оставался виден после более короткого нового.
void LCD_PrintLine(uint8_t row, char *str) {
    LCD_SetCursor(row, 0);
    uint8_t len = 0;
    while (str[len] && len < 16) {   // если экран на 20 символов, замени 16 на 20
        LCD_SendChar(str[len]);
        len++;
    }
    while (len < 16) {               // здесь тоже поменяй 16, если ширина другая
        LCD_SendChar(' ');
        len++;
    }
}