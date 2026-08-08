/*
 * tcs3200.c - Driver para sensor de color TCS3200/TCS230
 * ATmega328PB - SLAVE
 *
 * Solo se leen los canales ROJO y AZUL.
 *
 * Conexiones:
 *   S0  -> PD2
 *   S1  -> PD3
 *   S2  -> PD4
 *   S3  -> PD6
 *   OUT -> PD5  (OBLIGATORIO: es el pin T1, entrada de reloj externo del Timer1)
 *   OE  -> GND  (habilitado permanentemente)
 *
 * Metodo de lectura: se cuentan los pulsos de OUT durante una ventana
 * de 100ms usando el Timer1 como contador de eventos externos.
 *
 * Calibracion: TCS3200_Calibrar() se debe llamar UNA VEZ al iniciar,
 * con el sensor SIN NINGUN objeto en frente. Guarda como "linea base"
 * lo que el sensor ve por la luz ambiente sola, y esa base se resta
 * de cada lectura futura. Esto evita que la luz ambiente (que casi
 * siempre tiene mas componente rojo que azul) haga que el sensor
 * quede marcando "Rojo" sin que haya ningun objeto real.
 *
 * Clasificacion: se compara rojo contra azul (ya sin el offset de
 * ambiente). Si ninguno de los dos supera UMBRAL_MINIMO, se asume
 * que no hay objeto -> desconocido. Si la diferencia entre ambos no
 * supera +/-HISTERESIS, tambien se reporta desconocido. No se
 * mantiene memoria del ultimo color.
 */

#define F_CPU 16000000UL
#include "tcs3200.h"
#include <avr/io.h>
#include <util/delay.h>

#define S0_PIN  PD2
#define S1_PIN  PD3
#define S2_PIN  PD4
#define S3_PIN  PD6

#define VENTANA_MS    80
#define HISTERESIS    30   // banda de ambiguedad alrededor de la diferencia rojo-azul
#define UMBRAL_MINIMO 70   // conteo minimo (ya sin offset) para considerar que hay objeto

static uint16_t offset_rojo = 0;
static uint16_t offset_azul = 0;

static uint16_t TCS3200_ContarPulsos(void)
{
    TCCR1B = 0x00;      // detener timer
    TCNT1  = 0x0000;    // reiniciar contador

    // Reloj externo en pin T1 (PD5), flanco de subida
    TCCR1B = (1<<CS12)|(1<<CS11)|(1<<CS10);

    _delay_ms(VENTANA_MS);

    TCCR1B = 0x00;      // detener conteo
    return TCNT1;
}

static void TCS3200_SeleccionarFiltro(uint8_t s2, uint8_t s3)
{
    if (s2) PORTD |= (1<<S2_PIN); else PORTD &= ~(1<<S2_PIN);
    if (s3) PORTD |= (1<<S3_PIN); else PORTD &= ~(1<<S3_PIN);
    _delay_ms(10); // asentamiento del filtro
}

void TCS3200_Init(void)
{
    // S0-S3 como salidas
    DDRD |= (1<<S0_PIN)|(1<<S1_PIN)|(1<<S2_PIN)|(1<<S3_PIN);
    // OUT (PD5/T1) como entrada
    DDRD &= ~(1<<PD5);

    // Escalado de frecuencia al 20% (S0=1, S1=0)
    PORTD |= (1<<S0_PIN);
    PORTD &= ~(1<<S1_PIN);
}

uint16_t TCS3200_ReadRojo(void)
{
    TCS3200_SeleccionarFiltro(0, 0); // S2=0,S3=0 -> Rojo
    return TCS3200_ContarPulsos();
}

uint16_t TCS3200_ReadVerde(void)
{
    TCS3200_SeleccionarFiltro(1, 1); // S2=1,S3=1 -> Verde (no usado en la deteccion actual)
    return TCS3200_ContarPulsos();
}

uint16_t TCS3200_ReadAzul(void)
{
    TCS3200_SeleccionarFiltro(0, 1); // S2=0,S3=1 -> Azul
    return TCS3200_ContarPulsos();
}

void TCS3200_Calibrar(void)
{
    // IMPORTANTE: llamar con el sensor sin ningun objeto en frente.
    offset_rojo = TCS3200_ReadRojo();
    offset_azul = TCS3200_ReadAzul();
}

uint8_t TCS3200_DetectarColor(void)
{
    uint16_t rojo_bruto = TCS3200_ReadRojo();
    uint16_t azul_bruto = TCS3200_ReadAzul();

    // Restar el offset de ambiente medido en la calibracion
    int16_t rojo = (int16_t)rojo_bruto - (int16_t)offset_rojo;
    int16_t azul = (int16_t)azul_bruto - (int16_t)offset_azul;
    if (rojo < 0) rojo = 0;
    if (azul < 0) azul = 0;

    // Sin suficiente senal en ninguno de los dos canales -> no hay objeto
    if (rojo < UMBRAL_MINIMO && azul < UMBRAL_MINIMO)
        return COLOR_DESCONOCIDO;

    int16_t diferencia = rojo - azul;

    if (diferencia > HISTERESIS)
        return COLOR_ROJO;
    else if (diferencia < -HISTERESIS)
        return COLOR_AZUL;
    else
        return COLOR_DESCONOCIDO;
}