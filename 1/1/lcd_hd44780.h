#ifndef LCD_HD44780_H_
#define LCD_HD44780_H_

#include <stdint.h>

void LCD_Init(void);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_SetCursor(uint8_t fila, uint8_t columna);
void LCD_Print(const char *str);
void LCD_Clear(void);

#endif /* LCD_HD44780_H_ */
