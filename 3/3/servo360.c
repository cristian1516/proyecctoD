/*
 * servo360.c - Control de servomotor de rotacion continua (Tower Pro 360)
 * ATmega328PB - SLAVE 3
 *
 * Usa Timer1 en modo Fast PWM (TOP = ICR1) para generar la señal de
 * 50Hz que espera el servo. Pin de señal: OC1A (PB1).
 *
 * SERVO_Desactivar() no manda un pulso neutro (~1500us): DESCONECTA
 * la salida PWM del pin (COM1A1:0 = 00) y deja el pin en bajo. Asi
 * el servo no recibe ningun pulso mientras esta "apagado", evitando
 * el jitter/drift que algunos servos de rotacion continua tienen en
 * su punto neutro.
 *
 * Alimentacion: el servo se alimenta de una fuente de 5V APARTE
 * (no del regulador del microcontrolador), con GND en comun.
 */

#define F_CPU 16000000UL
#include "servo360.h"
#include <avr/io.h>

#define SERVO_PIN   PB1   // OC1A

// Velocidad fija cuando esta activo (rango tipico 1000-2000us:
// 1000 = velocidad maxima en un sentido, 1500 = detenido,
// 2000 = velocidad maxima en el otro sentido). Ajustar si se
// necesita otra velocidad o el sentido contrario.
#define TICKS_POR_US     2      // 16MHz/8 = 2MHz de reloj del timer -> 2 ticks/us
#define PULSO_ACTIVO_US  1000   // velocidad maxima en un sentido

void SERVO_Init(void)
{
    DDRB |= (1<<SERVO_PIN);

    // Fast PWM, TOP = ICR1 (modo 14)
    TCCR1A = (1<<WGM11);
    TCCR1B = (1<<WGM13)|(1<<WGM12)|(1<<CS11); // prescaler = 8

    ICR1 = 39999; // periodo de 20ms (50Hz) con reloj de timer a 2MHz

    SERVO_Desactivar(); // arrancar apagado
}

void SERVO_Activar(void)
{
    OCR1A = (uint16_t)(PULSO_ACTIVO_US * TICKS_POR_US);
    TCCR1A |= (1<<COM1A1); // reconectar OC1A -> PWM no invertido
}

void SERVO_Desactivar(void)
{
    TCCR1A &= ~((1<<COM1A1)|(1<<COM1A0)); // desconectar OC1A del pin
    PORTB &= ~(1<<SERVO_PIN);             // dejar el pin en bajo
}
