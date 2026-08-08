#define F_CPU 16000000UL
#include <avr/io.h>
#include "twi0_slave.h"
#include "servo360.h"

#define MY_ADDR  0x22   /* Direccion del esclavo 3 (servo). Debe ser distinta a la del sensor de color (0x20) */

int main(void)
{
	SERVO_Init();
	TWI0_SlaveInit(MY_ADDR);

	while (1)
	{
		if (nuevo_dato_flag)
		{
			nuevo_dato_flag = 0;

			if (dato_recibido == 1)
			SERVO_Activar();
			else
			SERVO_Desactivar();
		}
	}
}

