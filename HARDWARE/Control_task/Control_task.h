#ifndef __CONTROL_TASK_H
#define __CONTROL_TASK_H

#include "stm32f10x.h"
#include "OLED.h"
#include "Key.h"
#include <stdio.h> 

// 定义时间结构体
typedef struct 
{
    // 时间数据
    uint32_t year;      // 年
    uint32_t month;     // 月
    uint32_t day;       // 日

    uint32_t hour;      // 时
    uint32_t minute;    // 分
    uint32_t second;    // 秒
    
    // 闹钟数据
    uint32_t alarm_clock; // 闹钟倒计时
} DateTime_t;

extern uint8_t Timer_Control; // 控制时间
extern uint8_t buzz_c; // 控制蜂鸣器显示
extern int8_t cursor; // 光标位置
extern uint8_t alarm_y; // 闹钟标志位
extern DateTime_t datetime;

void Time_control(void);
void Key_cursor(void);
void Key_motor(void);

#endif
