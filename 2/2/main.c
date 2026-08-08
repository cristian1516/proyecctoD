#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "twi0_slave.h"
#include "tcs3200.h"

#define MY_ADDR  0x20   /* Debe coincidir con SLAVE_ADDR del master */

int main(void)
{
	TCS3200_Init();

	// Calibracion de ambiente: el sensor debe quedar SIN objeto en frente
	// durante el arranque (dale ~2s de margen antes de poner algo).
	_delay_ms(2000);
	TCS3200_Calibrar();

	TWI0_SlaveInit(MY_ADDR);

	while (1)
	{
		uint8_t color = TCS3200_DetectarColor();
		dato_a_enviar = color; // el master lo lee por I2C cuando hace SLA+R

		_delay_ms(200);
	}
}