#ifndef __ADC_Cell_H
#define __ADC_Cell_H

#include "stm32f10x.h"
#include "OLED.h"
#include "Delay.h"

void ADC_Cell_Init(void);
uint16_t AD_GetValue(void);
void ADC_Cell_Update(void);
void ADC_Control(void); // ADC采集电压-小狗体力值

extern uint16_t ADValue;			//定义AD值变量
extern float Voltage;				//定义电压变量
extern uint8_t Adc_Control; // 控制ADC电压显示

#endif
