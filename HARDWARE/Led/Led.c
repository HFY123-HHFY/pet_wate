#include "LED.h"

uint8_t LED_Control = 0; // LED 控制标志位

void PWM_LED_Control_1(void)
{
    static uint16_t brightness = 0;  // 当前亮度
    static uint8_t direction = 1;    // 方向标志，1 表示变亮，0 表示变暗

    if (LED_Control == 0)
    {
        PWM_LED1_Control(0); // 关闭 LED1
        PWM_LED2_Control(0); // 关闭 LED2
        PWM_LED3_Control(0); // 关闭 LED3
        PWM_LED4_Control(0); // 关闭 LED4
        return; // 直接返回，不再更新亮度
    }

    // 调整亮度
    if (direction)
    {
        brightness += 1000; // 增加亮度
        if (brightness >= 20000) // 到达最大亮度，改变方向
        {
            brightness = 20000;
            direction = 0;
        }
    }
    else
    {
        brightness -= 1000; // 减少亮度
        if (brightness <= 0) // 到达最小亮度，改变方向
        {
            brightness = 0;
            direction = 1;
        }
    }

    // 设置 4 个 LED 的亮度
    PWM_LED1_Control(brightness);
    PWM_LED2_Control(brightness);
    PWM_LED3_Control(brightness);
    PWM_LED4_Control(brightness);
}

void PWM_LED_Control_2(void)
{
    static uint16_t brightness[4] = {15000, 10000, 5000, 8000}; // 每个 LED 的初始亮度
    static uint8_t direction[4] = {1, 0, 1, 0};              // 每个 LED 的方向标志

    if (LED_Control == 0)
    {
        PWM_LED1_Control(0); // 关闭 LED1
        PWM_LED2_Control(0); // 关闭 LED2
        PWM_LED3_Control(0); // 关闭 LED3
        PWM_LED4_Control(0); // 关闭 LED4
        return; // 直接返回，不再更新亮度
    }

    // 调整每个 LED 的亮度
    for (int i = 0; i < 4; i++)
    {
        if (direction[i])
        {
            brightness[i] += 1000; // 增加亮度
            if (brightness[i] >= 20000) // 到达最大亮度，改变方向
            {
                brightness[i] = 20000;
                direction[i] = 0;
            }
        }
        else
        {
            brightness[i] -= 1000; // 减少亮度
            if (brightness[i] <= 0) // 到达最小亮度，改变方向
            {
                brightness[i] = 0;
                direction[i] = 1;
            }
        }
    }

    // 设置 4 个 LED 的亮度
    PWM_LED1_Control(brightness[3]);
    PWM_LED2_Control(brightness[1]);
    PWM_LED3_Control(brightness[2]);
    PWM_LED4_Control(brightness[0]);
}

void LED_Control_3(void)
{
    if (LED_Control == 0)
    {
        PWM_LED1_Control(0); // 关闭 LED1
        PWM_LED2_Control(0); // 关闭 LED2
        PWM_LED3_Control(0); // 关闭 LED3
        PWM_LED4_Control(0); // 关闭 LED4
    }
    else if (LED_Control == 1)
    {
        PWM_LED_Control_1();
    }
    else if (LED_Control == 2)
    {
        PWM_LED_Control_2();
    }
}

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

		GPIO_ResetBits(GPIOC, GPIO_Pin_13);
}
