#ifndef TWI0_SLAVE_H_
#define TWI0_SLAVE_H_

#include <stdint.h>

/* Inicializa TWI0 en modo esclavo con la dirección dada (7 bits) */
void TWI0_SlaveInit(uint8_t direccion);

/* Último byte recibido del master */
extern volatile uint8_t dato_recibido;

/* Byte que se envía cuando el master hace una lectura */
extern volatile uint8_t dato_a_enviar;

/* Se pone en 1 cada vez que llega un dato nuevo; el main debe limpiarla */
extern volatile uint8_t nuevo_dato_flag;

#endif /* TWI0_SLAVE_H_ */
