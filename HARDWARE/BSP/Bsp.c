#include "Bsp.h"

void Bsp_Init(void)
{
	LED_Init();
 	Key_Init();
	OLED_Init();
	ADC_Cell_Init();
	Timer_1_Init();
	usart_1_Init(9600);
	usart_3_Init(115200);//蓝牙

	Servo_Init();
	Face_Sleep(); // 初始化时显示睡觉表情
}
