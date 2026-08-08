/*
 * lcd_hd44780.c - Driver LCD 16x2 en modo 4 bits (sin modulo I2C)
 * ATmega328PB - MASTER
 *
 * Conexiones:
 *   RS -> PD2      D4 -> PD4
 *   EN -> PD3      D5 -> PD5
 *                  D6 -> PD6
 *                  D7 -> PD7
 *   RW -> GND (modo solo escritura)
 */

#define F_CPU 16000000UL
#include "lcd_hd44780.h"
#include <avr/io.h>
#include <util/delay.h>

#define LCD_PORT   PORTD
#define LCD_DDR    DDRD

#define RS_PIN     PD2
#define EN_PIN     PD3
#define D4_PIN     PD4
#define D5_PIN     PD5
#define D6_PIN     PD6
#define D7_PIN     PD7

static void LCD_PulseEnable(void)
{
    LCD_PORT |= (1<<EN_PIN);
    _delay_us(1);
    LCD_PORT &= ~(1<<EN_PIN);
    _delay_us(100);
}

static void LCD_SendNibble(uint8_t nibble)
{
    LCD_PORT = (LCD_PORT & 0x0F) | (nibble & 0xF0);
    LCD_PulseEnable();
}

void LCD_Command(uint8_t cmd)
{
    LCD_PORT &= ~(1<<RS_PIN); // RS = 0 -> comando
    LCD_SendNibble(cmd & 0xF0);
    LCD_SendNibble((cmd << 4) & 0xF0);

    if (cmd == 0x01 || cmd == 0x02)
        _delay_ms(2); // clear/home necesitan mas tiempo
    else
        _delay_us(50);
}

void LCD_Data(uint8_t data)
{
    LCD_PORT |= (1<<RS_PIN); // RS = 1 -> dato
    LCD_SendNibble(data & 0xF0);
    LCD_SendNibble((data << 4) & 0xF0);
    _delay_us(50);
}

void LCD_Init(void)
{
    LCD_DDR |= (1<<RS_PIN)|(1<<EN_PIN)|(1<<D4_PIN)|(1<<D5_PIN)|(1<<D6_PIN)|(1<<D7_PIN);
    LCD_PORT &= ~((1<<RS_PIN)|(1<<EN_PIN));

    _delay_ms(40); // espera de encendido del LCD

    // Secuencia de inicializacion en modo 4 bits (HD44780)
    LCD_SendNibble(0x30);
    _delay_ms(5);
    LCD_SendNibble(0x30);
    _delay_us(150);
    LCD_SendNibble(0x30);
    _delay_us(150);
    LCD_SendNibble(0x20); // conmutar a modo 4 bits

    LCD_Command(0x28); // 4 bits, 2 lineas, fuente 5x8
    LCD_Command(0x0C); // display ON, cursor OFF, blink OFF
    LCD_Command(0x06); // incremento automatico, sin desplazamiento
    LCD_Command(0x01); // clear
    _delay_ms(2);
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
    _delay_ms(2);
}

void LCD_SetCursor(uint8_t fila, uint8_t columna)
{
    uint8_t direccion;
    switch (fila)
    {
        case 0:  direccion = 0x00 + columna; break;
        case 1:  direccion = 0x40 + columna; break;
        default: direccion = 0x00 + columna; break;
    }
    LCD_Command(0x80 | direccion);
}

void LCD_Print(const char *str)
{
    while (*str)
    {
        LCD_Data((uint8_t)*str);
        str++;
    }
}
