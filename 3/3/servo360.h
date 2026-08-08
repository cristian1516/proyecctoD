#ifndef SERVO360_H_
#define SERVO360_H_

void SERVO_Init(void);
void SERVO_Activar(void);    // gira a velocidad fija (PWM conectado)
void SERVO_Desactivar(void); // apaga el PWM por completo (pin en bajo)

#endif /* SERVO360_H_ */
