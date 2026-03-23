#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f10x.h"
#include "pwm.h"
#include "Delay.h"
#include "Control_task.h"
#include "Led.h"

void Buzzer_SetFrequency(uint16_t frequency, uint8_t dutyCycle);// 设置蜂鸣器频率和占空比
void Buzzer_BeepShort(void);// 蜂鸣器发出短促的滴声
void Buzzer_BeepLong(void);// 蜂鸣器发出长滴声
void Buzzer_Alarm(void);// 蜂鸣器发出警报声（高低频交替）
void Buzzer_Fade(void);// 蜂鸣器发出渐强渐弱的声音
void Buzzer_SOS(void);// 蜂鸣器发出SOS信号（摩尔斯电码）

void timer_data_buzz(void);

extern uint8_t Buzzer_Control; // 蜂鸣器控制标志位

#endif
