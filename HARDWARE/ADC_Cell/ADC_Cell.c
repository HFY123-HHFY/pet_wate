#include "ADC_Cell.h"

uint8_t Adc_Control = 0; // 控制ADC电压显示

uint16_t ADValue;			//定义AD值变量
float Voltage;				//定义电压变量

void ADC_Cell_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);//选择时钟6分频，ADCCLK = 72MHz / 6 = 12MHz
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	/*规则组通道配置*/
	ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 1, ADC_SampleTime_55Cycles5);		//规则组序列1的位置，配置为通道0
	
	/*ADC初始化*/
	ADC_InitTypeDef ADC_InitStructure;						//定义结构体变量
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;		//模式，选择独立模式，即单独使用ADC1
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//数据对齐，选择右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//外部触发，使用软件触发，不需要外部触发
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;		//连续转换，失能，每转换一次规则组序列后停止
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;			//扫描模式，失能，只转换规则组的序列1这一个位置
	ADC_InitStructure.ADC_NbrOfChannel = 1;					//通道数，为1，仅在扫描模式下，才需要指定大于1的数，在非扫描模式下，只能是1
	ADC_Init(ADC1, &ADC_InitStructure);						//将结构体变量交给ADC_Init，配置ADC1
	
	/*ADC使能*/
	ADC_Cmd(ADC1, ENABLE);									//使能ADC1，ADC开始运行
	
	/*ADC校准*/
	ADC_ResetCalibration(ADC1);								//固定流程，内部有电路会自动执行校准
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1) == SET);
}

/**
  * 函    数：获取AD转换的值
  * 参    数：无
  * 返 回 值：AD转换的值，范围：0~4095
  */
uint16_t AD_GetValue(void)
{
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);					//软件触发AD转换一次
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);	//等待EOC标志位，即等待AD转换结束
	return ADC_GetConversionValue(ADC1);					//读数据寄存器，得到AD转换的结果
}

void ADC_Cell_Update(void)
{
	ADValue = AD_GetValue();									//获取AD转换的值
	Voltage = (float)ADValue / 4095 * 3.3;		//将AD值线性变换到0~3.3的范围，表示电
}

//ADC采集电压-小狗体力值：

// 电池电压范围：0~3.3V,无滤波
/*
void Face_Voltage(void)
{

	ADValue = AD_GetValue();					//获取AD转换的值
	Voltage = (float)ADValue / 4095.0 * 3.3;

	OLED_Clear();
	OLED_Printf(0, 0, OLED_8X16, "ADValue: %d",ADValue); // 显示电压值
	OLED_Printf(0, 16, OLED_8X16, "Voltage: %.1fV", Voltage); // 显示电压值
	OLED_Printf(0, 32, OLED_8X16, "Battery: %.1f%%", (Voltage / 2.0) * 100); // 显示电池百分比
	OLED_Update();
	Delay_ms(200);
}
*/

//1. 均值滤波
/*
#define ADC_SAMPLE_COUNT 10 // 定义采样次数
void Face_Voltage(void)
{
    uint32_t sum = 0;
    for (int i = 0; i < ADC_SAMPLE_COUNT; i++) 
	{
        sum += AD_GetValue(); // 多次采样累加
        Delay_ms(10);          // 每次采样间隔，避免过快采样
    }
    ADValue = sum / ADC_SAMPLE_COUNT; // 求平均值
    Voltage = (float)ADValue / 4095.0 * 3.3;

    OLED_Clear();
    OLED_Printf(0, 0, OLED_8X16, "ADValue: %d", ADValue); // 显示电压值
    OLED_Printf(0, 16, OLED_8X16, "Voltage: %.1fV", Voltage); // 显示电压值
    OLED_Printf(0, 32, OLED_8X16, "Battery: %.1f%%", (Voltage / 2.0) * 100); // 显示电池百分比
    OLED_Update();
    Delay_ms(200);
}
*/

//2. 中值滤波
/*
#define ADC_SAMPLE_COUNT 10 // 定义采样次数
void Face_Voltage(void)
{
    uint16_t samples[ADC_SAMPLE_COUNT];
    for (int i = 0; i < ADC_SAMPLE_COUNT; i++) 
	{
        samples[i] = AD_GetValue(); // 多次采样
        Delay_ms(10);                // 每次采样间隔
    }

    // 对采样值进行排序
    for (int i = 0; i < ADC_SAMPLE_COUNT - 1; i++) 
	{
        for (int j = i + 1; j < ADC_SAMPLE_COUNT; j++) 
		{
            if (samples[i] > samples[j]) 
			{
                uint16_t temp = samples[i];
                samples[i] = samples[j];
                samples[j] = temp;
            }
        }
    }

    ADValue = samples[ADC_SAMPLE_COUNT / 2]; // 取中间值
    Voltage = (float)ADValue / 4095.0 * 3.3;

    OLED_Clear();
    OLED_Printf(0, 0, OLED_8X16, "ADValue: %d", ADValue); // 显示电压值
    OLED_Printf(0, 16, OLED_8X16, "Voltage: %.1fV", Voltage); // 显示电压值
    OLED_Printf(0, 32, OLED_8X16, "Battery: %.1f%%", (Voltage / 2.0) * 100); // 显示电池百分比
    OLED_Update();
    Delay_ms(200);
}
*/

// 3. 卡尔曼滤波
float KalmanFilter(float measurement)
{
    static float estimate = 0.0; // 当前估计值
    static float errorCovariance = 1.0; // 估计误差协方差
    const float processNoise = 0.01; // 过程噪声
    const float measurementNoise = 0.1; // 测量噪声
    const float kalmanGain = errorCovariance / (errorCovariance + measurementNoise);

    estimate = estimate + kalmanGain * (measurement - estimate);
    errorCovariance = (1 - kalmanGain) * errorCovariance + processNoise;

    return estimate;
}

void Face_Voltage(void)
{
    ADValue = AD_GetValue();
    Voltage = KalmanFilter((float)ADValue / 4095.0 * 3.3);
}

void ADC_Control(void)
{
    if (Adc_Control)
    {
        OLED_Clear();

        // 线性映射：1.65V → 0%，2.05V → 100%
        float percent = (Voltage - 1.65f) / (2.05f - 1.65f) * 100.0f;

        // 限幅处理
        if (percent > 100.0f) percent = 100.0f;
        if (percent < 0.0f) percent = 0.0f;

        OLED_Printf(44, 20, OLED_8X16, "%.1f%%", percent); // 显示电池百分比
        OLED_DrawRectangle(40, 12, 48, 32, OLED_UNFILLED); // 绘制边框
        OLED_Printf(48, 48, OLED_8X16, "%.1fV", Voltage); // 显示电压值
        OLED_Update();
        Delay_ms(500);
    }
}
