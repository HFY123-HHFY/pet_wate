#include "Servo.h"

/*
S90G舵机-0~180度
*/

void Servo_Init(void)
{
    PWM_Iint();
    Delay_ms(2);
    Servo_SetAngle(1, 0);
    Delay_ms(2);
    Servo_SetAngle(2, 0);
    Delay_ms(2);
    Servo_SetAngle(3, 180);
    Delay_ms(2);
    Servo_SetAngle(4, 180);
    Delay_ms(2);
    Servo_SetAngle(5, 0);
    Delay_ms(2);
}

void Servo_SetAngle(uint8_t Channel, float Angle)
{
    // 限制角度范围在 0~180 度之间
    if (Angle < 0) Angle = 0;
    if (Angle > 180) Angle = 180;

    // 将角度转换为 PWM 占空比 (500~2500 微秒)
    uint16_t PulseWidth = (uint16_t)(Angle / 180.0 * 2000 + 500);

    // 根据通道设置 PWM 输出
    switch (Channel)
    {
        case 1:
            PWM_1_Control(PulseWidth);
            break;
        case 2:
            PWM_2_Control(PulseWidth);
            break;
        case 3:
            PWM_3_Control(PulseWidth);
            break;
        case 4:
            PWM_4_Control(PulseWidth);
            break;
        case 5:
            PWM_5_Control(PulseWidth); // 舵机5-尾巴
            break;
        default:
            break;
    }
}
