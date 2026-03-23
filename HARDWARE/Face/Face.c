#include "Face.h"

/*
		Face_Sleep();//睡觉
		Delay_ms(1000);
		Face_Stare();//瞪大眼
		Delay_ms(1000);
		Face_Happy();//快乐
		Delay_ms(1000);
		Face_Mania();//狂热
		Delay_ms(1000);
		Face_VeryHappy();//非常快乐
		Delay_ms(1000);
		Face_OpenEyes();//眼睛
		Delay_ms(1000);
*/

//循环切换表情
void Face_Change_1(void)
{
	Face_Sleep();//睡觉
	Delay_ms(1000);
	Face_Stare();//瞪大眼
	Delay_ms(1000);
	Face_OpenEyes();//眼睛
	Delay_ms(1000);
	Face_Mania();//狂热
	Delay_ms(1000);
	Face_VeryHappy();//非常快乐
	Delay_ms(1000);
	Face_Happy();//快乐
	Delay_ms(1000);
}

//变脸
void Face_Change_2(void)
{
	OLED_Clear();
	static uint8_t face = 0;
	face++;
	if (face > 5) face = 0; //循环切换表情
	switch (face)
	{
		case 0: Face_Sleep(); break; //睡觉
		case 1: Face_Stare(); break; //瞪大眼
		case 2: Face_Happy(); break; //快乐
		case 3: Face_Mania(); break; //狂热
		case 4: Face_VeryHappy(); break; //非常快乐
		case 5: Face_OpenEyes(); break; //眼睛
		default: break;
	}
	OLED_Update();
}

//睡觉
void Face_Sleep(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_sleep);//睡觉
	OLED_Update();
}

//瞪大眼
void Face_Stare(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_stare);//瞪大眼
   OLED_Update();
}

//快乐
void Face_Happy(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_happy);//快乐
	OLED_Update();
}

//狂热
void Face_Mania(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_mania);//狂热
	OLED_Update();	
}

//非常快乐
void Face_VeryHappy(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_very_happy);//非常快乐
	OLED_Update();
}

//眼睛
void Face_OpenEyes(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_eyes);//眼睛
	OLED_Update();
}

//打招呼
void Face_Hello(void)
{
	OLED_Clear();
	OLED_ShowImage(0,0,128,64,Face_hello);//打招呼
	OLED_Update();
}
