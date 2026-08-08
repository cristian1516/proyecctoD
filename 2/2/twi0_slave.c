/*
 * twi0_slave.c - ATmega328PB
 * Vector de interrupción: TWI0_vect (NO TWI_vect, ese es del 328P).
 */

#include "twi0_slave.h"
#include <avr/io.h>
#include <avr/interrupt.h>

#define TWINT_BIT   7
#define TWEA_BIT    6
#define TWSTA_BIT   5
#define TWSTO_BIT   4
#define TWWC_BIT    3
#define TWEN_BIT    2
#define TWIE_BIT    0

#define TWS_MASK    0xF8

/* Códigos de estado TWI para modo esclavo (estándar en todo AVR) */
#define TW_SR_SLA_ACK        0x60  // SLA+W recibido, ACK enviado
#define TW_SR_DATA_ACK       0x80  // dato recibido, ACK enviado
#define TW_SR_STOP           0xA0  // STOP o RESTART recibido
#define TW_ST_SLA_ACK        0xA8  // SLA+R recibido, ACK enviado
#define TW_ST_DATA_ACK       0xB8  // dato enviado, ACK recibido del master
#define TW_ST_DATA_NACK      0xC0  // dato enviado, NACK recibido del master

volatile uint8_t dato_recibido  = 0;
volatile uint8_t dato_a_enviar  = 0x55;
volatile uint8_t nuevo_dato_flag = 0;

void TWI0_SlaveInit(uint8_t direccion)
{
    TWAR0 = (direccion << 1); // bit0 = respuesta a general call (0 = no)
    TWCR0 = (1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
    sei();
}

ISR(TWI0_vect)
{
    uint8_t estado = TWSR0 & TWS_MASK;

    switch (estado)
    {
        case TW_SR_SLA_ACK:
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;

        case TW_SR_DATA_ACK:
            dato_recibido = TWDR0;
            nuevo_dato_flag = 1;
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;

        case TW_SR_STOP:
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;

        case TW_ST_SLA_ACK:
            TWDR0 = dato_a_enviar;
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;

        case TW_ST_DATA_ACK:
            TWDR0 = dato_a_enviar;
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;

        case TW_ST_DATA_NACK:
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;

        default:
            TWCR0 = (1<<TWINT_BIT)|(1<<TWEN_BIT)|(1<<TWEA_BIT)|(1<<TWIE_BIT);
            break;
    }
}
