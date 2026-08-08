#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "twi0_master.h"
#include "lcd_hd44780.h"
#include "color_codes.h"

#define SLAVE_COLOR_ADDR  0x20   /* Esclavo 1: sensor de color TCS3200 */
#define SLAVE_SERVO_ADDR  0x22   /* Esclavo 3: servomotor de rotacion continua */
#define LCD_ANCHO         16

static const char* ColorTexto(uint8_t codigo)
{
	switch (codigo)
	{
		case COLOR_ROJO: return "Rojo";
		case COLOR_AZUL: return "Azul";
		default:         return "Desconocido";
	}
}

// Escribe el texto y rellena con espacios hasta 'ancho' columnas,
// asi se borra cualquier residuo del texto anterior en el LCD.
static void LCD_PrintPadded(const char *str, uint8_t ancho)
{
	uint8_t i = 0;
	while (str[i] != '\0' && i < ancho)
	{
		LCD_Data((uint8_t)str[i]);
		i++;
	}
	while (i < ancho)
	{
		LCD_Data(' ');
		i++;
	}
}

int main(void)
{
	TWI0_Init();
	LCD_Init();

	LCD_SetCursor(0, 0);
	LCD_Print("Color:");

	while (1)
	{
		uint8_t color = TWI0_ReadByteFromSlave(SLAVE_COLOR_ADDR);

		LCD_SetCursor(1, 0);
		LCD_PrintPadded(ColorTexto(color), LCD_ANCHO);

		// Activar el servo solo cuando el color detectado es Rojo
		uint8_t comando_servo = (color == COLOR_ROJO) ? 1 : 0;
		TWI0_WriteByteToSlave(SLAVE_SERVO_ADDR, comando_servo);

		_delay_ms(500);
	}
}