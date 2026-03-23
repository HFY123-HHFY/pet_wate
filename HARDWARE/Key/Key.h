#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

#define KEY_COUNT				2

#define KEY_1					0
#define KEY_2					1

#define KEY_HOLD				0x01 //按住按键不放
#define KEY_DOWN				0x02 //按键按下的一瞬间
#define KEY_UP					0x04 //按键松开的一瞬间
#define KEY_SINGLE				0x08 //单击按键
#define KEY_DOUBLE				0x10 //双击按键
#define KEY_LONG				0x20 //长按按键
#define KEY_REPEAT				0x40 //重复按键，长按快速响应

void Key_Init(void);
uint8_t Key_Check(uint8_t n, uint8_t Flag);
void Key_Tick(void);

#endif
