#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(char *str);
void LCD_PrintLine(uint8_t row, char *str);   // ← новая функция
void LCD_SendCommand(uint8_t cmd);
void LCD_SendChar(char ch);

#endif