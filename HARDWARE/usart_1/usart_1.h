#ifndef __USART_1_H
#define __USART_1_H

#include "stm32f10x.h"
#include "Control.h"
#include "Control_task.h"
#include "Led.h"
#include "Buzzer.h"
#include "Usart_3.h"

void usart_1_Init(u32 bound_1);

void USART_Data(void);

extern uint16_t USART_DATA;

#endif
