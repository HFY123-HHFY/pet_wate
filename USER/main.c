#include "Bsp.h"
/*
103-桌面宠物
*/

int main(void)               
{
	Bsp_Init();
		      
	while (1)
    {
		 Face_Voltage(); // ADC采集电压
		 Time_control(); // 控制时间显示
		 ADC_Control(); //控制ADC电压显示
		 timer_data_buzz();//蜂鸣器控制
		 Key_cursor(); // 刷新光标位置
		 Key_motor(); // 根据光标位置控制按键	
		 printf("123\r\n");
		 usart_printf(USART3, "Hello World!\r\n");
	}
}

void TIM1_UP_IRQHandler(void)
{
	static uint16_t time = 0;//时间
	static uint16_t time_1 = 0;

	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		time++;
		time_1++;

		Key_Tick();

		if (time >= 100)
		{
			time = 0;
			LED_Control_3(); // 控制LED灯
		}
		
		if (time_1 >= 1000)
		{
			time_1 = 0;

			if (alarm_y)
			{
				datetime.alarm_clock--;
				if (datetime.alarm_clock == 0)
				{
					alarm_y = 0;
				}		
			}

			datetime.second ++;
			if (datetime.second >= 60)
			{
				datetime.second = 0;
				datetime.minute ++;
				if (datetime.minute >= 60)
				{
					datetime.minute = 0;
					datetime.hour++;
					if (datetime.hour >= 24)
					{
						datetime.hour = 0;
					}
				}	
			}
		}
	}
	TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
}
