#ifndef TWI0_MASTER_H_
#define TWI0_MASTER_H_

#include <stdint.h>

/* Inicializa TWI0 en modo master (100kHz @ 16MHz) */
void TWI0_Init(void);

/* Primitivas de bajo nivel */
void    TWI0_Start(void);
void    TWI0_Stop(void);
void    TWI0_Write(uint8_t data);
uint8_t TWI0_ReadACK(void);
uint8_t TWI0_ReadNACK(void);
uint8_t TWI0_GetStatus(void);

/* Funciones de alto nivel */
void    TWI0_WriteByteToSlave(uint8_t addr, uint8_t data);
uint8_t TWI0_ReadByteFromSlave(uint8_t addr);
void    TWI0_WriteBufferToSlave(uint8_t addr, uint8_t *buf, uint8_t len);
uint8_t TWI0_ReadBufferFromSlave(uint8_t addr, uint8_t *buf, uint8_t len);

#endif /* TWI0_MASTER_H_ */
