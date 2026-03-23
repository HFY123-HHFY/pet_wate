#include "usart_1.h"

uint16_t USART_DATA;

/*
	串口1-与SU-03T1通信
	PA_9 TX
	PA_10 RX
*/

void usart_1_Init(u32 bound_1)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|RCC_APB2Periph_GPIOA|RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;	//TX A_9
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;	//RX A_10
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);  

	USART_InitStructure.USART_BaudRate = bound_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART1, &USART_InitStructure);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);

	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_Cmd(USART1, ENABLE);
}

void USART_Data(void)
{
	switch (USART_DATA)
	{

	case 0x19:
		Servo_forward(); //前进
	break;

	case 0x20:
		Servo_backward(); //后退
	break;

	case 0x21:
		Servo_turn_left(); //左转
	break;

	case 0x22:
		Servo_turn_right(); //右转
	break;

	case 0x23:
		Servo_swing_1();//摇摆
	break;

	case 0x24:
		Servo_go_prone(); //趴下
	break;

	case 0x25:
		Servo_sit_down(); //蹲下
	break;

	case 0x26:
		Servo_sleep(); //睡觉
	break;

	case 0x30:
		Servo_stand(); //起立
	break;

	case 0x33:
		Servo_stretch(); //升懒腰
	break;

	case 0x34:
		Servo_Swing_Tail(); //摇尾巴
	break;

	case 0x45:
		Servo_hello(); //打招呼
	break;

	case 0x51:
		Servo_run(); //跑步
	break;

	case 0x53:
		Servo_perform(); //表演
	break;

	case 0x47:
		Servo_handshake(); //握手
	break;

/************************************************************** */

	case 0x37:
		LED_Control = 1; //1号灯
	break;

	case 0x27:
		LED_Control = 2; //2号灯	
	break;

	case 0x43:
		LED_Control = 0; //关闭LED灯
	break;

	case 0x48:
		Timer_Control = 1;//查看时间
	break;

	case 0x36:
		Adc_Control = 1; //查看电压
	break;

	case 0x35:
		Face_Change_1(); //循环切换表情
	break;

	case 0x46:
		Face_Change_2(); //切换表情
	break;

	case 0x54:
		alarm_y = 1; //开始倒计时
		buzz_c = 0; // 控制蜂鸣器解锁
	break;

	case 0x55: // 退出
		OLED_Clear();
		Face_VeryHappy();//非常快乐
		Timer_Control = 0;//退出时间显示
		Adc_Control = 0; //退出ADC电压显示
		alarm_y = 0; // 停止倒计时

	break;

	default:
		break;
	}
}

void USART1_IRQHandler(void) 
{
    if(USART_GetITStatus(USART1, USART_IT_RXNE) == SET) 
	{
		USART_DATA = USART_ReceiveData(USART1);
		USART_Data();
    }
	USART_ClearITPendingBit(USART1, USART_IT_RXNE);
}
