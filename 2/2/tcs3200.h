#ifndef TCS3200_H_
#define TCS3200_H_

#include <stdint.h>
#include "color_codes.h"

void TCS3200_Init(void);
void TCS3200_Calibrar(void); // llamar SIN objeto frente al sensor
uint16_t TCS3200_ReadRojo(void);
uint16_t TCS3200_ReadVerde(void);
uint16_t TCS3200_ReadAzul(void);
uint8_t  TCS3200_DetectarColor(void);

#endif /* TCS3200_H_ */
