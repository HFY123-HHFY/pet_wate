#include "Control_task.h"

uint8_t Timer_Control = 0; // 控制时间显示
uint8_t buzz_c = 0; // 控制蜂鸣器显示
int8_t cursor; //光标位置
uint8_t alarm_y = 0; // 闹钟标志位

// 初始化时间结构体
DateTime_t datetime = 
{
    // 时间初始化
    .year = 2025, // 年
    .month = 8, // 月
    .day = 17, // 日

    .hour = 0, // 时
    .minute = 0, // 分
    .second = 0, // 秒
    
    // 闹钟初始化
    .alarm_clock = 52,  // 定义闹钟定时时间
};

// 刷新光标位置
void Key_cursor(void)
{

    uint8_t K1_UP = Key_Check(KEY_1, KEY_UP);
    uint8_t K2_UP = Key_Check(KEY_2, KEY_UP);

    if (Key_Check(KEY_1, KEY_HOLD) && K2_UP)
    {
        cursor++;
        if (cursor > 6) // 限制光标位置
        {
            cursor = 0;
        }
    }
    else if (Key_Check(KEY_2, KEY_HOLD) && K1_UP)
    {
        cursor--;
        if (cursor < 0) // 限制光标位置
        {
            cursor = 6;
        }
    }
}

// 根基光标位置控制按键
void Key_motor(void)
{

    uint32_t* target_var = NULL;
    uint32_t min_val = 0, max_val = 0;

    // 根据光标位置选择要修改的变量和边界值
    switch (cursor)
    {
        case 0: // 年
            target_var = &datetime.year; 
            min_val = 2025;
            max_val = 2035; 
            break;
        case 1: // 月
            target_var = &datetime.month; 
            min_val = 1; 
            max_val = 12; 
            break;
        case 2: // 日
            target_var = &datetime.day; 
            min_val = 1; 
            max_val = 31; 
            break;
        case 3: // 时
            target_var = &datetime.hour; 
            min_val = 0; 
            max_val = 23; 
            break;
        case 4: // 分
            target_var = &datetime.minute; 
            min_val = 0; 
            max_val = 59;
            break;
        case 5: // 秒
            target_var = &datetime.second; 
            min_val = 0; 
            max_val = 59; 
            break;
        case 6: // 闹钟倒计时
            target_var = &datetime.alarm_clock; 
            min_val = 0; 
            max_val = 24*(60*60); // 24小时的秒数
            break;
        default: 
            return; // 无效光标位置
    }

    // 处理增加操作
    if (Key_Check(KEY_2, KEY_SINGLE) || Key_Check(KEY_2, KEY_REPEAT))
    {
        if (*target_var < max_val)
        {
            (*target_var)++;
        }
        else
        {
            *target_var = min_val; // 循环到最小值
        }
    }

    // 处理减少操作
    else if (Key_Check(KEY_1, KEY_SINGLE) || Key_Check(KEY_1, KEY_REPEAT))
    {
        if (*target_var > min_val)
        {
            (*target_var)--;
        }
        else
        {
            *target_var = max_val; // 循环到最大值
        }
    }
}

// 时间控制显示
void Time_control(void)
{
    if (Timer_Control)
    {
        // 定义光标位置对应的字符串
         const char* cursor_names[] = {
            "年", "月", "日", "S", "F", "M", "闹钟"
        };
        
        OLED_Clear();
        
        // 显示年月日
        OLED_Printf(0, 0, OLED_8X16, "%04d年%02d月%02d日", 
                   datetime.year, datetime.month, datetime.day);
        
        // 显示时分秒
        OLED_Printf(0, 16, OLED_8X16, "%02d:%02d:%02d", 
                   datetime.hour, datetime.minute, datetime.second);
        
        // 显示闹钟信息
        OLED_Printf(0, 32, OLED_8X16, "闹钟: %d", datetime.alarm_clock);
        
        // 显示当前光标位置
        OLED_Printf(0, 48, OLED_8X16, "%s", cursor_names[cursor]);
        OLED_Printf(32, 48, OLED_8X16, "%d", cursor);
        OLED_Update();
    }
}
