/*
 * twi0_master.c - ATmega328PB
 * Registros con sufijo "0" (TWBR0, TWSR0, TWDR0, TWCR0).
 * Bits sin sufijo -> posiciones hardcodeadas para evitar
 * problemas de version del device pack.
 */

#include "twi0_master.h"
#include <avr/io.h>

#define TWINT_BIT   7
#define TWEA_BIT    6
#define TWSTA_BIT   5
#define TWSTO_BIT   4
#define TWWC_BIT    3
#define TWEN_BIT    2
#define TWIE_BIT    0

#define TWS_MASK    0xF8

void TWI0_Init(void)
{
    TWSR0 = 0x00;   // Prescaler = 1
    TWBR0 = 72;     // SCL = F_CPU/(16+2*TWBR0*prescaler) -> 100kHz @16MHz
}

void TWI0_Start(void)
{
    TWCR0 = (1<<TWINT_BIT)|(1<<TWSTA_BIT)|(1<<TWEN_BIT);
    while (!(TWCR0 & (1<<TWINT_BIT)));
}

void TWI0_Stop(void)
{
    TWCR0 = (1<<TWINT_BIT)|(1<<TWSTO_BIT)|(1<<TWEN_BIT);
    while (TWCR0 & (1<<TWSTO_BIT));
}

void TWI0_Write(uint8_t data)
{
    TWDR0 = data;
    TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT);
    while (!(TWCR0 & (1<<TWINT_BIT)));
}

uint8_t TWI0_ReadACK(void)
{
    TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT);
    while (!(TWCR0 & (1<<TWINT_BIT)));
    return TWDR0;
}

uint8_t TWI0_ReadNACK(void)
{
    TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT);
    while (!(TWCR0 & (1<<TWINT_BIT)));
    return TWDR0;
}

uint8_t TWI0_GetStatus(void)
{
    return (TWSR0 & TWS_MASK);
}

void TWI0_WriteByteToSlave(uint8_t addr, uint8_t data)
{
    TWI0_Start();
    TWI0_Write((addr<<1) | 0x00); // SLA+W
    TWI0_Write(data);
    TWI0_Stop();
}

uint8_t TWI0_ReadByteFromSlave(uint8_t addr)
{
    uint8_t data;
    TWI0_Start();
    TWI0_Write((addr<<1) | 0x01); // SLA+R
    data = TWI0_ReadNACK();
    TWI0_Stop();
    return data;
}

void TWI0_WriteBufferToSlave(uint8_t addr, uint8_t *buf, uint8_t len)
{
    TWI0_Start();
    TWI0_Write((addr<<1) | 0x00);
    for (uint8_t i = 0; i < len; i++)
    {
        TWI0_Write(buf[i]);
    }
    TWI0_Stop();
}

uint8_t TWI0_ReadBufferFromSlave(uint8_t addr, uint8_t *buf, uint8_t len)
{
    if (len == 0) return 0;

    TWI0_Start();
    TWI0_Write((addr<<1) | 0x01);

    for (uint8_t i = 0; i < len - 1; i++)
    {
        buf[i] = TWI0_ReadACK();
    }
    buf[len - 1] = TWI0_ReadNACK();

    TWI0_Stop();
    return len;
}
