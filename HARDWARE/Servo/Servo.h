#ifndef  _SERVO_H
#define  _SERVO_H

#include "stm32f10x.h"
#include "pwm.h"
#include "Delay.h"

void Servo_Init(void);
void Servo_SetAngle(uint8_t Channel, float Angle);

#endif
