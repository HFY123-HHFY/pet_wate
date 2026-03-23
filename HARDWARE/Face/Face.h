#ifndef __FACE_H
#define __FACE_H

#include "stm32f10x.h"      
#include "OLED.h"
#include "ADC_Cell.h"
#include "Delay.h"

void Face_Sleep(void);		//睡觉
void Face_Stare(void);		//瞪大眼
void Face_Happy(void);		//开心
void Face_Mania(void);  	//狂热
void Face_VeryHappy(void);  //非常开心
void Face_OpenEyes(void);   //睁眼
void Face_Hello(void);   //打招呼
void Face_Voltage(void); //显示电压
void Face_Change_1(void); //表情切换
void Face_Change_2(void); //循环切换表情

#endif
