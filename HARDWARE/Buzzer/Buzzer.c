#include "Buzzer.h"

uint8_t Buzzer_Control = 0; // 蜂鸣器控制标志位

// 设置蜂鸣器频率和占空比
void Buzzer_SetFrequency(uint16_t frequency, uint8_t dutyCycle)
{
    // 检查蜂鸣器控制标志位
    if (Buzzer_Control == 0)
    {
        PWM_Buzz_Control(0); // 关闭蜂鸣器
        return; // 如果蜂鸣器关闭，直接返回
    }

    if (frequency == 0)
    {
        PWM_Buzz_Control(0); // 关闭蜂鸣器
        return;
    }

    uint32_t arr = 1000000 / frequency - 1; // 根据频率计算ARR值
    uint32_t ccr = (arr + 1) * dutyCycle / 100; // 根据占空比计算CCR值

    TIM_SetAutoreload(TIM2, arr); // 设置ARR值
    TIM_SetCompare2(TIM2, ccr); // 设置CCR值
}

// 蜂鸣器发出短促的滴声
void Buzzer_BeepShort(void)
{
    Buzzer_SetFrequency(1000, 50); // 设置频率为1kHz，占空比50%
    Delay_ms(100);                // 延时100ms
    Buzzer_SetFrequency(0, 0);    // 关闭蜂鸣器
}

// 蜂鸣器发出长滴声
void Buzzer_BeepLong(void)
{
    Buzzer_SetFrequency(1000, 50); // 设置频率为1kHz，占空比50%
    Delay_ms(1000);                // 延时500ms
    Buzzer_SetFrequency(0, 0);    // 关闭蜂鸣器
}

// 蜂鸣器发出警报声（高低频交替）
void Buzzer_Alarm(void)
{
    for (int i = 0; i < 5; i++)   // 循环5次
    {
        Buzzer_SetFrequency(2000, 50); // 设置高频2kHz，占空比50%
        Delay_ms(200);                // 延时200ms
        Buzzer_SetFrequency(500, 50); // 设置低频500Hz，占空比50%
        Delay_ms(200);                // 延时200ms
    }
    Buzzer_SetFrequency(0, 0);    // 关闭蜂鸣器
}

// 蜂鸣器发出渐强渐弱的声音
void Buzzer_Fade(void)
{
    for (uint16_t freq = 500; freq <= 2000; freq += 100) // 频率从500Hz增加到2kHz
    {
        Buzzer_SetFrequency(freq, 50); // 设置频率，占空比50%
        Delay_ms(50);                 // 延时50ms
    }
    for (uint16_t freq = 2000; freq >= 500; freq -= 100) // 频率从2kHz减小到500Hz
    {
        Buzzer_SetFrequency(freq, 50); // 设置频率，占空比50%
        Delay_ms(50);                 // 延时50ms
    }
    Buzzer_SetFrequency(0, 0);        // 关闭蜂鸣器
}

// 蜂鸣器发出SOS信号（摩尔斯电码）
void Buzzer_SOS(void)
{
    // S: 短短短
    for (int i = 0; i < 3; i++)
    {
        Buzzer_BeepShort();
        Delay_ms(100); // 间隔100ms
    }
    Delay_ms(300); // 间隔300ms

    // O: 长长长
    for (int i = 0; i < 3; i++)
    {
        Buzzer_BeepLong();
        Delay_ms(100); // 间隔100ms
    }
    Delay_ms(300); // 间隔300ms

    // S: 短短短
    for (int i = 0; i < 3; i++)
    {
        Buzzer_BeepShort();
        Delay_ms(100); // 间隔100ms
    }
    Delay_ms(500); // 间隔500ms
}

//定时器-标志位-while(1)
void timer_data_buzz(void)
{
    if (!buzz_c)
    {
        if (datetime.alarm_clock == 0)
        {
            LED_Control = 1;
            Buzzer_Control = 1;
            
            LED_Control_3();
            Buzzer_SetFrequency(1000, 50); // 设置频率为1kHz，占空比50%
            Delay_ms(2000);
            PWM_Buzz_Control(0);
            TIM_SetAutoreload(TIM2, 20000 -1); // 设置ARR值,设置回去，避免影响别的通道
            LED_Control = 0;
            buzz_c = 1;
        }
    }
}
